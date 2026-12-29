// Onde o jogo avisa das conquistas. Cada função daqui entra no lugar de uma do jogo, chama a original (game_..., ver HOOKS em
// tools/game_image/build.py) e, conforme o que acabou de acontecer, libera a conquista. Nada é vigiado de quadro em quadro.
#include "../../decomp/include/function_names.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <set>
#include <string_view>

#include "achievements.hpp"
#include "console.hpp"

using namespace jlh::app;

namespace {

struct Save {  // a ficha de um herói
    uint8_t locked, skins, newest, level;
    int32_t points;
    float experience, needed, total;
    struct Power { uint8_t rank; struct { uint8_t type, quality; } boosts[5]; } powers[9];
    uint8_t unused;
};
static_assert(sizeof(Save) == 0x78);
struct Player {
    int32_t hero;
    uint8_t unknown[0x68];
    uint32_t actor;
    uint8_t unused[0x48];
};
static_assert(sizeof(Player) == 0xB8);

constexpr int kHeroes = 13, kShopItems = 21;
// Na ordem das fichas. Os três Lanternas Verdes têm a mesma.
constexpr const char* kPowers[kHeroes] = {"the-man-of-steel", "the-last-son-of-mars", "the-worlds-greatest-detective", "the-amazon-princess", "the-fastest-man-alive", "the-emerald-guardian", "mistress-of-magic",
                                          "the-emerald-guardian", "the-emerald-guardian", "the-emerald-archer", "king-of-the-seven-seas", "the-winged-warrior", "the-relentless-huntress"};
struct Step { const char *from, *to, *event; int scene; };  // scene: a cena que precisa ter passado, ou -1
constexpr Step kStory[] = {{"e1l7", "e2l1", "first-response", 6}, {"e2l6", "e3l1", "a-hive-of-trouble", -1}, {"e3l5", "e4l1", "signal-intercepted", -1}, {"e4l4", "e5l1", "a-chill-down-the-spine", -1},
                           {"e5l4", "charsel", "war-on-mars", -1}, {"e6l8", "e7l3", "aftershock-averted", -1}, {"e6l7", "e6l8", "monkey-situation", -1}, {"e7l3", "charsel", "clear-skies", -1},
                           {"e8l5", "charsel", "judgment-day", -1}, {"e9l5", "e10l1", "supreme-intellect", -1}, {"e10l5", "charsel", "beyond-reality", -1}, {"e11l1", "e11l3", "saving-the-last-son", 43}};
constexpr uint32_t kNext = 0x00575A18, kStage = 0x00575A21, kScene = 0x003A5470, kHeld = 0x79C;  // kHeld: no herói, o que ele tem nas mãos

bool g_jump = false;                       // a próxima fase vem de um save ou de recomeçar o episódio, e não de vencer esta
bool g_held = false;                       // alguém pegou alguma coisa nesta fase
bool g_battle = false, g_fallen = false;   // a luta final começou; alguém caiu nela

// Os inimigos derrotados. Quem fere passa sempre pela FUN_00163408; a função de cada poder, em volta dela, diz qual foi.
enum class Power { none, punch, whirlwind, grinder, heat, fire };
struct Using {  // enquanto a função de um poder roda
    static inline Power power = Power::none;
    static inline void* spell = nullptr;
    Power power_ = power;
    void* spell_ = spell;
    Using(Power now, void* self) { power = now, spell = self; }
    ~Using() { power = power_, spell = spell_; }
};
constexpr int64_t kDead = 0x800000, kEnemy = 0x1000000000;  // das marcas de um personagem
std::map<void*, Power> g_burning;     // o poder que pôs fogo em cada um: o fogo continua ferindo depois
std::map<void*, void*> g_shifted;     // cada transformação do Shape Shift e quem está nela
std::set<void*> g_captured;           // quem o Lasso Capture já prendeu
void* g_whirl = nullptr;              // o redemoinho de agora e quantos ele derrotou
int g_whirled = 0;
int g_rabbits = 0, g_ground = 0;      // nesta fase: transformados em coelhos, derrotados pelo Grinder
bool g_panel = false;                 // e3l5: já soltaram cientistas
bool g_leader = false;                // e5l4: o líder dos marcianos já caiu
std::set<void*> g_possessed;          // e2l2: os civis controlados agora
int g_freed = 0;                      // e2l2: os libertados
constexpr int32_t kRush = 90 * 60;    // um minuto e meio

Save* saves() { return &at<Save>(0x003A5CE0); }
Player* players() { return &at<Player>(0x006C2D60); }
uint8_t* shop() { return &at<uint8_t>(0x003A63E8); }
std::string_view text(uint32_t address) { return &at<char>(address); }
int powersOf(int hero) { return hero >= 10 ? 8 : 9; }
bool passed(int scene) { return scene < 0 || at<uint32_t>(0x003A5450 + 8 * (scene / 32)) >> scene % 32 & 1; }
int ranks(int hero) {
    int sum = 0;
    for (int i = 0; i < powersOf(hero); ++i) sum += saves()[hero].powers[i].rank;
    return sum;
}
bool isPlayer(const void* actor) { return actor && (at<uint32_t>(0x006C2DCC) == reinterpret_cast<uintptr_t>(actor) || at<uint32_t>(0x006C2E84) == reinterpret_cast<uintptr_t>(actor)); }
bool cheating() { return achievementsBlocked(); }  // nem conta o que estava pela metade

int32_t stageClock() { return at<int32_t>(0x003F736C); }  // do próprio jogo: zera ao entrar na fase, 60 por segundo, para na pausa
std::string_view kindOf(const void* who) { return *reinterpret_cast<const char* const*>(static_cast<const char*>(who) + 0x2C); }

// Um herói derrotou um inimigo.
void defeated(void* who, void* by) {
    const std::string_view kind = kindOf(who);
    if (testing) {
        constexpr const char* kNames[] = {"-", "soco", "redemoinho", "serras", "calor", "fogo"};
        std::printf("derrota: %s %s\n", kind.data(), kNames[static_cast<int>(Using::power)]);
    }
    if (Using::power == Power::punch) countAchievement("out-of-this-world-punch");
    if (Using::power == Power::grinder && ++g_ground == 5) unlockAchievement("clean-cut");
    if (Using::power == Power::whirlwind && Using::spell == g_whirl && ++g_whirled == 5) unlockAchievement("human-tornado");
    if ((Using::power == Power::heat || Using::power == Power::fire) && kind == "Ai_BDroidFlame") unlockAchievement("fire-against-fire");
    if (Using::power == Power::fire && kind.starts_with("Ai_Icebot")) unlockAchievement("melting-point");
    if (std::any_of(g_shifted.begin(), g_shifted.end(), [&](const auto& one) { return one.second == by; })) countAchievement("true-form");
    if (g_captured.erase(who)) countAchievement("lasso-of-truth");
}

int bought() { return static_cast<int>(std::count_if(shop(), shop() + kShopItems, [](uint8_t item) { return item != 0; })); }

}  // namespace

