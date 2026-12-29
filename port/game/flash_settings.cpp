// Os outros três comandos que um filme Flash manda ao jogo: SET (FUN_00337a30), que muda uma opção; CHEAT (FUN_00337e00), as
// trapaças; e os de O a U (FUN_00339ff0): tocar som e cena, encaixar melhorias, gastar pontos, rolar um texto, começar um jogo.
// São o C de decomp/src; aqui ficam as constantes, as globais que só eles usam e as fronteiras.
//
// Provisório, só registra a chamada:
// - o volume dos sons e da música (FUN_001a2f00) e as falas dos heróis (FUN_001a0ed0): o som não foi portado;
// - abrir, fechar e mudar o volume de um vídeo (FUN_0031c540 a FUN_0031c658);
// - o objeto de quem joga pelo segundo jogador (FUN_001e3708) e o que guarda a vida e a energia de um herói (FUN_00382778).
#include <array>
#include <cstdint>
#include <cstring>
#include <string>

#include "case_io.hpp"
#include "console_memory.hpp"
#include "flash_commands.hpp"
#include "misc_sync.hpp"

using namespace jlh::game;

namespace {

int32_t g_channel_calls = -1;  // quantas vezes se perguntou por um canal ou um vídeo, nos quadros avulsos; -1: não é um deles

void called(const char* what, const std::string& values) { g_log += " " + std::string(what) + values; }
std::string bits_of(float value) {
    int32_t bits;
    std::memcpy(&bits, &value, 4);
    return std::to_string(bits);
}

// Quem joga pelo segundo jogador: entra (método 1) e sai (método 3).
void partner_enters(void*, int32_t player) { called("parceiro-entra", std::to_string(player)); }
void partner_leaves(void* partner) { called("parceiro-sai", std::to_string(console_value(partner))); }
const auto kPartnerClass = [] {
    std::array<VtableEntry, 18> table{};
    table[1].function = reinterpret_cast<void*>(partner_enters);
    table[3].function = reinterpret_cast<void*>(partner_leaves);
    return table;
}();

// As partes de um herói, e a que recupera a vida e a energia dele: tempo de espera e quanto por segundo.
struct Part {
    int32_t f0, f4;
    const VtableEntry* methods;
};
template <int method>
void set_whole(void*, int32_t value) { called("recupera", std::to_string(method) + "," + std::to_string(value)); }
template <int method>
void set_real(void*, float value) { called("recupera", std::to_string(method) + "," + bits_of(value)); }
const auto kRecoveryClass = [] {
    std::array<VtableEntry, 38> table{};
    table[24].function = reinterpret_cast<void*>(set_whole<24>);
    table[25].function = reinterpret_cast<void*>(set_whole<25>);
    table[27].function = reinterpret_cast<void*>(set_real<27>);
    table[32].function = reinterpret_cast<void*>(set_whole<32>);
    table[33].function = reinterpret_cast<void*>(set_whole<33>);
    table[34].function = reinterpret_cast<void*>(set_whole<34>);
    table[37].function = reinterpret_cast<void*>(set_real<37>);
    return table;
}();
Part g_recovery = {0, 0, kRecoveryClass.data()};
int32_t g_kind;  // o tipo da parte procurada; só o endereço importa
void* find_part(void*, const void* kind) { return kind == &g_kind ? &g_recovery : nullptr; }
const auto kPartsClass = [] {
    std::array<VtableEntry, 5> table{};
    table[4].function = reinterpret_cast<void*>(find_part);
    return table;
}();
const VtableEntry* g_parts = kPartsClass.data();
void* hero_parts(void*) { return &g_parts; }
void* hero_without_part(void*) {
    static std::array<VtableEntry, 5> table{};
    static const VtableEntry* parts = table.data();
    table[4].function = reinterpret_cast<void*>(+[](void*, const void*) -> void* { return nullptr; });
    return &parts;
}
template <void* (*parts)(void*)>
std::array<VtableEntry, 43> hero_class() {
    std::array<VtableEntry, 43> table{};
    table[42].function = reinterpret_cast<void*>(parts);
    return table;
}
std::array<VtableEntry, 43> g_hero_classes[] = {hero_class<hero_parts>(), hero_class<hero_without_part>()};

}  // namespace

