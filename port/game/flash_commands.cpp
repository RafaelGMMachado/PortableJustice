// Os comandos que um filme Flash manda ao jogo: GET (FUN_00335898), que preenche as variáveis e os textos de uma tela com o estado
// do jogo; UNICODE (FUN_00338008), que põe os textos traduzidos dos menus; e os que mexem no jogo, repartidos pela primeira letra:
// de A a G (FUN_00338800), de H a N (FUN_00339b40) e de V em diante (FUN_0033af58). São o C de decomp/src; aqui ficam as
// constantes e as globais que só eles usam. Os outros três estão em flash_settings.cpp.
//
// Provisório:
// - o memory card (FUN_0031c4c0) responde com uma sequência inventada, e as tarefas que carregam e apagam um jogo salvo
//   (FUN_0019b528 e FUN_0019b718) entram na lista, mas não fazem nada;
// - o banco de dados do jogo (D_003F7540) responde com valores inventados, iguais aos do teste: a carga dele não foi portada.
#include "flash_commands.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include "camera.hpp"
#include "case_io.hpp"
#include "console_memory.hpp"
#include "flash_draw.hpp"
#include "misc_sync.hpp"
#include "pose.hpp"

using namespace jlh::game;

namespace {

// O banco de dados: tabelas de linhas com campos, achadas pelo nome.
void asked(const char* what, const Name* table, const Name* row, const Name* field) {
    g_log += " " + std::string(what) + ":" + shown_text(table->text) + "," + shown_text(row->text) + "," + shown_text(field->text);
}
int32_t row_exists(void*, const Name* table, const Name* row, const Name* field) {
    const int32_t sum = table->number + row->number;
    g_log += " existe" + std::to_string(sum) + "," + shown_text(field->text);
    return sum % 4 != 2;
}
float number_of(void*, const Name* table, const Name* row, const Name* field) {
    asked("numero", table, row, field);
    const size_t size = std::strlen(table->text);
    if (!std::strcmp(field->text, "effect")) return (row->text[std::strlen(row->text) - 1] % 2 ? -0.25f : 0.25f) * static_cast<float>(size);  // o de uma melhoria
    if (!std::strcmp(table->text, "~~Heroes_Stats")) return 0.75f * static_cast<float>(field->text[std::strlen(field->text) - 1] - '0') + 0.5f;
    const size_t letters = std::strlen(row->text);
    return 250.0f * static_cast<float>(letters) - (letters && row->text[letters - 1] == '6' ? 900.75f : 0.75f);
}
int32_t integer_of(void*, const Name* table, const Name* row, const Name* field) {
    asked("inteiro", table, row, field);
    return static_cast<int32_t>(7 * std::strlen(row->text) + std::strlen(field->text));
}
int32_t find_text(void*, const Name* table, const Name* row, const Name* field, const char** found) {
    static char text[0x40];
    asked("procura", table, row, field);
    if (std::strlen(row->text) % 3 == 0) return 0;
    std::snprintf(text, sizeof text, "som_%.12s", row->text);
    *found = text;
    return 1;
}
const char* text_of(void*, const Name* table, const Name* row, const Name* field) {
    static char text[0x40];
    asked("campo", table, row, field);
    std::snprintf(text, sizeof text, "Fase %.40s", row->text);
    return text;
}
constexpr int32_t kRows = 14;
int32_t row_count(void*, const Name* table) {
    g_log += " linhas:" + shown_text(table->text);
    return kRows;
}
const char* row_name(void*, const Name* table, int32_t row) {
    static char text[0x40];
    // Os itens que se compram: melhorias ("boost_" e o tipo) e outros.
    constexpr const char* kItems[] = {"boost_luck", "boost_speed", "boost_efficiency", "boost_duration", "boost_range", "boost_damage", "boost_health", "JLH_collectible"};
    g_log += " linha" + std::to_string(row) + ":" + shown_text(table->text);
    if (table->text[2] == 'I')
        std::snprintf(text, sizeof text, "%s%d", kItems[row & 7], row >> 3 & 7);
    else
        std::snprintf(text, sizeof text, "e%dl%d", row / 5 + 1, row % 5 + 1);
    return text;
}
int32_t row_number(void*, const Name* table, const Name* row) {
    asked("acha", table, row, row);
    const auto size = static_cast<int32_t>(std::strlen(row->text));
    return size % 5 == 4 || row->text[size - 1] == '9' ? -1 : 2 * size + row->text[size - 1] % 8;
}
const auto kDatabaseClass = [] {
    std::array<VtableEntry, 25> table{};
    table[22].function = reinterpret_cast<void*>(row_number);
    table[8].function = reinterpret_cast<void*>(find_text);
    table[10].function = reinterpret_cast<void*>(number_of);
    table[11].function = reinterpret_cast<void*>(integer_of);
    table[12].function = reinterpret_cast<void*>(text_of);
    table[15].function = reinterpret_cast<void*>(row_exists);
    table[20].function = reinterpret_cast<void*>(row_count);
    table[24].function = reinterpret_cast<void*>(row_name);
    return table;
}();
const VtableEntry* g_database = kDatabaseClass.data();

int32_t g_card_calls = -1;  // quantos pedidos o memory card inventado já respondeu; -1: não é ele
struct Constant {
    uint32_t original;
    const char* text;
};

}  // namespace

