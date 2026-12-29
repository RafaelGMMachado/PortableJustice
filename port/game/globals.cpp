// A única definição de cada global do jogo (o que cada uma é está em globals.hpp). Os dados que dependem de um
// subsistema ficam com ele: as vtables do script em script_types.cpp.
// Os valores iniciais são os do jogo; sem valor = zero.
#include "globals.hpp"

namespace jlh::game {
extern "C" {

int32_t D_003F7338;
int32_t D_003F733C;
Task D_00561580[kMaxTasks];
int32_t D_003F736C;
int32_t D_003F7370 = 1024;
int32_t D_003F7288 = 1;
int8_t D_003F729C;
int32_t D_003FAA88;
int32_t D_003F7294;
uint32_t D_003F7278;
int32_t D_003F786C;
int32_t D_003F6ECC;
int8_t D_003F798C;
int8_t D_003F7D52;
int32_t D_003F7874, D_003F7878;
Pad D_005CE798[kPads];
// D_005ECAC0 (a repetição dos botões) fica no lugar dos controles 2 e 3, como no console: o C só dá aos controles
// filtrados dois lugares, mas um jogador pode apontar para o 2 ou o 3 (D_003FB1C8).
asm(".bss\n.p2align 4\n.globl _D_005ECA50\n_D_005ECA50: .space 224\n.text");
asm(".globl _D_005ECAC0\n.set _D_005ECAC0, _D_005ECA50 + 0x70");
static_assert(sizeof(Pad) * kPads == 224 && sizeof(Pad) * 2 == 0x70);
int32_t D_003FABF4;
// D_003FABF0 vem logo depois de D_003FABE8, como no console: sem herói vivo, FUN_0010c830 lê D_003FABE8[2].
asm(".bss\n.p2align 2\n.globl _D_003FABE8\n.globl _D_003FABF0\n_D_003FABE8: .space 8\n_D_003FABF0: .space 4\n.text");
int8_t D_003FB1C8[kPads];
int32_t D_003F7DF8 = 1;
int32_t D_003FABC8, D_003FABCC, D_003FABD0, D_003FABD4;
int32_t D_003FABD8[2], D_003FABE0[2];
int32_t D_003FAC34, D_003F75AC, D_003FAACC;
int16_t D_003F75F4 = -1;
int16_t D_003FAC30[2];
char D_003FAC68, D_003FAC69;
int32_t D_003F78C0;
int8_t D_003F78BF;
int32_t D_003F72B4 = 3;
LevelRequest D_00575A18;
int32_t D_003FAD64;
char D_003FAE2D;
int32_t D_003FAE40, D_003FAE44, D_003FAE48, D_003FAE60, D_003FAE64, D_003FAE68, D_003FAE6C;
int32_t D_003FAF8C;
int8_t D_003F9EB0[2] = {1, 1};
uint8_t D_003FBF60[6];
Rumble D_006D1140[2];
uint8_t D_003F7E10;
void (*D_003F7E08)(int32_t, Pad*);
int8_t D_003FAF90[2];
PadSummary D_005ECA28[2];
int32_t D_003F7E00 = 0x120, D_003F7E04 = 0x40;
int32_t D_003F7E0C;
int32_t D_003F7CB0 = 11;
FixedHeap D_005CE3C0[kFixedHeaps];
Heap D_005CE6D8;
FreeHooks* D_003FAEEC;
int32_t D_003F7C90;
Threads D_00575E50;
int32_t D_003FADA0;
int32_t D_003F7AE8;
int32_t D_003F7D9C = 100000;
uint64_t D_003F7D88;
Vec3 D_006BC900;
float D_006BC8F0[4];
// D_006BC8F8 não é outra global: é o z do ponto da câmera e a palavra seguinte.
asm(".globl _D_006BC8F8\n.set _D_006BC8F8, _D_006BC8F0 + 8");
int8_t D_003F7D90 = 1;
int8_t D_003F7D24;
uint8_t D_003F7D91 = 1;
int32_t D_003F7318 = 35000;
char *D_003FAA64, *D_003FAA68;
Camera* D_003FABF8;
int32_t D_003F85F8 = 1;
// Antes do primeiro jogador há mais um lugar, como no console: sem jogador ativo (D_003FA174 = -1), o C lê dele.
asm(".bss\n.p2align 4\n.globl _D_006C2CA8\n_D_006C2CA8: .space 184\n.globl _D_006C2D60\n_D_006C2D60: .space 736\n.text");
static_assert(sizeof(Player) == 184 && kPlayers == 4);
int8_t D_003FAF64;
Vec3 D_005CE810[kPlayers];
ObjectNode* D_003FAF40;
ObjectNode* D_005CE840[15];
ObjectNode* D_005CE880[60];
ObjectNode* D_003FAF50;
ObjectNode* D_003FAF58;
ObjectNode* D_005CE970[kGrid][kGrid];
ObjectNode* D_005DCA70[kGrid][kGrid];
Plane D_006BEF60[6], D_006BF008[6];
int8_t D_006C1DC8[6][3], D_006C1DE0[6][3];
uint8_t D_003FAF70;
uint8_t D_005EAD70[256];
DrawEntry D_005EAE70[256];
int32_t D_003F7DA0;
LateEntry D_005EAB70[64];
Shake* D_003F7EE0;
float D_003FAC08;
int32_t D_003F7368;
int32_t D_003F853C;
Water* D_003F8544;
float D_003F8548 = 41.0f;
float D_003F854C = 4.0f;
int32_t D_003F8550 = 6;
int32_t D_003FB178;

// Nomes das tarefas e rótulo dos blocos livres. Os textos vazios são mensagens de depuração, que o port descarta.
extern const char D_003F7AF0[] = "Script";
char D_003CDC78[] = "deathTask";
extern const char D_003CE3A0[] = "", D_003CE3B8[] = "";
extern const char D_003F7CA0[] = "", D_003F7CA8[] = "", D_003D1560[] = "", D_003CBB08[] = "", D_003F7340[] = "";
extern const char D_003D1C28[] = "", D_003D1BB8[] = "";

// Câmera
int32_t D_003F6DF8, D_003F6DFC, D_003F6ED0, D_003F6ED8, D_003F6F04, D_003F72D0 = 128;
int32_t D_003F7850, D_003F7870, D_003F7F30, D_003FA97C, D_003FAA60, D_003FAB24;
int32_t D_003FAC00, D_003FAC04, D_003FAC48, D_003FAC4C;
int8_t D_003F78C8, D_003F78C9, D_003F7E90, D_003F8540, D_003FAE29;
float D_003F8594 = 1024.0f, D_003FABAC, D_003FB194;
uint32_t D_003FAD08[2];
char D_003F6E00[8] = "Cambar";
// Desenho do cenário
char D_003F6F38;
int8_t D_003F8534 = 1, D_003F8535 = 1, D_003F845C;
int8_t D_006A6800[0x9C40];
char* D_006B0440[64];
AnimationPool D_006BF160[kAnimationPools];
void* D_003FAC74;
int32_t D_003FAC64;
uint16_t D_003F7758[4] = {128, 128, 128, 0};
char D_003F7760[8] = "vif", D_003F76B0[8] = "tex";
int32_t D_003F8558 = 98, D_003F855C = 98, D_003FB154, D_003FB158;
float D_003F8560 = 0.0234375f, D_003F8564 = 0.0234375f;
void* D_003F8598;
Water *D_003FB16C, *D_003FB170;
char D_006BF108[0x58], D_006BF0B0[0x58];
Light *D_005760F8[kLightCells][kLightCells], *D_003FADB4;
LightSlot D_006BD310[kLightSlots];
asm(".globl _D_006BD318\n.set _D_006BD318, _D_006BD310 + 8");
int16_t D_004D5848[256];
int32_t D_003FB198;
uint32_t D_003F7E94;
Spark D_005EDD00[kSparks];
int32_t D_003F7B28;
LoadedLump D_005ADA50[kLumps];
PoseBuffer *D_003FA910, *D_003FA90C, D_004BF300, D_004BECC0;
uint8_t D_004BF920[300][2];
int8_t D_006978A0[0x68];
int16_t D_00697908[128];
float D_004BFB78[130];
void (*D_003FA914)(int32_t, Vec3*);
int32_t D_003F8578;
char D_003C97B0[] = "", D_003C9880[] = "";
float D_003F8530 = 1.0f;
uint16_t D_003F85B0[4] = {128, 128, 128, 0};
extern const char D_003F8568[] = "%s.tex", D_003F8570[] = "%s.lmp", D_003F85A0[] = "%s.vif", D_003F85A8[] = "%s.anm";
char D_003D0348[] = "", D_003D0600[] = "";
SceneLight D_00576068;
Vec3 D_005760D8, D_005760E8;
int32_t D_003F7AF8 = 1, D_003F7AFC = 1;
float D_003F7B00;
int32_t D_003F7B04, D_003F7B08, D_003F7B0C, D_003F7B14;
Light* D_0057DF88[2];
// As cores e as escalas ficam seguidas, como no console: o C lê cada cor ora por canal, ora como um vetor de quatro.
asm(".bss\n.p2align 3\n.globl _D_003FADB8\n_D_003FADB8: .space 0x24\n.text");
#define LIGHT_PART(name, offset) asm(".globl _" #name "\n.set _" #name ", _D_003FADB8 + " #offset);
LIGHT_PART(D_003FADBA, 0x02) LIGHT_PART(D_003FADBC, 0x04) LIGHT_PART(D_003FADBE, 0x06)
LIGHT_PART(D_003FADC0, 0x08) LIGHT_PART(D_003FADC2, 0x0A) LIGHT_PART(D_003FADC4, 0x0C) LIGHT_PART(D_003FADC6, 0x0E)
LIGHT_PART(D_003FADC8, 0x10) LIGHT_PART(D_003FADCA, 0x12) LIGHT_PART(D_003FADCC, 0x14) LIGHT_PART(D_003FADCE, 0x16)
LIGHT_PART(D_003FADD0, 0x18) LIGHT_PART(D_003FADD4, 0x1C) LIGHT_PART(D_003FADD8, 0x20)
#undef LIGHT_PART
uint8_t D_006BC958[16][0xA0];
int32_t D_00656C00[kParticleTypes];
EmitterLook D_00656C80[kParticleTypes];
ParticleBlock D_00616AF8[kParticleBlocks];
Particle D_00616C00[kParticleBlocks][256];
ParticleBlock* D_003FAFA4;
uint16_t D_003FAFA8;
ParticleSpace D_005ECC60, D_005F4558[16];
ParticleGroup* D_003F7E9C = D_005ECC60.groups;
ParticleSpace* D_003F7EA0;
int32_t D_003F7EA4, D_003F7EA8 = 1;
int32_t D_003A59E0[4] = {12, 30, 60, 90};
Trail D_00657480[kTrails];
int32_t D_003FAA6C, D_003F7B20;
char D_003F7EB0[8] = "vu.lmp", D_003D1F20[16] = "vu1swoosh.bin", D_003D1F30[] = "engine.lmp",
     D_003D1F40[] = "particletex.tex", D_003D1F50[] = "blank.tex", D_003D1F60[] = "trail.tex";
CachedTexture D_005EDC60 = {0, D_003D1F30, D_003D1F40, nullptr}, D_005EDC70 = {0, D_003D1F30, D_003D1F50, nullptr},
              D_005EDC80 = {0, D_003D1F30, D_003D1F60, nullptr};
extern const float D_003A59F0[10] = {0, 32, 64, 96, 128, 224, 256, 288, 351, 447};
int32_t D_006168F8[64][2], D_003FAFAC, D_003FAFB0;
ParticleLine D_005EFD00[kLines];
Bolt D_006048D8[kBolts];
// O espaço do mundo tem as distorções nos grupos 12 a 15.
asm(".globl _D_005ECD20\n.set _D_005ECD20, _D_005ECC60 + 0xC0");
Vec3 D_00575180[4], D_005751B0[4];
float D_003F7608 = 1.0f, D_003FAC78, D_003FAC7C, D_003FAC80, D_003FAC84, D_003FAC88, D_003FAE08, D_003FAE0C;
int32_t D_003F7610[2], D_003FABA8, D_003FAE10, D_003FAE14, D_003FAE18, D_003FAE1C, D_003F7C40, D_003F7C44;
extern const float D_003CE7E8[3][2] = {{320, 240}, {320, 400}, {320, 490}}, D_003CE800[3] = {0.9f, 0.5f, 0},
                   D_003CE810[3] = {16, 10, 10}, D_003CE820[3] = {6, 5, 5}, D_003CE830[3][2] = {{320, 240}, {120, 100}, {0, 0}},
                   D_003A5750[3][2] = {{0, -1}, {-0.75f, 1}, {0.75f, 1}};
uint8_t D_005B6BD0[kMapSide][kMapSide][2];
MapMark D_005B6A80[kMapMarks];
void* D_003FAC8C;
char D_00682340[0x10C8];
uint16_t D_003F7F78;
PlayingSound D_00696A10[kSounds];
char D_003F7618[8] = "fx.lmp", D_003CDD00[] = "gen_map_act_a.anm", D_003CDD18[] = "gen_map_min_a.anm",
     D_003CDD30[] = "gen_map_deact_a.anm", D_003F7C48[8] = "vu.lmp", D_003D0800[] = "vu1map.bin";
extern const char D_003CDD48[] = "", D_003CDD78[] = "", D_003D3670[] = "", D_003D36C8[] = "";
// Tabela da newlib com os tipos das letras; aqui só os bits consultados: 1 = maiúscula, 4 = algarismo. O jogo usa a letra com
// sinal como índice, e as de 0x80 em diante caem nos 128 bytes anteriores, que são outros dados do executável.
struct Letters {
    uint8_t before[128] = {}, kind[256] = {};
    constexpr Letters() {
        constexpr uint32_t kUpper[4] = {0x69E9A100, 0x55F67321, 0xFC6188D5, 0x0643EEDD}, kDigit[4] = {0xB83879C0, 0x8354D679, 0xFDD4FC03, 0x0046E464};
        for (int i = 0; i < 128; ++i) before[i] = (kUpper[i / 32] >> i % 32 & 1) | (kDigit[i / 32] >> i % 32 & 1) << 2;
        for (int letter = 'A'; letter <= 'Z'; ++letter) kind[letter] = 1;
        for (int letter = '0'; letter <= '9'; ++letter) kind[letter] = 4;
    }
};
extern const Letters g_letters = {};
asm(".globl _D_003F5A81\n.set _D_003F5A81, _g_letters + 128");
int8_t D_003F73E0 = 1;
int32_t D_003F73D8, D_003F73F0, D_003F7360, D_003FAAE0;
FloorTile D_00561A50[kFloorTiles], *D_00571A50[kFloorGrid][kFloorGrid], *D_003F73DC;
FloorWave D_00561910[kFloorWaves];
CachedTexture D_00561900;
int64_t D_003F72A0, D_003F72A8;
char D_003F73E8[8] = "vu.lmp", D_003CBBE8[] = "vu1floor.bin", D_003CBC28[] = "engine.lmp", D_003CBC38[] = "floorsprite.tex";
WindowList* D_003F7AE0;
// Seguidas, como no console: o jogador vem de D_003FB1C8 e pode passar do fim de D_003F7978.
asm(".bss\n.p2align 3\n.globl _D_003F7968\n_D_003F7968: .space 0x24\n.text");
#define HUD_PART(name, offset) asm(".globl _" #name "\n.set _" #name ", _D_003F7968 + " #offset);
HUD_PART(D_003F7970, 0x08) HUD_PART(D_003F7978, 0x10) HUD_PART(D_003F7980, 0x18) HUD_PART(D_003F7982, 0x1A)
HUD_PART(D_003F7984, 0x1C) HUD_PART(D_003F7988, 0x20)
#undef HUD_PART
int32_t D_003FAFE4;
void* D_003F79B0;
ActorLink *D_003FAD40, *D_003FAD48, *D_003FADE4;
BossLink* D_003FBB98;
alignas(16) char D_006C7400[0x80];  // o ator que FUN_0025a200 trata como nenhum
int32_t D_003F7884, D_003FAD60, D_003FACB8[2], D_003F7960, D_003F7964, D_003FAD58;
int16_t D_003F7930[2] = {128, 128}, D_003F7938[2] = {-4, -4}, D_003FAD52;
float D_003F7928;
int8_t D_003FAD4C;
char D_00575C08[0xC8], D_00575CD0[0x80], D_00575D50[0x80], D_006CB7D0[0x80];
int32_t D_003F7380 = 9, D_003F7334, D_003F72BC, D_003F72C0 = 447;
int8_t D_003F7374 = 1;
int32_t D_004D5B78[3];
int32_t D_003FAB08, D_003FAB0C, D_003FAB10, D_003FAB14, D_003FAB18, D_003FAB1C, D_003F73F8 = -1, D_003F73FC = -1;
int32_t D_003FAAF8;  // cor do texto; o último byte também é lido sozinho
asm(".globl _D_003FAAFB\n.set _D_003FAAFB, _D_003FAAF8 + 3");
void* D_003FAB00;
void* D_003FAB04;
uint32_t D_00572860[4];  // o pacote de texto em montagem
uint8_t D_003A5CE0[kHeroes * 0x78];
asm(".globl _D_003A5CF4\n.set _D_003A5CF4, _D_003A5CE0 + 0x14");  // os poderes, dentro da ficha
alignas(4) uint8_t D_004C0120[0x24];
int32_t D_003F6E40, D_003FA174 = -1, D_003FA230, D_003F75B8, D_003F7990 = -1, D_003FAB40, D_003F6E08, D_003FB010;
int8_t D_003F7EC8;
uint8_t D_003FAC53, D_003F7890;
char D_003A6608[0x24];
void *D_003F7378, *D_003F7580, *D_003F7584, *D_003F7588, *D_003FAAFC;
void *D_003F7900, *D_003F7904, *D_003F7908, *D_003F790C, *D_003F7910, *D_003F7914, *D_003F7918;
void *D_003F7920[2], *D_003F78EC, *D_003F78D8, *D_003F78DC, *D_003F78E0, *D_003F78E4, *D_003F78E8, *D_003F78F0[2];
asm(".globl _D_003FB1C9\n.set _D_003FB1C9, _D_003FB1C8 + 1");  // o controle do segundo jogador
asm(".globl _D_003F7924\n.set _D_003F7924, _D_003F7920 + 4");
void *D_003F78F8, *D_003F78FC, *D_003F7958[2], *D_003F793C, *D_003F7940, *D_003A5598[4];
void* D_003D51A8[kHeroes][10];
PowerIcon D_00575AD8[2][5];
void* D_003A5B20[kPowers];
void* D_003F81D0;
uint8_t D_006B78F0[16];  // quem a preenche é a partida do renderizador; aqui só o endereço vai nos pacotes
asm(".globl _D_00575A21\n.set _D_00575A21, _D_00575A18 + 9");  // o nome da fase, dentro do pedido
asm(".globl _D_00575A22\n.set _D_00575A22, _D_00575A18 + 10");  // e sem a primeira letra
asm(".globl _D_006C2E84\n.set _D_006C2E84, _D_006C2D60 + 0x124");  // o ator do segundo jogador
static_assert(sizeof(Player) + offsetof(Player, actor) == 0x124);
extern const int32_t D_003CEA28[5] = {102, 55, 9, 55, 9};  // altura de cada ícone do menu de poderes
char D_003F79C8[8] = "gschksv", D_003CEA40[] = "gsNoController%dTitle", D_003CEA58[] = "gsNoControllerPS2%d";
char D_003D5668[] = "hud_msg.lmp", D_003D5678[] = "tiletopleft.tex", D_003D5688[] = "tiletopright.tex",
     D_003D56A0[] = "tilebotleft.tex", D_003D56B0[] = "tilebotright.tex", D_003D56C8[] = "tileleft.tex",
     D_003D56D8[] = "tileright.tex", D_003D56E8[] = "tilebot.tex", D_003D56F8[] = "tiletop.tex", D_003D5708[] = "tilecenter.tex";
extern const char D_003CFA88[] = "";
char D_003CF2D0[] = "BriefMsg";
extern const char D_003CFDF0[] = "", D_003CFDC8[] = "", D_003F7CC8[] = "";
extern const char D_003D1E88[] = "", D_003D1EC8[] = "";
char D_003C99B8[] = ">>>  CAMERA FIRST TIME  <<<\n";
char D_003C99D8[] = ">>>  CAMERA SUPRESS NEXT FIRST TIME  <<<\n";
char D_003C9A08[] = "set camera mode to %d\n";
char D_003C9A60[] = "Camera Info: Failed to obtain target.  (Everyone must be dead)\n";
int32_t D_00575A38[2][8], D_00575A78[2][8];
void* D_00575530[64];
float D_006BC800[12];
float D_006BC830[16], D_006BC870[16], D_006BC8B0[16];
Vec3 D_006BEFC0[6], D_006BF068[6];
}
}  // namespace jlh::game
