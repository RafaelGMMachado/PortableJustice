// O estado da tarefa "gameMiscSync" e os textos fixos que ela usa.
#include "misc_sync.hpp"

extern "C" {

extern const char D_003CDBE0[];
const char D_003CDBE0[] = "Projected Free: %d KB\n";
extern const char D_003CDBF8[];
const char D_003CDBF8[] = "x:%d y:%d  Build: %s,  %s\n";
extern const char D_003CDC18[];
const char D_003CDC18[] = "Sep 23 2006";
extern const char D_003CDC28[];
const char D_003CDC28[] = "19:34:48";
extern const char D_003CDC38[];
const char D_003CDC38[] = " Prog: %d  Heap %d KB  Free: %d KB";
extern const char D_003CDC60[];
const char D_003CDC60[] = "Sound RAM Free: %d KB\n";
extern const char D_003ED798[];
const char D_003ED798[] = "current save slot = %d\n";
extern const char D_003ED7B0[];
const char D_003ED7B0[] = "Not saving to memory card or hard disk\n";
extern const char D_003ED7D8[];
const char D_003ED7D8[] = "Continue saving to memory card or hard disk\n";
extern const char D_003CA568[];
const char D_003CA568[] = "Play Movie '%s'\n";
extern const char D_003D4C08[];
const char D_003D4C08[] = "Unlocking hero %d\n";
extern const char D_003C9C38[];
const char D_003C9C38[] = "gen_bost_pkup.anm";
extern const char D_003F6E60[];
const char D_003F6E60[] = "fx.lmp";
extern const char D_003F7170[];
const char D_003F7170[] = "cs40";
extern const char D_003F7190[];
const char D_003F7190[] = "attract";
extern const char D_003F7198[];
const char D_003F7198[] = "e11l5";
extern const char* const D_003A5390[];
const char* const D_003A5390[] = {  // os vídeos, na ordem dos bits de D_003A5450
    "cs00", "cs00a", "cs01a", "cs01b", "cs02", "cs03", "cs04", "cs05a",
    "cs05b", "cs06", "cs07", "cs08", "cs09", "cs10", "cs10a", "cs11",
    "cs12", "cs14", "cs15", "cs16", "cs17", "cs18", "cs19", "cs20",
    "cs22", "cs23", "cs25", "cs26", "cs27", "cs27a", "cs28", "cs28b",
    "cs29", "cs30", "cs30a", "cs30b", "cs30twst", "cs31", "cs32", "cs33",
    "cs34", "cs34a", "cs35", "cs36", "cs37", "cs38", "cs39", "cs40"};
const char* D_003FA1D4 = "gen_texttip_act.anm";
const char* D_003FA1D8 = "gen_texttip_dac.anm";
// As sequências dos códigos secretos, em bits do direcional e dos botões.
extern const int32_t D_003C9C80[8][4], D_003C9D00[3][8];
const int32_t D_003C9C80[8][4] = {
    {0x1000, 0x2000, 0x4000, 0x8000},
    {0x2000, 0x4000, 0x8000, 0x1000},
    {0x4000, 0x8000, 0x1000, 0x2000},
    {0x8000, 0x1000, 0x2000, 0x4000},
    {0x1000, 0x1000, 0x4000, 0x4000},
    {0x8000, 0x2000, 0x8000, 0x2000},
    {0x2000, 0x4000, 0x2000, 0x4000},
    {0x4000, 0x2000, 0x4000, 0x8000}};
const int32_t D_003C9D00[3][8] = {
    {0x1000, 0x1000, 0x4000, 0x8000, 0x1000, 0x1000, 0x4000, 0x2000},
    {0x8000, 0x4000, 0x2000, 0x1000, 0x8000, 0x4000, 0x2000, 0x1000},
    {0x4000, 0x4000, 0x2000, 0x2000, 0x1000, 0x1000, 0x8000, 0x8000}};
uint16_t D_003F6E5C = 0xF000;  // os botões que entram neles

int8_t D_003FAC6A, D_003FAC6B, D_003FA1A0, D_003FA818, D_003F8054, D_003F8055, D_003A63E8[0x18];
int32_t D_003F85F4, D_003FA198, D_003FA20C, D_003FA224, D_003FA210, D_003FA158, D_003FA1AC, D_003FA164, D_003FA1A8;
int32_t D_003FA1B0, D_003FA1A4, D_003FA1B8, D_003FA0FC, D_003FA1BC, D_003FA1C0, D_003F8050, D_003FB000, D_003F7FA4;
int32_t D_003F7178, D_003F717C, D_003F7180, D_003F7184, D_003F7188, D_003FA9AC;
float D_003FA9B0;
char D_00575258[0x10], D_00575268[0x10], D_003FA9B8[8], D_003A5460[0x10], D_003A5470[0x10];
alignas(8) uint8_t D_003A5450[0x10];
CardEntry D_006D05A0[6];
SoundBlock D_00697D38[kSoundBlocks];
const void* D_003F6EFC;

}