extern "C" {

extern const VtableEntry** D_003F7540;
const VtableEntry** D_003F7540 = &g_database;
extern const char* D_003FA1E8;
const char* D_003FA1E8 = "english";

int32_t D_003F6E0C = 1;                    // quantas formações de heróis a fase tem (hipótese)
int32_t D_003F6E44;                        // trapaça ligada por fora dos códigos (hipótese)
float D_003F72C8 = 0.5f, D_003F7F7C = 1.0f, D_003F7F80 = 1.0f, D_003F860C = 0.7f;  // brilho, volume dos sons, da música e divisão da experiência
int32_t D_003FA9A4;                        // mostra o dano na tela
int32_t D_003FA950;                        // qual dos objetivos vale
char D_003A51E8[0x10] = "e01";             // o episódio: a letra e o número
int32_t D_003FAD8C;                        // itens comprados
uint16_t D_00575DD0[32][2];                // número do item e quantos
int32_t D_003FB004;                        // já se terminou o jogo alguma vez (hipótese)
int8_t D_003FBF4A;                         // memory cards ligados (hipótese)
char D_006D5650[0x80];                     // texto em montagem
extern Player D_006C2CA8[];
extern int32_t D_003F6E10, D_003F8058, D_003F8064, D_003FAB48;
// Da tela de escolha (character_select.cpp e flash_draw.cpp).
extern int32_t D_003FA940[2], D_003FA94C, D_003FA948, D_004C0000[2][4], D_004C0100[2][4], D_003FA1B4;
extern uint16_t D_004C0020[2][4];
extern int16_t D_004C0030[2][4], D_003F6E20[2];
extern uint64_t D_004BFFC0[2][4];
extern void *D_004C0060[2][4], *D_004C0080[2][4], *D_004C00A0[2][4], *D_004C00C0[2][4], *D_004C00E0[2][4];
extern uint8_t D_004BFD80[2][4][0x28];
extern char D_004C2200[0x5C];
extern uint8_t D_003FAF10[4];


// O que os outros comandos mudam ou leem. Os nomes são hipóteses.
int8_t D_003FA218;                         // o aviso de controle desligado está na tela
int32_t D_003FA214, D_003FA228, D_003FA234, D_003FA238;  // repetir a fase; de que jogo salvo; carregando; carregou
int32_t D_003FA23C, D_003FA240, D_003FA244, D_003FA248;  // blocos do memory card e o erro à espera
int8_t D_006D0552;                         // o memory card está formatado
int32_t D_003F75C4, D_003F7604 = 2, D_003F7EE8, D_003F7F84 = 1, D_003FA9A8;
int8_t D_003FAFE2;                         // o passo da tarefa que carrega ou apaga um jogo salvo
int32_t D_003FAFE8, D_003FAFFC, D_003FB008, D_003FB00C;
uint8_t D_00575278[0x88];                  // as opções, como vão para o jogo salvo
uint8_t D_0069E3E0[0x10];                  // a melhoria que se está vendo
extern float D_004C0040[2][4];             // o comprimento da capa de cada herói da tela de escolha
// As escolhas de cada formação, a de agora, os objetivos e os heróis emprestados ficam juntos, como no console: com quatro
// formações, a escolha e o objetivo caem no vetor seguinte.
asm(".bss\n.p2align 4\n.globl _D_004BFEC0\n_D_004BFEC0: .space 96\n.globl _D_004BFF20\n_D_004BFF20: .space 32\n"
    ".globl _D_004BFF40\n_D_004BFF40: .space 48\n.globl _D_004BFF70\n_D_004BFF70: .space 16\n.text");
// Também em sequência os heróis da tela de escolha: com quatro escolhidos no segundo lado, o jogo escreve uma casa além da tabela.
asm(".bss\n.p2align 4\n"
    ".globl _D_004BFFC0\n_D_004BFFC0: .space 64\n.globl _D_004C0000\n_D_004C0000: .space 32\n"
    ".globl _D_004C0020\n_D_004C0020: .space 16\n.globl _D_004C0030\n_D_004C0030: .space 16\n"
    ".globl _D_004C0040\n_D_004C0040: .space 32\n.globl _D_004C0060\n_D_004C0060: .space 32\n"
    ".globl _D_004C0080\n_D_004C0080: .space 32\n.globl _D_004C00A0\n_D_004C00A0: .space 32\n"
    ".globl _D_004C00C0\n_D_004C00C0: .space 32\n.globl _D_004C00E0\n_D_004C00E0: .space 32\n"
    ".globl _D_004C0100\n_D_004C0100: .space 32\n"
    ".text");
extern uint8_t D_004BFEC0[0xC0];
void* D_004BFF80[15];                      // o pacote de cada herói

#define TEXT(name, text) extern const char name[]; alignas(8) const char name[] = text;
#define SILENT(name) TEXT(name, "")  // mensagens de depuração
TEXT(D_003D0070, "~~InventoryItems") TEXT(D_003D4AC0, "~~GeneralPerLevel") TEXT(D_003D4AD8, "expPoints") TEXT(D_003EE120, "~~Levels")
TEXT(D_003EE130, "GAME_DATA") TEXT(D_003EE140, "numPlayers") TEXT(D_003EE150, "numPlayersAlive") TEXT(D_003EE160, "numBuyItems")
TEXT(D_003EE170, "curMission") TEXT(D_003EE180, "p%dcredits") TEXT(D_003EE190, "p%dskillCount") TEXT(D_003EE1A0, "p%dpower%dname")
TEXT(D_003EE1B0, "p%dlevelpower%d") TEXT(D_003EE1C0, "p%dpower%dboost%d") TEXT(D_003EE1D8, "activePlayer") TEXT(D_003EE1E8, "BOOST_INVENTORY")
TEXT(D_003EE1F8, "efficiency") TEXT(D_003EE208, "duration") TEXT(D_003EE218, "invboost%d") TEXT(D_003EE228, "collectCount")
TEXT(D_003EE238, "CHALLENGE_MISSIONS") TEXT(D_003EE250, "mission%d") TEXT(D_003EE260, "~~U:uistrings,") TEXT(D_003EE270, "CHARS_LOCKED")
TEXT(D_003EE280, "locked%d") TEXT(D_003EE290, "costumes%d") TEXT(D_003EE2A0, "CONT_COUNT") TEXT(D_003EE2B0, "contCount")
TEXT(D_003EE2C0, "CUR_COSTUME") TEXT(D_003EE2D0, "curCostume") TEXT(D_003EE2E0, "CURRENT_GAME") TEXT(D_003EE2F0, "CUTSCENES")
TEXT(D_003EE300, "~~U:uistrings") TEXT(D_003EE310, "DEVICE_COUNT") TEXT(D_003EE320, "deviceCount") TEXT(D_003EE330, "NUM_LEVELS")
TEXT(D_003EE340, "curLevel") TEXT(D_003EE350, "LEVEL_NAMES") TEXT(D_003EE360, "longName") TEXT(D_003EE370, "MISSION_OBJECTIVE")
TEXT(D_003EE388, "~~U:missionstrings,") TEXT(D_003EE3A0, "TODO - Need Mission Objective") TEXT(D_003EE3C0, "NUM_CHARS")
TEXT(D_003EE3D0, "maxSelected0") TEXT(D_003EE3E0, "maxSelected1") TEXT(D_003EE3F0, "brightness") TEXT(D_003EE400, "musicVolume")
TEXT(D_003EE410, "sfxVolume") TEXT(D_003EE420, "expSplit") TEXT(D_003EE430, "damageDisplayOn") TEXT(D_003EE440, "padVibration")
SILENT(D_003EE450) TEXT(D_003EE468, "PLATFORM") TEXT(D_003EE478, "platform") TEXT(D_003EE488, "PLAYERNM")
TEXT(D_003EE498, "playerNm%d") TEXT(D_003EE4A8, "SAVED_GAME") TEXT(D_003EE4B8, "???? & ????") TEXT(D_003EE4E0, "SAVED_GAME_DETAILS")
SILENT(D_003EE4F8) TEXT(D_003EE508, "SAVED_GAMES") TEXT(D_003EE518, "expLevelNum") TEXT(D_003EE528, "expPointsNum")
TEXT(D_003EE538, "expRequiredNum") TEXT(D_003EE548, "healthNum") TEXT(D_003EE558, "energyNum") TEXT(D_003EE568, "~~U:biostrings")
TEXT(D_003EE578, "numTeams") TEXT(D_003EE6C0, "FRONTEND") TEXT(D_003EE6E8, "SAVELOAD") TEXT(D_003F7EF8, "corrupt") TEXT(D_003F8248, "gs%d")
TEXT(D_003FA308, "EPISODE") TEXT(D_003FA310, "episode") TEXT(D_003FA318, "p%dchar") TEXT(D_003FA320, "Name") TEXT(D_003FA328, "gs2%db")
TEXT(D_003FA330, "luck") TEXT(D_003FA338, "speed") TEXT(D_003FA340, "range") TEXT(D_003FA348, "damage") TEXT(D_003FA350, "0") TEXT(D_003FA358, "name")
TEXT(D_003FA360, "1") TEXT(D_003FA368, "CHEATS") TEXT(D_003FA370, "cheat0") TEXT(D_003FA378, "cheat1") TEXT(D_003FA380, "cheat2")
TEXT(D_003FA388, "cheat3") TEXT(D_003FA390, "cheat4") TEXT(D_003FA398, "cheat7") TEXT(D_003FA3A0, "4") TEXT(D_003FA3A8, "curGame")
TEXT(D_003FA3B0, "m%d") TEXT(D_003FA3B8, "text") TEXT(D_003FA3C0, "nLevels") TEXT(D_003FA3C8, "t%d") TEXT(D_003FA3D0, " - ") TEXT(D_003FA3D8, "Msg")
TEXT(D_003FA3E0, "MODE") TEXT(D_003FA3E8, "mode") TEXT(D_003FA3F0, "OPTIONS") TEXT(D_003FA3F8, "PARENT") TEXT(D_003FA400, "2")
TEXT(D_003FA408, "highdef") TEXT(D_003FA410, "PLAYERS") TEXT(D_003FA418, "bCheat") TEXT(D_003FA420, "empty") TEXT(D_003FA428, "heading")
TEXT(D_003FA430, "????") TEXT(D_003FA438, "line1") TEXT(D_003FA440, "line2") TEXT(D_003FA448, "corrupt") TEXT(D_003FA450, "gs168c")
TEXT(D_003FA458, " %d") TEXT(D_003FA460, "gs190a") TEXT(D_003FA468, "hero%d") TEXT(D_003FA470, "gs2%da") TEXT(D_003FA478, " & ")
TEXT(D_003FA4B0, "gs178") TEXT(D_003FA4B8, "name%d") TEXT(D_003FA4C0, "gs168") TEXT(D_003FA4C8, "gs168f") TEXT(D_003FA4D0, "gameWon")
TEXT(D_003FA4D8, "STATS") TEXT(D_003FA4E0, "%d / %d") TEXT(D_003FA4E8, "_bio") TEXT(D_003FA4F0, "bio") TEXT(D_003FA4F8, "TEAMS")
TEXT(D_003FA538, "menu%d") TEXT(D_003FA540, "gs16%d") TEXT(D_003FA548, "value") TEXT(D_003FA550, "gs170") TEXT(D_003FA558, "gs169")
TEXT(D_003FA560, "PAUSE") TEXT(D_003FA568, "m1") TEXT(D_003FA570, "gs100") TEXT(D_003FA578, "m2") TEXT(D_003FA580, "gs175") TEXT(D_003FA588, "m3")
TEXT(D_003FA590, "gs120") TEXT(D_003FA598, "m4") TEXT(D_003FA5A0, "gs130") TEXT(D_003FA5A8, "gs135") TEXT(D_003FA5B0, "m5") TEXT(D_003FA5B8, "gs140")
TEXT(D_003FA5C0, "m6") TEXT(D_003FA5C8, "gs145") TEXT(D_003FA5D0, "m7") TEXT(D_003FA5D8, "gs150") TEXT(D_003FA5E0, "m8") TEXT(D_003FA5E8, "gs151")
TEXT(D_003FA5F0, "m9") TEXT(D_003FA5F8, "gs152") TEXT(D_003FA610, "text%d")
TEXT(D_003C9AE8, "wwo_armd.lmp") TEXT(D_003C9B10, "idleb.anm") TEXT(D_003C9B20, "lasso.vif") TEXT(D_003C9B30, "lasso.tex")
TEXT(D_003C9B40, "tophat.vif") TEXT(D_003C9B50, "tophat.tex") SILENT(D_003D0030) SILENT(D_003D0048) SILENT(D_003D0088)
SILENT(D_003D00A0) SILENT(D_003D00C8) SILENT(D_003D00E8) TEXT(D_003D7390, "WWToga.lmp") TEXT(D_003D73A0, "cape%d.vif")
TEXT(D_003D73B0, "cape%d.tex") SILENT(D_003D73C0) TEXT(D_003D7430, "WWtoga.lmp") TEXT(D_003EE708, "CON_MISSING")
TEXT(D_003EE718, "contIndex") TEXT(D_003EE728, "CONT1_MISSING") TEXT(D_003EE738, "CONT_MISSING") TEXT(D_003EE748, "APPLY_OPTIONS")
TEXT(D_003EE758, "AUTOSAVE_STATUS") TEXT(D_003EE768, "autosaveStatus") TEXT(D_003EE778, "BOOST_QUERY") TEXT(D_003EE788, "BUY_ITEM")
TEXT(D_003EE798, "JLH_collectible") TEXT(D_003EE7A8, "BUY_COSTUME") TEXT(D_003EE7B8, "CHAR_ADD") TEXT(D_003EE7C8, "CHAR_REMOVE")
TEXT(D_003EE7D8, "curPortrait0") TEXT(D_003EE7E8, "curPortrait%d") TEXT(D_003EE7F8, "CHAR_VIEW") TEXT(D_003EE808, "CHANGE_SAVE_SLOT")
SILENT(D_003EE820) TEXT(D_003EE838, "CHECK_DEVICE") SILENT(D_003EE848) TEXT(D_003EE858, "CHECK_FORMAT") SILENT(D_003EE868)
SILENT(D_003EE878) SILENT(D_003EE888) TEXT(D_003EE8A8, "formatted") SILENT(D_003EE8B8) SILENT(D_003EE8D8)
TEXT(D_003EE8F0, "CHECK_DEVICE_QUERY") TEXT(D_003EE908, "deviceReady") TEXT(D_003EE918, "deviceError") SILENT(D_003EE928)
TEXT(D_003EE938, "Error while formatting the memory card") TEXT(D_003EE960, "Device limit reached.") SILENT(D_003EE978)
TEXT(D_003EE998, "BLOCKS_NEEDED") SILENT(D_003EE9A8) TEXT(D_003EE9C0, "blocksNeeded") TEXT(D_003EE9D0, "CHECK_FOR_JLH")
SILENT(D_003EE9E0) TEXT(D_003EE9F0, "CHECK_FREESPACE") SILENT(D_003EEA00) TEXT(D_003EEA18, "CHECK_SAVESPACE") SILENT(D_003EEA28)
TEXT(D_003EEA50, "COUNT_EMPTY_SLOTS") TEXT(D_003EEA68, "emptyCount") TEXT(D_003EEA78, "corruptCount")
TEXT(D_003EEA88, "COMBINE_BOOSTS") TEXT(D_003EEA98, "CONTROLLER_CONNECTED") TEXT(D_003EEAB0, "secondCont")
TEXT(D_003EEAC0, "CREATE_GAME_INIT") SILENT(D_003EEAD8) TEXT(D_003EEAF0, "CREATE_GAME") SILENT(D_003EEB00)
TEXT(D_003EEB10, "CREATE_GAME_END") SILENT(D_003EEB20) TEXT(D_003EEB38, "COUNT_CUTSCENES") TEXT(D_003EEB48, "DRAW_MODEL")
TEXT(D_003EEB58, "DELETE_GAME") SILENT(D_003EEB68) TEXT(D_003EEB80, "DELETE_GAME_QUERY") TEXT(D_003EEB98, "deleteGameDone")
TEXT(D_003EEBA8, "DISMISS_TCR_MESSAGE") TEXT(D_003EEBC0, "EXIT_GAME") TEXT(D_003EEBD0, "EXIT_STATS") TEXT(D_003EEBE0, "GAME_TO_LOAD")
SILENT(D_003EEBF0) TEXT(D_003EEC48, "HIGHLIGHT_TEXT") TEXT(D_003EEC58, "INIT_REPLAY") TEXT(D_003EEC68, "IS_CHALLENGE")
TEXT(D_003EEC78, "bChallenge") TEXT(D_003EEC88, "IS_COSTUME_AVAIL") TEXT(D_003EECA0, "costumeAvail0") TEXT(D_003EECB0, "costumeAvail1")
TEXT(D_003EECC0, "IS_CREDITS_DONE") TEXT(D_003EECD0, "creditsDone") TEXT(D_003EECE0, "IS_DEBUG") TEXT(D_003EECF0, "IS_GAME_WON")
TEXT(D_003EED00, "IS_HIGHDEF") TEXT(D_003EED10, "LOAD_GAME") SILENT(D_003EED20) TEXT(D_003EED38, "LOAD_REPLAY") SILENT(D_003EED48)
TEXT(D_003EED60, "LOAD_ERROR") TEXT(D_003EED70, "loadError") TEXT(D_003EED80, "NEXT_TEAM") TEXT(D_003EF098, "VIBRATE_CONTROLLER")
TEXT(D_003EF0B0, "WAIT_FOR_PLAYER2") TEXT(D_003EF0C8, "WARP2LEVEL") SILENT(D_003EF0D8) TEXT(D_003F6E28, "vif") TEXT(D_003F6E30, "tex")
TEXT(D_003F6E80, "Cloth") TEXT(D_003F87B0, "vif") TEXT(D_003FA250, "ebonus") TEXT(D_003FA618, "noCont") TEXT(D_003FA620, "Msg1")
TEXT(D_003FA628, "Msg2") TEXT(D_003FA630, "wait") TEXT(D_003FA638, "Msg3") TEXT(D_003FA640, "Msg4") TEXT(D_003FA648, "3")
TEXT(D_003FA650, "SAVE") TEXT(D_003FA658, "error") TEXT(D_003FA660, "-1") TEXT(D_003FA668, "error1") TEXT(D_003FA670, "gs189a")
TEXT(D_003FA678, "error2") TEXT(D_003FA680, "gs183g") TEXT(D_003FA688, "FORMAT") SILENT(D_003FA690) TEXT(D_003FA698, "errorID")
TEXT(D_003FA6A0, "error3") TEXT(D_003FA6A8, "gs184e") TEXT(D_003FA6B0, "gs184i") TEXT(D_003FA6B8, "LOAD") TEXT(D_003FA6C0, "gs184d")
TEXT(D_003FA6C8, "gs187b") TEXT(D_003FA6D0, "gs187d") TEXT(D_003FA6D8, "gs185e") TEXT(D_003FA6E0, "gs189i") TEXT(D_003FA6E8, "gs188b")
TEXT(D_003FA6F0, "gs185f") TEXT(D_003FA6F8, "gs184") TEXT(D_003FA700, "gs187c") TEXT(D_003FA708, "gs187a") TEXT(D_003FA718, "cont1")
TEXT(D_003FA720, "nItems") TEXT(D_003FA728, "EXIT") TEXT(D_003FA730, "IS_BUSY") TEXT(D_003FA738, "busy") TEXT(D_003FA740, "debug")
TEXT(D_003FA748, "LOADING") TEXT(D_003FA750, "loading") TEXT(D_003FA7C8, "warpVar")
// Os que são guardados: levam o endereço original.
#define NAMES \
    NAMED(003D7080, "superman.lmp") NAMED(003D7090, "mmhunter.lmp") NAMED(003D70A0, "batman.lmp") NAMED(003D70B0, "wwoman.lmp") NAMED(003D70C0, "flash.lmp") \
    NAMED(003D70D0, "glantern.lmp") NAMED(003D70E0, "zatanna.lmp") NAMED(003D70F0, "gl_kyle.lmp") NAMED(003D7100, "gl_hal.lmp") NAMED(003D7110, "garrow.lmp") \
    NAMED(003D7120, "aquaman.lmp") NAMED(003D7130, "hawkgirl.lmp") NAMED(003D7140, "huntress.lmp") NAMED(003D7150, "supergrl.lmp") NAMED(003D7160, "bcanary.lmp") \
    NAMED(003D2410, "Delete Save Game") NAMED(003D6168, "wwo_armd.lmp") NAMED(003D6178, "hud_ww_a.lmp") \
    NAMED(003D6188, "sta_ww_a.lmp") NAMED(003D6198, "supr_blk.lmp") NAMED(003D61A8, "supr_e2.lmp") NAMED(003D61B8, "supr_kdr.lmp") \
    NAMED(003D61C8, "hud_sm_b.lmp") NAMED(003D61D8, "hud_sm_e.lmp") NAMED(003D61E8, "hud_sm_k.lmp") NAMED(003D61F8, "sta_sm_b.lmp") \
    NAMED(003D6208, "sta_sm_e.lmp") NAMED(003D6218, "sta_sm_k.lmp") NAMED(003D6228, "mm_cone.lmp") NAMED(003D6238, "mm_suit.lmp") \
    NAMED(003D6248, "hud_mm_c.lmp") NAMED(003D6258, "hud_mm_s.lmp") NAMED(003D6268, "sta_mm_c.lmp") NAMED(003D6278, "sta_mm_s.lmp") \
    NAMED(003D6288, "batm_blu.lmp") NAMED(003D6298, "batmn_tk.lmp") NAMED(003D62A8, "hud_bm_b.lmp") NAMED(003D62B8, "hud_bm_i.lmp") \
    NAMED(003D62C8, "sta_bm_b.lmp") NAMED(003D62D8, "sta_bm_i.lmp") NAMED(003D62E8, "wwtoga.lmp") NAMED(003D62F8, "wwblack.lmp") \
    NAMED(003D6308, "hud_ww_t.lmp") NAMED(003D6318, "hud_ww_b.lmp") NAMED(003D6328, "sta_ww_t.lmp") NAMED(003D6338, "sta_ww_b.lmp") \
    NAMED(003D6348, "flash_jg.lmp") NAMED(003D6358, "flash_ww.lmp") NAMED(003D6368, "hud_fl_j.lmp") NAMED(003D6378, "hud_fl_w.lmp") \
    NAMED(003D6388, "sta_fl_j.lmp") NAMED(003D6398, "sta_fl_w.lmp") NAMED(003D63A8, "glantrn2.lmp") NAMED(003D63B8, "glantrn3.lmp") \
    NAMED(003D63C8, "hud_gl_2.lmp") NAMED(003D63D8, "hud_gl_3.lmp") NAMED(003D63E8, "sta_gl_2.lmp") NAMED(003D63F8, "sta_gl_3.lmp") \
    NAMED(003D6408, "z_clasic.lmp") NAMED(003D6418, "zat_ic.lmp") NAMED(003D6428, "hud_za_b.lmp") NAMED(003D6438, "hud_za_i.lmp") \
    NAMED(003D6448, "sta_za_b.lmp") NAMED(003D6458, "sta_za_i.lmp") NAMED(003F7EF0, "Loading")
#define NAMED(name, text) TEXT(D_##name, text)
NAMES
#undef NAMED
#define NAMED(name, text) {0x##name, D_##name},
extern const Constant kNames[];
const Constant kNames[] = {NAMES};
#undef NAMED
#undef SILENT
#undef TEXT

extern const char D_003FA710[8];
alignas(8) const char D_003FA710[8] = "boost_";
extern const char* const D_003A6420[17];
const char* const D_003A6420[17] = {"none", "empty", "damage", "duration", "efficiency", "luck", "range", "speed", "quality0", "quality1", "quality2",
                                    "quality3", "quality4", "quality5", "quality6", "quality7", "none"};
// O pacote de cada herói: o de sempre, e o da roupa que ele está usando, no começo da ficha dele.
struct HeroResource {
    const char* name;
    int32_t rest[5];
};
extern const HeroResource D_003A9C20[15];
const HeroResource D_003A9C20[15] = {
    {D_003D7080, {}},
    {D_003D7090, {}},
    {D_003D70A0, {}},
    {D_003D70B0, {}},
    {D_003D70C0, {}},
    {D_003D70D0, {}},
    {D_003D70E0, {}},
    {D_003D70F0, {}},
    {D_003D7100, {}},
    {D_003D7110, {}},
    {D_003D7120, {}},
    {D_003D7130, {}},
    {D_003D7140, {}},
    {D_003D7150, {}},
    {D_003D7160, {}},
};
const char* g_hero_resources[15];
extern const char** const D_003A9BE0[15];
const char** const D_003A9BE0[15] = {&g_hero_resources[0], &g_hero_resources[1], &g_hero_resources[2], &g_hero_resources[3], &g_hero_resources[4], &g_hero_resources[5], &g_hero_resources[6], &g_hero_resources[7], &g_hero_resources[8], &g_hero_resources[9], &g_hero_resources[10], &g_hero_resources[11], &g_hero_resources[12], &g_hero_resources[13], &g_hero_resources[14]};

extern const char *const D_003A6868[16], *const D_003A68E8[21];
const char* const D_003A6868[16] = {"superman", "manhunter", "batman", "wwoman", "flash", "glantern", "zatanna", "gl_kyle",
                                    "gl_hal", "greenarrow", "aquaman", "hawkgirl", "huntress", "supergrl", "bcanary", ""};
const char* const D_003A68E8[21] = {"level0", "level1", "level2", "level3", "level4", "level5", "level6", "level7", "level8", "level9", "level10",
                                    "level11", "level12", "level13", "level14", "level15", "level16", "level17", "level18", "level19", "level20"};
// Chaves de texto: dificuldades, itens do menu principal e perguntas da tela de salvar.
extern const char *const D_003EE4C8[6], *const D_003EE6D0[6], *const D_003EE6F8[3];
const char* const D_003EE4C8[6] = {"gs187", "gs179", "gs180", "gs181", "gs182", "gs182b"};
const char* const D_003EE6D0[6] = {"gs50", "gs51", "gs52", "gs54", "gs62", "gs55"};
const char* const D_003EE6F8[3] = {"gs176", "gs177", "gs178"};

// As tarefas que esperam o memory card carregar e apagar um jogo salvo.
void FUN_0019b528() {}
void FUN_0019b718() {}

// A memória de uma capa: em build_port.py (renames), quem a cria e quem a solta chama estas em vez do alocador do jogo.
void* cape_new(int32_t size) {
    if (!has_console_memory()) return std::calloc(1, size);
    return new_console_block(size, {0x39C, 0x3A0, 0x3A4, 0x3D0});
}
void* cape_new_points(int32_t size, const char*) { return has_console_memory() ? new_console_block(size, {}) : std::calloc(1, size); }
void cape_release(void* memory) {
    if (!has_console_memory()) return std::free(memory);
    g_log += " livre" + std::to_string(console_value(memory));
}

void FUN_0015e4c0() {
    std::fprintf(stderr, "o banco de dados do jogo (FUN_0015e4c0) não foi portado\n");
    std::abort();
}

}