extern "C" {

int64_t actor_get_flags(void* actor);
void* handle_target(void* handle);
int32_t game_00163408(float low, float high, void* who, void* by, uint32_t kind, int32_t unused, float* amount, int32_t* extra, void* way);
void game_00204118(void* spell);
void game_00202960(void* spell);
int32_t game_002323b8(void* spell);
int32_t game_002209f0(void* spell, void* at);
void game_0021ec60(void* fire);
void game_0022c0e8(void* spell);
void game_0022c5f8(void* spell);
void* game_0022a4c0(void* spell, int32_t a, int32_t b, int32_t level, void* owner, int32_t id);
void game_001115d8(uint8_t* cheats, uint32_t which);
void FUN_00111260(uint8_t* cheats, int32_t count);  // dá escudos
void game_001ad2b0(int32_t keep);
int32_t game_001ad3a8(char* to);
int32_t game_001ad4c0(char* from);
int32_t game_0011b418(void* who, int32_t time, void* by);
int32_t game_0011b728(void* burn);
int32_t game_001e70d0(void* who, int32_t a, int32_t time, float scale);
void game_0013ad40(void* lasso);
void* game_001eabf0(void* shift, void* owner, int32_t a, int32_t b, float time, float k);
void game_001ebf78(void* shift, int32_t flags);
int32_t port_choose_team();  // free_play.c, no lugar de FUN_00165ec8
int32_t game_0025db88(void* script, int32_t* values);
int32_t game_00262580(void* script, int32_t* values);
void game_001154c0();
void game_00119268(char* name, char* second, char* text, int32_t flags);
void game_00162668();
void game_001aa820(Player* player, int32_t power);
void game_001c47e0(char* actor, float amount);
void game_001c0070(int32_t item, uint8_t value);
void game_001abe48(int32_t hero, int32_t power, int32_t slot, uint8_t* boost);
void game_00338800(void* movie, char* command, char* values, int32_t number);
void game_002b8770(char* hands, void* who, void* object);

// A saída de uma fase, antes de o jogo escolher os heróis da próxima. Voltar ao título ou à mesma fase não é completar.
int32_t level_character_select() {
    const std::string_view from = text(kStage), to = text(kNext);
    const auto lantern = [](const Player& p) { return p.hero == 5 || p.hero == 7 || p.hero == 8; };
    g_jump = at<int32_t>(0x003F7EE8) || at<int32_t>(0x003F75C8);  // as marcas do próprio jogo
    if (!g_jump && from.starts_with('e') && (to.starts_with('e') || to == "charsel") && from != to && at<int32_t>(0x003F85F8) == 2 && lantern(players()[0]) && lantern(players()[1])) unlockAchievement("in-brightest-day");
    return port_choose_team();
}

// A entrada numa fase.
void core_start_new_world() {
    const std::string_view from = text(kStage), to = text(kNext);
    for (const Step& step : kStory)
        if (from == step.from && to == step.to && !g_jump && passed(step.scene)) unlockAchievement(step.event);
    if (from == "e3l4" && to == "e3l5" && !g_jump && !g_held) unlockAchievement("who-needs-explosives");
    if (from == "e2l2" && to == "e2l3" && !g_jump && g_freed && g_possessed.empty()) unlockAchievement("snap-out-of-it");
    g_held = g_battle = g_fallen = g_panel = g_leader = false;
    g_possessed.clear(), g_freed = 0;
    g_burning.clear(), g_captured.clear(), g_whirl = nullptr, g_rabbits = g_ground = 0;
    game_001154c0();
}

// Uma cena da história: a 39 abre a luta com o Darkseid e a 40 vem depois dela.
void FUN_00119268(char* name, char* second, char* words, int32_t flags) {
    const bool last = text(kStage) == "e11l5";
    if (last && !std::strcmp(name, "cs39")) g_battle = true, g_fallen = false;
    if (last && g_battle && !std::strcmp(name, "cs40")) {
        unlockAchievement("the-end-of-apokolips");
        if (!g_fallen && !at<uint8_t>(0x004C0120)) unlockAchievement("undefeated-league");
        g_battle = false;
    }
    const auto hero = [](int32_t one, int32_t other) { return one == 1 && (other == 5 || other == 7 || other == 8); };  // o Caçador e um Lanterna
    if (text(kStage) == "e10l5" && !std::strcmp(name, "cs34a") && stageClock() <= kRush && !cheating() && (hero(players()[0].hero, players()[1].hero) || hero(players()[1].hero, players()[0].hero))) unlockAchievement("green-rush");
    game_00119268(name, second, words, flags);
}

// Refaz a lista dos heróis de pé.
void players_refresh_lists() {
    const int32_t before = at<int32_t>(0x003FABCC);
    game_00162668();
    if (at<int32_t>(0x003FABCC) < before) g_fallen = true;
}

// Um ponto gasto num poder.
void hero_upgrade_power(Player* player, int32_t power) {
    const int hero = player->hero;
    const bool known = hero >= 0 && hero < kHeroes;
    const int before = known ? ranks(hero) : 0;
    game_001aa820(player, power);
    if (known && ranks(hero) > before && ranks(hero) == 5 * powersOf(hero)) unlockAchievement(kPowers[hero]);
}

// Experiência ganha.
void hero_add_experience(char* actor, float amount) {
    const int hero = players()[*reinterpret_cast<const int32_t*>(actor + 0x368)].hero;
    const bool known = hero >= 0 && hero < kHeroes;
    const int before = known ? saves()[hero].level : 0;
    game_001c47e0(actor, amount);
    if (known && before < 20 && saves()[hero].level == 20) unlockAchievement("un-limited-potential");
}

// Uma compra na loja: seis itens são heróis, os outros são roupas.
void FUN_001c0070(int32_t item, uint8_t value) {
    const bool fresh = item >= 1 && item <= kShopItems && value && !shop()[item - 1];
    game_001c0070(item, value);
    if (!fresh) return;
    const bool hero = item == 5 || item == 12 || item == 13 || item == 17 || item == 19 || item == 20;
    unlockAchievement(hero ? "calling-for-backup" : "variant-cover");
    if (bought() == kShopItems) unlockAchievement("full-roster");
}

// Um boost posto num poder.
void hero_set_boost(int32_t hero, int32_t power, int32_t slot, uint8_t* boost) {
    game_001abe48(hero, power, slot, boost);
    if (hero < 0 || hero >= kHeroes || power < 0 || power >= powersOf(hero)) return;
    const auto every = [](const Save::Power& p, auto test) { return std::all_of(std::begin(p.boosts), std::end(p.boosts), [&](const auto& b) { return test(b.quality); }); };
    const Save::Power* const powers = saves()[hero].powers;
    if (every(powers[power], [](int quality) { return quality == 7; })) unlockAchievement("seven-times-stronger");
    if (std::all_of(powers, powers + powersOf(hero), [&](const Save::Power& p) { return every(p, [](int quality) { return quality != 0; }); })) unlockAchievement("enhancement-specialist");
}

// Os comandos dos menus.
void flash_command_menu(void* movie, char* command, char* values, int32_t number) {
    const bool combine = !std::strcmp(command, "COMBINE_BOOSTS");
    game_00338800(movie, command, values, number);
    if (combine) unlockAchievement("heroic-alchemy");
}

// Um objeto nas mãos de alguém.
void StandardMaster_v4(char* hands, void* who, void* object) {
    game_002b8770(hands, who, object);
    if (!*reinterpret_cast<const int32_t*>(hands + 8)) return;
    for (int i = 0; i < 2; ++i)
        if (players()[i].actor && hands == reinterpret_cast<char*>(players()[i].actor) + kHeld) g_held = true;
}

// Um golpe, de quem for, em quem for.
int32_t FUN_00163408(float low, float high, void* who, void* by, uint32_t kind, int32_t unused, float* amount, int32_t* extra, void* way) {
    const bool alive = who && !(actor_get_flags(who) & kDead);
    const int32_t out = game_00163408(low, high, who, by, kind, unused, amount, extra, way);
    if (alive && actor_get_flags(who) & kDead) {
        if (kindOf(who) == "Ai_Boss_WMLeader") g_leader = true;
        if (kindOf(who) == "Ai_Boss_Key" && !g_panel && !cheating()) unlockAchievement("key-priority");
    }
    if (alive && actor_get_flags(who) & kDead && actor_get_flags(who) & kEnemy && isPlayer(by) && !cheating()) defeated(who, by);
    return out;
}

void weapon_charged_attack_update(void* spell) { const Using now(Power::punch, spell); game_00204118(spell); }
void spell_heat_vision_burn(void* spell) { const Using now(Power::heat, spell); game_00202960(spell); }
int32_t spell_grinders_hit(void* spell) { const Using now(Power::grinder, spell); return game_002323b8(spell); }
int32_t spell_fire_blast_hit(void* spell, void* at) { const Using now(Power::fire, spell); return game_002209f0(spell, at); }
void magic_fire_hurt(void* fire) { const Using now(Power::fire, fire); game_0021ec60(fire); }  // o fogo que o Fire Bolt deixa no chão
void spell_whirlwind_update(void* spell) { const Using now(Power::whirlwind, spell); game_0022c0e8(spell); }
void spell_whirlwind_release(void* spell) { const Using now(Power::whirlwind, spell); game_0022c5f8(spell); }

void* SpellWhirlwind_construct(void* spell, int32_t a, int32_t b, int32_t level, void* owner, int32_t id) {
    g_whirl = spell, g_whirled = 0;
    return game_0022a4c0(spell, a, b, level, owner, id);
}

// Alguém começa a queimar.
int32_t effect_on_fire_add(void* who, int32_t time, void* by) {
    const int32_t took = game_0011b418(who, time, by);
    if (took) g_burning[who] = Using::power;
    return took;
}

// Um quadro de quem está queimando.
int32_t EffectOnFire_v2(void* burn) {
    const auto found = g_burning.find(handle_target(static_cast<char*>(burn) + 4));
    const Using now(found == g_burning.end() ? Power::none : found->second, nullptr);
    return game_0011b728(burn);
}

// Um inimigo vira coelho; só a Zatanna faz isso.
int32_t spell_polymorph_cast(void* who, int32_t a, int32_t time, float scale) {
    const int32_t took = game_001e70d0(who, a, time, scale);
    if (took && !cheating()) {
        if (++g_rabbits == 5) unlockAchievement("pest-control");
        countAchievement("rabbit-season");
    }
    return took;
}

// Uma trapaça do menu. Estas dão algo que o save guarda, e três delas nem marca deixam.
void FUN_001115d8(uint8_t* cheats, uint32_t which) {
    if (which == 1 || which == 2 || (which >= 4 && which <= 7)) cheatsKept = true;
    game_001115d8(cheats, which);
    if (which == 4) FUN_00111260(cheats, 250 - 20);  // o jogo dá 20; aqui, os 250 do menu de quem o fez. Cabem 255
}

// O save dessas trapaças fica marcado, nos últimos quatro bytes dele, que o jogo não usa e a soma de conferência cobre. A marca anda junto do progresso (heróis e loja):
// é escrita e lida com ele, também no Continued Play, e só um jogo novo a tira.
static uint32_t* markOf(const char* place) {
    constexpr uint32_t kSize = 0xD000;
    for (const uint32_t save : {0x00667940u, 0x00674940u})  // o que vai ao cartão e a cópia de onde a fase é montada
        if (const uint32_t inside = reinterpret_cast<uintptr_t>(place) - save; inside < kSize) return &at<uint32_t>(save + kSize - 4);
    return nullptr;  // o começo do episódio, para "Restart Episode": fica como está
}
constexpr uint32_t kCheated = 0x54414843;  // "CHAT"

int32_t FUN_001ad3a8(char* to) {
    if (uint32_t* const mark = markOf(to)) *mark = cheatsKept ? kCheated : 0;
    return game_001ad3a8(to);
}

int32_t FUN_001ad4c0(char* from) {
    if (const uint32_t* const mark = markOf(from)) cheatsKept = *mark == kCheated;
    return game_001ad4c0(from);
}

void FUN_001ad2b0(int32_t keep) {  // tudo como num jogo novo
    if (!keep) cheatsKept = false;
    game_001ad2b0(keep);
}

// O script de uma fase aciona um objeto. Nestas duas ele só faz isso quando alguém acerta o código de um painel.
int32_t FUN_0025db88(void* script, int32_t* values) {
    if (text(kStage) == "e3l5") g_panel = true;
    if (text(kStage) == "e5l4" && !g_leader) unlockAchievement("fusion-ignition");  // os do reator, na luta com o líder dos marcianos
    return game_0025db88(script, values);
}

// O script de uma fase muda alguém de lado. No parque, 2 é um civil controlado e 3 é ele de volta.
int32_t FUN_00262580(void* script, int32_t* values) {
    void* const who = reinterpret_cast<void*>(values[1]);
    if (who && text(kStage) == "e2l2" && kindOf(who).starts_with("Ai_Civ")) {
        if (values[2] == 2) g_possessed.insert(who);
        if (values[2] == 3 && g_possessed.erase(who)) ++g_freed;
    }
    return game_00262580(script, values);
}

// Quem o laço prendeu.
void lasso_capture_nearby(void* lasso) {
    game_0013ad40(lasso);
    char* const self = static_cast<char*>(lasso);
    for (int i = 0; i < *reinterpret_cast<const int32_t*>(self + 0x28); ++i) g_captured.insert(handle_target(self + 0x30 + 4 * i));
}

void* Power_EffectShapeShift_construct(void* shift, void* owner, int32_t a, int32_t b, float time, float k) {
    g_shifted[shift] = owner;
    return game_001eabf0(shift, owner, a, b, time, k);
}

void Power_EffectShapeShift_destroy(void* shift, int32_t flags) {
    g_shifted.erase(shift);
    game_001ebf78(shift, flags);
}

}  // extern "C"

namespace jlh::app {

bool achievementProgress(const char* event, uint32_t& value, uint32_t& target) {
    const std::string_view name = event;
    int most = -1;
    if (achievementCount(event, value, target)) return true;
    if (name == "full-roster") value = static_cast<uint32_t>(bought()), target = kShopItems;
    else if (name == "un-limited-potential") {
        for (int i = 0; i < kHeroes; ++i) if (!saves()[i].locked) most = std::max<int>(most, saves()[i].level);
        value = static_cast<uint32_t>(std::max(most, 0)), target = 20;
    } else {
        for (int i = 0; i < kHeroes; ++i)
            if (name == kPowers[i] && ranks(i) > most) most = ranks(i), value = static_cast<uint32_t>(most), target = static_cast<uint32_t>(5 * powersOf(i));
        return most >= 0;
    }
    return true;
}

}  // namespace jlh::app