extern "C" {

int32_t D_003F6E48;                        // a melhoria da vez em FREE_BOOSTS
int8_t D_003F789E;                         // cala os heróis (hipótese)
float D_003F7F88 = 1.0f;                   // quanto a música vale agora
int32_t D_003FA22C;                        // em que jogo salvo gravar
struct Pair {
    int32_t first, second;
};
extern const Pair D_003FA760[1];
const Pair D_003FA760[1] = {{0, 1}};
uint8_t D_006C1DF8[2][0x5AC];              // o que cada jogador tem em andamento: golpes, recargas (hipótese)
struct Partner {
    const VtableEntry* methods;
    uint8_t rest[0x1F8];
};
Partner D_006C3380[2] = {{kPartnerClass.data(), {}}, {kPartnerClass.data(), {}}};

#define TEXT(name, text) extern const char name[]; alignas(8) const char name[] = text;
#define SILENT(name) TEXT(name, "")  // mensagens de depuração
TEXT(D_003C9C28, "JLH_collectible") TEXT(D_003D4AE8, "statPoints") TEXT(D_003D4AF8, "~~HitPointsPerLevel")
TEXT(D_003D4B10, "~~PowerPerLevel") TEXT(D_003D4B20, "exHealth") TEXT(D_003D4B30, "~~Heroes_Stats")
TEXT(D_003D4B50, "recovDelayHealth") TEXT(D_003D4B68, "recovDelayPower") TEXT(D_003D4B78, "recovRateHealth")
TEXT(D_003D4B88, "recovRatePower") TEXT(D_003D4BF0, "~~Combat_Spe_speed") TEXT(D_003D5F50, "stunDuration")
TEXT(D_003D5F60, "~~Combat_Dur_stunDuration") TEXT(D_003D7698, "~~HitPointsPerLevel") TEXT(D_003D76B0, "~~PowerPerLevel")
TEXT(D_003D77A8, "idlenorm_%d") TEXT(D_003D77B8, "idlerare_%d") TEXT(D_003D77C8, "allydown_%d")
TEXT(D_003D77D8, "lowhealth_%d") TEXT(D_003D77E8, "lowpower_%d") TEXT(D_003D77F8, "herometer_%d") TEXT(D_003D7808, "invent_%d")
TEXT(D_003D7818, "pick1_%d") TEXT(D_003D7828, "pick2_%d") TEXT(D_003D7838, "~~Hero_sounds") TEXT(D_003EE588, "BRIGHTNESS")
TEXT(D_003EE598, "DAMAGE_DISPLAY") TEXT(D_003EE5A8, "EXP_SPLIT") TEXT(D_003EE5B8, "LINE_SPACING")
TEXT(D_003EE5C8, "MUSIC_VOLUME") TEXT(D_003EE5D8, "PAD_VIBRATION") TEXT(D_003EE5E8, "SFX_VOLUME")
TEXT(D_003EE5F8, "SUBTITLESON") TEXT(D_003EE608, "TEXT_COLOR") TEXT(D_003EE618, "ALL_HEROES") TEXT(D_003EE628, "CAPTURE_CAM")
TEXT(D_003EE638, "FREE_BOOSTS") TEXT(D_003EE648, "FREE_SHIELDS") TEXT(D_003EE658, "INVULNERABLE")
TEXT(D_003EE668, "SUPER_DAMAGE") TEXT(D_003EE678, "UNLIMITED_ENERGY") TEXT(D_003EE690, "EXPERIENCE_LEVEL")
TEXT(D_003EE6A8, "SUPERPOWER_LEVEL") TEXT(D_003EED90, "PLAY_SOUND") TEXT(D_003EEDB8, "PLAY_FRONTEND_SOUND")
TEXT(D_003EEDD0, "PLAY_CINEMATIC") TEXT(D_003EEDE0, "PREVIOUS_TEAM") TEXT(D_003EEDF0, "curPortrait1")
TEXT(D_003EEE00, "REENTER_STATS") TEXT(D_003EEE10, "REVERT_OPTIONS") TEXT(D_003EEE20, "RESET_CONTROLLER")
TEXT(D_003EEE38, "RESTART_EPISODE") TEXT(D_003EEE48, "SLOT_BOOST") TEXT(D_003EEE58, "~~HitPointsPerLevel")
TEXT(D_003EEE70, "~~PowerPerLevel") TEXT(D_003EEE80, "SPACE_NEEDED") TEXT(D_003EEEA0, "spaceNeeded")
TEXT(D_003EEEB0, "RETRIEVE_HAVE_ITEM") TEXT(D_003EEEC8, "haveitem%d") TEXT(D_003EEED8, "RETRIEVE_COSTUME")
TEXT(D_003EEEF0, "costume%d") TEXT(D_003EEF00, "SAVE_COSTUME") TEXT(D_003EEF40, "SAVE_HAVE_ITEM")
TEXT(D_003EEF50, "SCRIPTSTRINGS") TEXT(D_003EEF60, "~~U:scriptstrings") TEXT(D_003EEF78, "SHOW_CREDITS")
TEXT(D_003EEF88, "START_IN_CREDITS") TEXT(D_003EEFA0, "startInCredits") TEXT(D_003EEFB0, "SLOT_TO_SAVE")
TEXT(D_003EEFC0, "START_GAME") TEXT(D_003EEFD0, "TEXT_QUERY") TEXT(D_003EEFE0, "DownArrow")
TEXT(D_003EEFF0, "TEXT_SCROLL_DOWN") TEXT(D_003EF008, "TEXT_SCROLL_UP") TEXT(D_003EF018, "TOTAL_SAVE_SIZE")
TEXT(D_003EF040, "UISTRING") TEXT(D_003EF050, "UISTRING_CONCAT") TEXT(D_003EF060, "UISTRING_TEAM")
TEXT(D_003EF070, "UNHIGHLIGHT_TEXT") TEXT(D_003EF088, "USE_CREDIT") TEXT(D_003F6E50, "%s%d") TEXT(D_003F6E58, "JLH")
TEXT(D_003F8240, "speed") TEXT(D_003F8250, "exPower") TEXT(D_003F8270, "%d") TEXT(D_003F8288, "effect")
TEXT(D_003F8848, "swap_%d") TEXT(D_003F8858, ".vag") TEXT(D_003FA500, "HUD") TEXT(D_003FA758, "PDONE")
TEXT(D_003FA768, "PRINT") TEXT(D_003FA778, "SWAP") TEXT(D_003FA780, "TEXT_DY") TEXT(D_003FA788, "UpArrow")
TEXT(D_003FA790, "on") TEXT(D_003FA798, "off") TEXT(D_003FA7A0, "gs216a") TEXT(D_003FA7A8, "gs216b") TEXT(D_003FA7B0, "")
TEXT(D_003FA7B8, "msgTeam") TEXT(D_003FA7C0, "UNPAUSE") SILENT(D_003C9C18) SILENT(D_003EEDA0) SILENT(D_003EEE90)
SILENT(D_003EEF10) SILENT(D_003EF028) SILENT(D_003FA770)
// Copiados em palavras de 8 bytes.
TEXT(D_003D4B40, "~~Health\0\0\0\0\0\0\0") TEXT(D_003F8258, "~~Power") TEXT(D_003F8260, "~~Recov") TEXT(D_003F8268, "boost_\0") TEXT(D_003F8850, "spend_1")
#undef SILENT
#undef TEXT

extern const char* const D_003A51F8[6];  // as melhorias da trapaça FREE_BOOSTS
const char* const D_003A51F8[6] = {
    "boost_luck", "boost_damage", "boost_range", "boost_speed", "boost_efficiency", "boost_duration"};
extern const char* const D_003A6400[8];  // o pedaço do nome da tabela de cada tipo de melhoria
const char* const D_003A6400[8] = {
    "_None_", "_Empty_", "_Dam_", "_Dur_", "_Eff_", "_Luc_", "_Ran_", "_Spe_"};
extern const char* const D_003A6440[8];  // a qualidade de uma melhoria
const char* const D_003A6440[8] = {
    "quality0", "quality1", "quality2", "quality3", "quality4", "quality5", "quality6", "quality7"};
extern const char* const D_003A6828[15];  // o nome de cada herói no banco de dados
const char* const D_003A6828[15] = {
    "Superman", "MartianManhunter", "Batman", "WonderWoman", "Flash", "GreenLantern", "Zatanna", "GreenLantern",
    "GreenLantern", "GreenArrow", "Aquaman", "Hawkgirl", "Huntress", "Supergirl", "BlackCanary"};
extern const char* const D_003A68A8[15];  // as falas dele
const char* const D_003A68A8[15] = {
    "SM_react", "MM_react", "BM_react", "WW_react", "FL_react", "GL_react", "ZA_react", "HK_react", "HK_react", "GA_react",
    "AQ_react", "HG_react", "HU_react", "SG_react", "BC_react"};
extern const char* const D_003A9DA8[15];  // a tabela de combate dele; a ordem é a do jogo, com três lanternas seguidas
const char* const D_003A9DA8[15] = {
    "~~SM_Combat", "~~MM_Combat", "~~BM_Combat", "~~WW_Combat", "~~FL_Combat", "~~GL_Combat", "~~GL_Combat", "~~GL_Combat",
    "~~ZA_Combat", "~~GA_Combat", "~~AQ_Combat", "~~HG_Combat", "~~HU_Combat", "~~SG_Combat", "~~BC_Combat"};
extern const char* const D_003A9DE8[6];  // o nível de um poder
const char* const D_003A9DE8[6] = {
    "level0", "level1", "level2", "level3", "level4", "level5"};

int32_t FUN_001a1cb8(int32_t channel) {
    called("canal", std::to_string(channel));
    return g_channel_calls >= 0 && ++g_channel_calls % 3 == 0 ? 0x21 : 0;
}
void FUN_001a2f00(int32_t channel, float volume) { called("volume", std::to_string(channel) + "," + bits_of(volume)); }
void FUN_001a0ed0(int32_t channel, const char* name, int32_t flags) {
    called("fala", std::to_string(channel) + "," + shown_text(name) + "," + std::to_string(flags));
}
int32_t FUN_0031c578() {
    called("video-toca", "");
    return g_channel_calls >= 0 && ++g_channel_calls % 2;
}
void FUN_0031c5f8(float volume) { called("video-volume", bits_of(volume)); }
void FUN_0031c618(const char* name) { called("video-menu:", shown_text(name)); }
void FUN_0031c540(int32_t now) { called("video-fecha", std::to_string(now)); }
void FUN_0031c5a8(const char* name) { called("video-abre:", shown_text(name)); }
void FUN_0031c658() { called("video-menu-fecha", ""); }
Partner* FUN_001e3708(int32_t player) { return &D_006C3380[player]; }
const void* FUN_00382778() { return &g_kind; }

}

namespace jlh::game {

void use_invented_channels() { g_channel_calls = 0; }

#define GLOBAL(name) add_console_global(0x##name, &D_##name, sizeof D_##name);
void add_setting_globals() {
    GLOBAL(003F6E48) GLOBAL(003F789E) GLOBAL(003F7F88) GLOBAL(003FA22C) GLOBAL(006C1DF8) GLOBAL(006C3380)
}
// As classes que o teste dá aos heróis e ao parceiro inventados.
void add_setting_regions() {
    add_console_region(0x01FC5000, g_hero_classes[0].data(), sizeof g_hero_classes[0]);
    add_console_region(0x01FC5180, g_hero_classes[1].data(), sizeof g_hero_classes[1]);
    add_console_region(0x01FC5300, const_cast<VtableEntry*>(kPartnerClass.data()), sizeof kPartnerClass);
}
#undef GLOBAL

}  // namespace jlh::game