namespace jlh::game {

std::string shown_text(const char* text) {
    std::string result = text ? text : "(nulo)";
    for (char& letter : result)
        if (letter <= 0x20 || letter == 0x7F) letter = '?';  // char com sinal: pega também as de 0x80 em diante
    return result;
}

#define GLOBAL(name) add_console_global(0x##name, &D_##name, sizeof D_##name);
void add_command_globals() {
    GLOBAL(003F6E0C) GLOBAL(003F6E44) GLOBAL(003F72C8) GLOBAL(003F7F7C) GLOBAL(003F7F80) GLOBAL(003F860C) GLOBAL(003FA9A4) GLOBAL(003FA950)
    GLOBAL(004BFEC0) GLOBAL(003A51E8) GLOBAL(003FAD8C) GLOBAL(00575DD0) GLOBAL(003FB004) GLOBAL(003FBF4A) GLOBAL(006D5650)
    GLOBAL(003F6E10)
    GLOBAL(003FA218) GLOBAL(003FA214) GLOBAL(003FA228) GLOBAL(003FA234) GLOBAL(003FA238) GLOBAL(003FA23C) GLOBAL(003FA240) GLOBAL(003FA244)
    GLOBAL(003FA248) GLOBAL(006D0552) GLOBAL(003F75C4) GLOBAL(003F7604) GLOBAL(003F7EE8) GLOBAL(003F7F84) GLOBAL(003FA9A8) GLOBAL(003FAFE2)
    GLOBAL(003FAFE8) GLOBAL(003FAFFC) GLOBAL(003FB008) GLOBAL(003FB00C) GLOBAL(00575278) GLOBAL(0069E3E0) GLOBAL(004C0040) GLOBAL(004BFF80)
    add_console_global(0x006C2CA8, D_006C2CA8, sizeof(Player));
    for (int i = 0; i < 15; ++i) add_console_global(0x003A6940 + 0x360 * i, &g_hero_resources[i], sizeof(char*));
    for (const Constant& name : kNames) add_console_region(name.original, const_cast<char*>(name.text), std::strlen(name.text) + 1);
    add_console_region(0x0019B528, reinterpret_cast<void*>(FUN_0019b528), 1);
    add_console_region(0x0019B718, reinterpret_cast<void*>(FUN_0019b718), 1);
    add_setting_globals();
}
// As que no quadro inteiro vêm com as outras tarefas.
void add_shared_command_globals() {
    GLOBAL(003FABF0) GLOBAL(003FABF4) GLOBAL(003FABCC) GLOBAL(003F8058) GLOBAL(003FA174) GLOBAL(003FA224) GLOBAL(003FA1A8) GLOBAL(003F7DF8)
    GLOBAL(003FA818) GLOBAL(006D05A0) GLOBAL(003A5450) GLOBAL(004C0120) GLOBAL(003F6E40) GLOBAL(003FB000) GLOBAL(003FB010) GLOBAL(003FB1C8)
    GLOBAL(003A5CE0) GLOBAL(003D51A8) GLOBAL(006C2D60) GLOBAL(005ECA50) GLOBAL(00575A18) GLOBAL(003FABF8)
    GLOBAL(003FA940) GLOBAL(003FA948) GLOBAL(003FA94C) GLOBAL(004C0020) GLOBAL(004C0030) GLOBAL(004C0000) GLOBAL(004C0100) GLOBAL(004BFFC0)
    GLOBAL(004C0060) GLOBAL(004C0080) GLOBAL(004C00A0) GLOBAL(004C00C0) GLOBAL(004C00E0) GLOBAL(004BFD80) GLOBAL(003F6E20)
    GLOBAL(003FA1B8) GLOBAL(003FA1B0) GLOBAL(003FA1B4) GLOBAL(003FA198) GLOBAL(003FA230) GLOBAL(003FA20C) GLOBAL(003FA1A0)
    GLOBAL(003F7360) GLOBAL(003FAC00) GLOBAL(003FAC04) GLOBAL(003F798C) GLOBAL(003FAFE4) GLOBAL(003F7338) GLOBAL(003F733C) GLOBAL(00561580)
    GLOBAL(004C2200) GLOBAL(003F72B4) GLOBAL(00575CD0) GLOBAL(00575D50) GLOBAL(005ADA50) GLOBAL(003F7B28)
    GLOBAL(003A63E8) GLOBAL(003A5B20) GLOBAL(003F6DF8) GLOBAL(003F6DFC) GLOBAL(003FAB24) GLOBAL(003FA0FC) GLOBAL(003FA210) GLOBAL(003FAB48)
    GLOBAL(003FAB40) GLOBAL(003F8064) GLOBAL(003F7588) GLOBAL(003F6EFC) GLOBAL(00696A10) GLOBAL(006978A0) GLOBAL(003F7F78) GLOBAL(003F786C)
    GLOBAL(003F6ECC) GLOBAL(003F736C) GLOBAL(003F7D52) GLOBAL(003F7F30)
    // A pose dos heróis da tela de escolha.
    GLOBAL(003FA90C) GLOBAL(003FA910) GLOBAL(003FA904) GLOBAL(003FA908) GLOBAL(003F7370) GLOBAL(004BF300) GLOBAL(004BECC0) GLOBAL(003FAF10)
}
#undef GLOBAL

void use_invented_card() {
    g_card_calls = 0;
    use_invented_channels();
    add_setting_regions();
}
bool invented_card(int32_t command, int32_t* result, int32_t* answer) {
    if (g_card_calls < 0) return false;
    const int32_t number = ++g_card_calls;
    *answer = 1;
    if (command == 0x14) *answer = number % 5 == 0;         // ocupado
    if (command == 0x17) *answer = number * 7 % 17 % 16;    // o erro
    if (command == 9) *answer = 100 + number;               // blocos que faltam
    if ((command == 7 || command == 8) && result) *result = 100 + number;
    return true;
}

}  // namespace jlh::game
