// Globais do jogo que os subsistemas portados usam, com o nome que têm em decomp/src. Cada uma é definida uma
// vez só, em globals.cpp: uma segunda definição em qualquer ferramenta é erro de ligação. Os nomes dos campos
// são hipóteses; os tamanhos e as posições vêm do código original.
#include "../../decomp/include/function_names.h"
#pragma once
#include <cstddef>
#include <cstdint>

#include "cxx_runtime.hpp"
#include "water.hpp"

namespace jlh::game {

// --- tarefas por quadro ---------------------------------------------------------------------------------------
constexpr int kMaxTasks = 32;
enum TaskFlags : int32_t { kTaskDraw = 1 };  // sem esta flag, a tarefa roda a cada passo de lógica

struct Task {
    void (*function)();
    int32_t priority;
    const char* name;
    int32_t flags;
};
static_assert(sizeof(void*) == 4 && sizeof(Task) == 16);

// --- controles e vibração -------------------------------------------------------------------------------------
constexpr int kPads = 4;

struct Pad {
    char name[4];          // nome da porta, para a interface
    int32_t connected;     // passos até dar o controle por desligado (hipótese)
    int32_t active;        // passos até dar o controle por parado (hipótese)
    int32_t held, pressed, repeat;
    float stick[4];        // dois sticks, x e y, de -1 a 1
    int32_t small_frames, rumble_frames;  // motor fraco e motor forte
    float rumble_strength, rumble_step;
};
static_assert(sizeof(Pad) == 0x38 && offsetof(Pad, held) == 0xC && offsetof(Pad, rumble_frames) == 0x2C);

// Vibração mandada ao controle por último (FUN_0031cc08): motor forte e fraco.
struct Rumble {
    int32_t big, small;
};

// Fase pedida ao laço principal (D_00575A18): quando `pending` não é zero, o laço a carrega.
struct LevelRequest {
    char pending;
    char pad1[8];
    char name[9];
    char f12;
};
static_assert(sizeof(LevelRequest) == 19);

// O que a leitura entrega a FUN_0018a110.
struct PadOutput {
    uint16_t buttons;
    uint8_t sticks[4];
    uint8_t pressure_l1, pressure_r1;
};
static_assert(sizeof(PadOutput) == 8);
// Cópia resumida de cada controle (D_005ECA28) e o que se guarda para a repetição (D_005ECAC0).
struct PadSummary {
    uint32_t buttons;
    float stick[4];
};
struct PadRepeat {
    int32_t buttons, count;
};

// --- heaps ----------------------------------------------------------------------------------------------------
constexpr int kFixedHeaps = 11;

struct HeapBlock {
    int32_t type;
    uint32_t address;
    int32_t size;
    HeapBlock *next, *previous;
    const char* name;
    uint32_t magic;
};
struct Heap {
    HeapBlock *free_list, *used_list;
    int32_t free_count, used_count;
    uint8_t pad10[8];
    int32_t free_bytes;
    uint8_t pad1C[8];
    int32_t header_size, max_free;
    uint8_t pad2C[0x1C];
};
struct Chunk {
    Chunk* next;
    uint8_t* base;
};
struct FixedHeap {
    Chunk* chunks;
    void* free_block;
    int32_t count, size;
    uint8_t pad10[0xC];
    int32_t used;
    uint8_t pad20[0x28];
};
static_assert(sizeof(Heap) == 0x48 && sizeof(FixedHeap) == 0x48 && sizeof(HeapBlock) == 0x1C);

struct FreeHooks {
    void *a, *b;
    void (*release)(void*);
};

// --- script ---------------------------------------------------------------------------------------------------
constexpr int kSlots = 22;

struct Script;

// ScriptFunction: um script e o número da função dele. LevelScriptFunction acrescenta o tempo em quadros.
struct ScriptFunction {
    Script* script;  // nulo = o script nulo, D_003FB030
    int32_t function;
    const VtableEntry* base_vtable;
    uint16_t time, pad;
    const VtableEntry* vtable;
};

// LevelScriptThreads, um ThreadSystem<LevelScriptFunction, 22>.
struct Threads {
    int8_t current;
    int32_t wait[kSlots];  // -1 = vaga livre; >= 2 espera; 0 ou 1 roda neste quadro
    ScriptFunction functions[kSlots];
    const VtableEntry* vtable;
};
static_assert(sizeof(ScriptFunction) == 20);
static_assert(offsetof(Threads, functions) == 0x5C && offsetof(Threads, vtable) == 0x214);

// --- objetos --------------------------------------------------------------------------------------------------
constexpr int kGrid = 120, kPlayers = 4;

struct Vec3 {
    float x, y, z;
};
struct Plane {
    float x, y, z, w;
};

struct Object;

// Nó de uma lista de objetos. `previous` aponta para o ponteiro que leva ao nó (a cabeça da lista ou outro nó).
struct ObjectNode {
    ObjectNode* next;
    ObjectNode** previous;
    ObjectNode* sub;
    Object* object;
};

struct Player {
    uint8_t pad0[0xC];
    float health;
    uint8_t pad10[0x5C];
    Object* actor;
    int32_t busy;  // nulo, ou o objeto de quem joga sem controle (hipótese: o parceiro do computador)
    uint8_t pad74[0x44];
};
static_assert(sizeof(Player) == 0xB8 && offsetof(Player, actor) == 0x6C);

struct Shake {
    int32_t camera;
    float seconds, base, delta, strength;
    int32_t frame, attack_end, peak_end;
};

struct Camera {
    uint8_t pad0[0x34];
    int32_t mode;
};

struct DrawEntry {
    uint32_t key;
    Object* object;
    int8_t layer;
};
struct LateEntry {
    Object* object;
    int32_t layer;
};

// --- água -----------------------------------------------------------------------------------------------------
struct WaterGrid {  // a primeira linha das duas é a -1
    int16_t height[kWaterSize + 1][kWaterHeightStride];
    int16_t velocity[kWaterSize + 1][kWaterSize];
};
struct Water;
struct WaterObject {
    int16_t column_neighbour, pad2, row_neighbour, pad6;  // posição na tabela; -1 = nenhum
    Water* water;
    int32_t padC;
    uint16_t mask[2][kWaterSize];
};
struct WaterEntry {
    WaterObject* object;
    uint8_t pad[0x38];
};
struct WaterTable {
    uint8_t pad[0x24];
    WaterEntry* entries;
};
struct Water {
    WaterGrid grid;
    WaterTable* table;
    int32_t time;  // último quadro em que foi usada
    uint8_t pad1298[8];
    WaterObject** object;  // nulo = desligada
    uint8_t pad12A4[0xC];
};
static_assert(offsetof(WaterObject, mask) == 0x10 && sizeof(WaterEntry) == 0x3C);
static_assert(offsetof(Water, table) == 0x1290 && offsetof(Water, object) == 0x12A0 && sizeof(Water) == 0x12B0);

// --- luzes do cenário -----------------------------------------------------------------------------------------
constexpr int kLightCells = 90, kLightSlots = 16, kSparks = 256;

// Uma luz, na lista da célula do mapa em que está. `previous` aponta para o ponteiro que leva a ela.
struct Light {
    Light* next;
    Light** previous;
    int8_t type;
    uint8_t pad9;
    int16_t colour[4], colour2[4];
    uint8_t pad1A[2];
    float radius, inverse_square, radius2, inverse_square2;
    int32_t f2C;
    Vec3 position;
};
// Vaga de luz pulsante: quem a usa (um objeto do mapa) e o vblank em que foi usada.
struct LightSlot {
    int32_t time;
    void* object;
    Light light;
};
static_assert(sizeof(Light) == 0x3C && offsetof(Light, radius) == 0x1C && offsetof(Light, position) == 0x30);
static_assert(sizeof(LightSlot) == 0x44);
// Brilho a desenhar (FUN_0018c218 põe na lista; quem desenha é FUN_0018cfc0).
struct Spark {
    Vec3 position;
    float size, depth;
    uint8_t red, green, blue, alpha;
    int32_t texture;
    int16_t angle, flags;
};
static_assert(sizeof(Spark) == 0x20);

// --- partículas -----------------------------------------------------------------------------------------------
constexpr int kParticleBlocks = 64, kParticleTypes = 32, kTrails = 64;

struct Emitter;
// Aparência das partículas de um emissor: textura, tamanho, cor inicial e variação por passo.
struct EmitterLook {
    uint8_t pad0[0x18];
    Emitter* owner;
    uint8_t pad1C[0x24];
};
struct Emitter {
    int32_t group;  // grupo em que as partículas entram
    int32_t type;   // vaga em D_00656C00, -1 = nenhuma partícula viva
    int32_t count;  // partículas vivas
    int32_t layer, step;
    void (*release)(void*);  // nulo no que foi visto do jogo
    EmitterLook look;
};
static_assert(sizeof(Emitter) == 0x58 && offsetof(Emitter, look) == 0x18 && sizeof(EmitterLook) == 0x40);

struct Particle {
    int16_t x, y, z;
    uint16_t time;
    int16_t vx, vy, vz;
    uint16_t type;
};
struct ParticleBlock {  // o bloco i guarda as partículas D_00616C00[i]
    ParticleBlock* next;
};
struct ParticleGroup {  // da partícula `first` do bloco `head` até `used` do bloco `tail`
    ParticleBlock *head, *tail;
    int32_t first, used;
};
// Grupos que se movem juntos: os do mundo ou os de um objeto, com a matriz dele.
struct ParticleSpace {
    ParticleGroup groups[256];
    float matrix[12];
    int32_t id, age;
};
static_assert(sizeof(ParticleSpace) == 0x1038 && sizeof(Particle) == 16);
struct Trail {
    int16_t points[128][4];
    int16_t id, age;
    uint8_t head, tail, f406, flags;
    int16_t life, pad[3];
};
static_assert(sizeof(Trail) == 0x410);
// Raio: uma linha quebrada ao meio seis vezes, que treme e é desenhada com dois rastros, um por vblank.
struct Bolt {
    struct {
        Vec3 position, velocity;
        int32_t timer;
    } nodes[64];
    Vec3 ends[2];
    float spread, size;
    Trail* trails[2];
    int32_t until;  // o quadro em que ele acaba
    int8_t used, depth, pad72E[2];
    int32_t id;
};
static_assert(sizeof(Bolt) == 0x734 && offsetof(Bolt, trails) == 0x720);
struct ParticleLine {
    Vec3 ends[2];
    uint8_t colours[2][4];
    float depth;
};
static_assert(sizeof(ParticleLine) == 0x24);
constexpr int kBolts = 40, kLines = 512;
// Uma textura achada pelo nome e guardada até que outro pacote seja carregado.
struct CachedTexture {
    int32_t stamp;
    const char *lump, *name;
    void* texture;
};

// --- mapa da fase -----------------------------------------------------------------------------------------------
constexpr int kMapSide = 216, kMapMarks = 12, kSounds = 32;
struct MapMark {
    float x, y;
    void* icon;
    int32_t padC[2];
    const char* condition;  // variável que precisa ser diferente de zero, ou nulo
    int32_t question;       // pergunta ao script da fase, 0 = nenhuma
};
static_assert(sizeof(MapMark) == 0x1C);
// Um som em andamento: a animação dele e de onde sai.
struct PlayingSound {
    int32_t f0;
    int8_t count, max;
    uint16_t flags;
    void *sound, *state;  // `state`: estado das chaves da animação
    uint8_t pad10[0x3C];
    void* owner;
};
static_assert(sizeof(PlayingSound) == 0x50);

// --- sprites do chão --------------------------------------------------------------------------------------------
constexpr int kFloorGrid = 30, kFloorTiles = 64, kFloorWaves = 16;
// Um bloco de 512 x 512 unidades do chão, com até 31 sprites. As tags da VIF no fim dele são da partida.
struct alignas(16) FloorTile {
    int16_t quads[31][4][4];
    uint8_t vif[0x14];
    int16_t low, high;  // alturas
    int32_t count, fading;
};
static_assert(sizeof(FloorTile) == 0x400 && offsetof(FloorTile, low) == 0x3F4);
// Um sprite que cresce, girado, até um tamanho.
struct FloorWave {
    int8_t type;
    int16_t* out;
    int16_t angle, pad;
    float size, end;
};
static_assert(sizeof(FloorWave) == 0x14);

// --- modelos do cenário e animação ------------------------------------------------------------------------------
constexpr int kAnimationPools = 64, kLumps = 64;

// Buffer em que fica a pose calculada de uma animação, numa fila de reuso.
struct PoseBuffer {
    uint8_t pad0[8];
    int16_t count;  // ossos
    uint8_t padA[0x606];
    void* owner;
    PoseBuffer *previous, *next;
    int32_t stamp;  // vblank em que foi usado
};
static_assert(sizeof(PoseBuffer) == 0x620 && offsetof(PoseBuffer, owner) == 0x610);
struct AnimationSlot {
    void *animation, *keys;
    float weight, weight_step, weight2, weight2_step, time;
    int16_t flags, key;
};
// Uma animação em andamento, dividida pelos objetos do cenário que usam a mesma.
struct AnimationPool {
    PoseBuffer* pose;
    int8_t count, limit;
    uint16_t flags;
    AnimationSlot slot;
    uint8_t pad28[8];
};
static_assert(sizeof(AnimationPool) == 0x30);
// Um pacote (.lmp) carregado: a tabela dos arquivos dele ou, com a flag 1, um arquivo só.
struct LoadedLump {
    char name[16];
    void* content;
    int32_t flags;
    uint8_t pad18[0x10];
};
static_assert(sizeof(LoadedLump) == 0x28);
// Luz da fase: direções no mundo e na câmera, e as cores.
struct SceneLight {
    Vec3 direction, view, half;
    uint8_t colours[16];
};
static_assert(sizeof(SceneLight) == 0x34);

// --- HUD ------------------------------------------------------------------------------------------------------
struct Window;
struct WindowNode {
    int32_t key;
    Window* window;
    int32_t dirty;  // o foco mudou e a janela ainda não foi avisada
};
struct WindowList {
    WindowNode* nodes;
    uint32_t count;
    uint8_t pad8[0x18];
    Window* current;  // a que tem o foco: só ela é atualizada
};
static_assert(offsetof(WindowList, current) == 0x20 && sizeof(WindowNode) == 12);
// Referência a um ator que pode sumir: o nó de quem a tem e o da lista de referências do ator se apontam.
struct ActorLink {
    ActorLink* next;
    ActorLink** previous;
    ActorLink* other;
    void* actor;  // nulo no nó da lista do ator
};
struct BossLink {  // a referência ao chefe da fase; só o ator interessa
    uint8_t pad0[12];
    void* actor;
};
constexpr int kHeroes = 15, kPowers = 75;
struct PowerIcon {  // um poder do herói: os ícones de quando pode e de quando não pode ser usado
    void *ready, *blocked;
    char name[16];
};
static_assert(sizeof(PowerIcon) == 0x18);

extern "C" {

// Laço
extern int32_t D_003F7338;          // quantidade de tarefas por quadro
extern int32_t D_003F733C;          // posição do laço de tarefas
extern Task D_00561580[kMaxTasks];  // tarefas por quadro, em ordem de prioridade
extern int32_t D_003F736C;          // contador de quadros, um por passo de lógica sem pausa
extern int32_t D_003F7370;          // contador de vblanks
extern int32_t D_003F7288;          // hipótese: 0 = passos de lógica conforme o tempo do quadro anterior
extern int8_t D_003F729C;           // passos de lógica por quadro, menos 1, quando D_003F7288 não é 0
extern int32_t D_003FAA88;          // vblanks do quadro anterior (hipótese)
extern int32_t D_003F7294;          // passo de lógica atual dentro do quadro
extern uint32_t D_003F7278;         // semente do gerador aleatório, comum a todo o jogo

// Pausa (FUN_00162de0)
extern int32_t D_003F786C;              // jogo pausado
extern int32_t D_003F6ECC;              // outras duas formas de pausa
extern int8_t D_003F798C;
extern int8_t D_003F7D52;               // hipótese: cena controlada pelo jogo
extern int32_t D_003F7874, D_003F7878;  // passos em que os botões ficam ignorados (hipótese)

// Controles
extern Pad D_005ECA50[kPads], D_005CE798[kPads];  // filtrado e bruto
extern int32_t D_003FABF4;                        // jogadores com controle
extern int32_t D_003FABE8[2];
extern int8_t D_003FB1C8[kPads];                  // controle de cada jogador
extern int32_t D_003F7DF8;                        // vibração ligada

// Fim de cada passo: listas de jogadores (FUN_00162668)
extern int32_t D_003FABC8;                  // primeiro jogador com controle, -1 = nenhum
extern int32_t D_003FABCC;                  // jogadores ativos
extern int32_t D_003FABD0, D_003FABD4;      // jogadores da FUN_00181650, agora e no passo anterior
extern int32_t D_003FABD8[2], D_003FABE0[2];

// Morte de todos e troca de herói caído (FUN_001627b0, FUN_001628f8, FUN_00162950)
extern int32_t D_003FAC34;          // hipótese: fim de jogo permitido
extern int32_t D_003F75AC, D_003FAACC;
extern int16_t D_003F75F4;          // passos até o fim de jogo, -1 = sem contagem
extern int16_t D_003FAC30[2];       // passos até poder trocar o herói caído
extern char D_003FAC68, D_003FAC69; // etapa e argumento da tarefa "deathTask"
extern int32_t D_003F78C0;          // opacidade do escurecimento, 0 a 0x80
extern int8_t D_003F78BF;
extern int32_t D_003F72B4;
extern LevelRequest D_00575A18;
extern int32_t D_003FAD64;
extern char D_003FAE2D;             // memory card: pedido em andamento
extern int32_t D_003FAE40, D_003FAE44, D_003FAE48, D_003FAE60, D_003FAE64, D_003FAE68, D_003FAE6C;

// Vibração (FUN_0018a308, FUN_0031cc08)
extern int32_t D_003FAF8C;
extern int8_t D_003F9EB0[2];        // controles em cada porta
extern uint8_t D_003FBF60[6];       // bytes mandados aos motores
extern Rumble D_006D1140[2];

// Leitura dos controles (FUN_0018a390)
extern uint8_t D_003F7E10;                  // passos lidos, para refazer os nomes a cada 60
extern void (*D_003F7E08)(int32_t, Pad*);   // chamada depois da leitura, nula no jogo parado
extern int8_t D_003FAF90[2];                // controle lógico de cada porta
extern PadSummary D_005ECA28[2];
extern PadRepeat D_005ECAC0[2];
extern int32_t D_003F7E00, D_003F7E04;      // botões que continuam valendo com a vibração ligada
extern int32_t D_003F7E0C;                  // passos ignorando um botão

// Heaps
extern int32_t D_003F7CB0;      // quantidade de heaps de bloco fixo
extern FixedHeap D_005CE3C0[kFixedHeaps];
extern Heap D_005CE6D8;         // heap geral
extern FreeHooks* D_003FAEEC;   // free externo
extern int32_t D_003F7C90;      // blocos usados do heap geral

// Script
extern Threads D_00575E50;  // o agendador
extern int32_t D_003FADA0;  // agendador construído
extern int32_t D_003F7AE8;  // tarefa "Script" registrada

// Objetos
extern int32_t D_003F7D9C;   // blocos livres, medidos a cada 64 quadros
extern uint64_t D_003F7D88;  // objetos com uma destas flags ficam fora das listas
extern Vec3 D_006BC900;      // ponto de referência das distâncias
extern float D_006BC8F8[2];  // altura do centro do volume de desenho
extern int8_t D_003F7D90;    // desenho de objetos ligado
extern int8_t D_003F7D24;    // camada do objeto que está sendo desenhado
extern uint8_t D_003F7D91;   // resultado do modo de câmera
extern int32_t D_003F7318;   // capacidade do buffer de desenho
extern char *D_003FAA64, *D_003FAA68;  // começo e posição atual do buffer de desenho
extern Camera* D_003FABF8;
extern int32_t D_003F85F8;   // quantidade de jogadores
extern Player D_006C2D60[kPlayers];
extern int8_t D_003FAF64;    // quantidade de posições em D_005CE810
extern Vec3 D_005CE810[kPlayers];
extern ObjectNode* D_003FAF40;                // atualizados em todo quadro
extern ObjectNode* D_005CE840[15];            // um grupo por quadro
extern ObjectNode* D_005CE880[60];
extern ObjectNode* D_003FAF50;                // a destruir
extern ObjectNode* D_003FAF58;                // desenhados sempre, por último
extern ObjectNode* D_005CE970[kGrid][kGrid];  // por célula do mapa
extern ObjectNode* D_005DCA70[kGrid][kGrid];  // por célula, os que podem ser descartados
extern Plane D_006BEF60[6], D_006BF008[6];    // volume de desenho e volume sem recorte
extern int8_t D_006C1DC8[6][3], D_006C1DE0[6][3];  // canto mais distante em cada plano
extern uint8_t D_003FAF70;         // fila de desenho: quantidade, ordem e itens
extern uint8_t D_005EAD70[256];
extern DrawEntry D_005EAE70[256];
extern int32_t D_003F7DA0;         // desenhados depois da fila (transparentes)
extern LateEntry D_005EAB70[64];
extern Shake* D_003F7EE0;          // tremor de câmera em andamento
extern float D_003FAC08;

// Água
extern int32_t D_003F7368;  // gerente de que a tarefa "runwater" depende
extern int32_t D_003F853C;  // quantidade de superfícies
extern Water* D_003F8544;   // superfícies
extern float D_003F8548;    // força da gota
extern float D_003F854C;    // raio da gota
extern int32_t D_003F8550;  // intervalo máximo entre gotas
extern int32_t D_003FB178;  // passos até a próxima gota

// Câmera. Onde o papel não está claro, o nome é só o endereço: ele aparece no C que usa a global.
extern int32_t D_003F6DF8, D_003F6DFC, D_003F6ED0, D_003F6ED8, D_003F6F04, D_003F72D0;
extern int32_t D_003F7850, D_003F7870, D_003F7F30, D_003FA97C, D_003FAA60, D_003FAB24;
extern int32_t D_003FABF0, D_003FAC00, D_003FAC04, D_003FAC48, D_003FAC4C;
extern int8_t D_003F78C8, D_003F78C9, D_003F7E90, D_003F8540, D_003FAE29;
extern float D_003F8594, D_003FABAC, D_003FB194;  // lente, escala do giro e folga de um plano (hipóteses)
extern uint32_t D_003FAD08[2];                     // botões que impedem a troca de distância
extern char D_003F6E00[8];                         // nome dos caminhos que limitam a câmera
extern char D_003C99B8[], D_003C99D8[], D_003C9A08[], D_003C9A60[];  // textos de depuração
extern int32_t D_00575A38[2][8], D_00575A78[2][8];
extern void* D_00575530[64];                       // caminhos da fase
extern float D_006BC800[12];                       // base e posição da câmera, 3 x 4
extern float D_006BC830[16], D_006BC870[16], D_006BC8B0[16];  // as três projeções
extern float D_006BC8F0[4];                        // ponto da câmera (x, y, z); D_006BC8F8 começa no z
extern Vec3 D_006BEFC0[6], D_006BF068[6];          // normais dos dois volumes de desenho

// Desenho do cenário (FUN_00160430)
extern char D_003F6F38;                        // sem céu
extern int8_t D_003F8534;                      // 0 = só pede as texturas, sem desenhar
extern int8_t D_003F8535;                      // todas as texturas do quadro estão carregadas
extern int8_t D_003F845C;
extern int8_t D_006A6800[0x9C40];              // id de textura -> grupo, -1 = não carregada
extern char* D_006B0440[64];                   // começo de cada grupo
extern AnimationPool D_006BF160[kAnimationPools];  // animações dos modelos do cenário
extern void* D_003FAC74;                       // modelos do céu
extern int32_t D_003FAC64;                     // o céu gira
extern uint16_t D_003F7758[4];
extern char D_003F7760[8], D_003F76B0[8];      // extensões procuradas no céu

// Superfícies de água do cenário (FUN_001b9260)
extern int32_t D_003F8558, D_003F855C;   // opacidade das duas variantes
extern float D_003F8560, D_003F8564;     // escala da altura das duas variantes
extern int32_t D_003FB154, D_003FB158;   // registrador TEX0 das duas variantes (hipótese)
extern void* D_003F8598;                 // textura
extern Water *D_003FB16C, *D_003FB170;   // fila de reuso: usada por último e há mais tempo
extern char D_006BF108[0x58], D_006BF0B0[0x58];  // emissores do respingo

// Luzes pulsantes do cenário (FUN_001bdac8)
extern Light* D_005760F8[kLightCells][kLightCells];  // luzes por célula do mapa
extern Light* D_003FADB4;                            // as que estão fora dele
extern LightSlot D_006BD310[kLightSlots];            // D_006BD318 é a mesma tabela, a partir da luz
extern int16_t D_004D5848[256];                      // ruído suave que FUN_00143ee0 gera na partida
extern int32_t D_003FB198;                           // textura do brilho, 0 = sem brilho
extern uint32_t D_003F7E94;                          // brilhos na lista
extern Spark D_005EDD00[kSparks];

// Modelos do cenário (FUN_001b9ac8)
extern int32_t D_003F7B28;                           // pacotes carregados
extern LoadedLump D_005ADA50[kLumps];
// Avanço da animação e os sons dela (FUN_001072f8, FUN_00106398, FUN_00106fe8)
extern uint8_t D_004BF920[300][2];                   // por grupo: o vblank (8 bits) e quantas soaram nele
extern int8_t D_006978A0[0x68];                      // quantas podem soar por vblank, mais 1 (hipótese)
extern int16_t D_00697908[128];                      // ajuste da nota por variante
extern float D_004BFB78[130];                        // nota -> frequência ou volume
extern void (*D_003FA914)(int32_t, Vec3*);           // chamada nos eventos sem som, nula em todos os savestates
extern int32_t D_003F8578;                           // número da busca na grade de colisão
extern PoseBuffer *D_003FA910, *D_003FA90C;          // fila de reuso: o usado há mais tempo e o último
extern PoseBuffer D_004BF300, D_004BECC0;            // o temporário e o vazio
extern float D_003F8530;                             // escala da luz ambiente do modelo sem flags
extern uint16_t D_003F85B0[4];                       // ambiente do modelo com a flag 8

// Luz corrente (FUN_00172898 a refaz a partir da luz da fase)
extern SceneLight D_00576068;
extern Vec3 D_005760D8, D_005760E8;                  // direções na câmera
extern int32_t D_003F7AF8;                           // sombra do chão ligada
extern int32_t D_003F7AFC;                           // a sombra é a de D_003F7B00, e não a do chão
extern float D_003F7B00;
extern int32_t D_003F7B04;                           // tipo de luz que vale; 10 a mais enquanto o céu é desenhado
extern int32_t D_003F7B08, D_003F7B0C;               // só ambiente; sem luzes próximas
extern int32_t D_003F7B14;                           // usa as duas luzes de D_0057DF88 uma vez
extern Light* D_0057DF88[2];
extern uint8_t D_003FADB8[0x24];                     // três cores de 4 x 16 bits e três escalas

// Partículas (FUN_001916d0, FUN_0018b7e0, FUN_0018bf70)
extern uint8_t D_006BC958[16][0xA0];                       // emissores da fase, um Emitter em cada
extern int32_t D_00656C00[kParticleTypes];                 // vagas de tipo, -1 = livre
extern EmitterLook D_00656C80[kParticleTypes];
extern ParticleBlock D_00616AF8[kParticleBlocks];
extern Particle D_00616C00[kParticleBlocks][256];
extern ParticleBlock* D_003FAFA4;                          // blocos livres
extern uint16_t D_003FAFA8;                                // relógio das partículas
extern ParticleSpace D_005ECC60, D_005F4558[16];           // o do mundo e os de objetos
extern ParticleGroup* D_003F7E9C;                          // onde se emite
extern ParticleSpace* D_003F7EA0;                          // nulo = no mundo
extern int32_t D_003F7EA4;                                 // emitidas no passo; quanto mais, menos entram
extern int32_t D_003F7EA8;                                 // não emite fora da vista
extern int32_t D_003A59E0[4];                              // duração de cada classe, em passos
extern Trail D_00657480[kTrails];
// O desenho delas (FUN_0018a9f8)
extern int32_t D_003FAA6C;                                 // imagem que as distorções copiam
extern int32_t D_003F7B20;                                 // muda quando um pacote é carregado ou solto
extern CachedTexture D_005EDC60, D_005EDC70, D_005EDC80;   // partículas, distorções e rastros
extern char D_003F7EB0[], D_003D1F20[], D_003D1F30[], D_003D1F40[], D_003D1F50[], D_003D1F60[];
extern const float D_003A59F0[10];                         // onde cada imagem começa na textura dos rastros
extern int32_t D_006168F8[64][2];                          // deslocamento das distorções
extern int32_t D_003FAFAC;                                 // linhas na lista
extern ParticleLine D_005EFD00[kLines];
extern int32_t D_003FAFB0;                                 // ponto do raio em curso
extern Bolt D_006048D8[kBolts];
extern Vec3 D_00575180[4], D_005751B0[4];                  // lados da vista: direção e ponto (FUN_001623d8)

// Mapa da fase (FUN_00160408)
extern float D_003F7608;                                   // ampliação escolhida
extern int32_t D_003F7610[2];                              // o botão foi apertado, por controle
extern int32_t D_003FABA8;                                 // tamanho: tela inteira, canto ou nenhum
extern float D_003FAC78, D_003FAC7C, D_003FAC80, D_003FAC84, D_003FAC88;  // escala, centro e tamanho, a caminho do escolhido
extern const float D_003CE7E8[3][2], D_003CE800[3], D_003CE810[3], D_003CE820[3], D_003CE830[3][2];  // os de cada tamanho
extern const float D_003A5750[3][2];                       // a seta
extern float D_003FAE08, D_003FAE0C;                       // célula da origem do mundo
extern int32_t D_003FAE10, D_003FAE14;                     // células
extern int32_t D_003FAE1C;                                 // procura inimigos de mais longe
extern uint8_t D_005B6BD0[kMapSide][kMapSide][2];          // o segundo byte leva quanto a célula foi revelada
extern int32_t D_003FAE18;
extern MapMark D_005B6A80[kMapMarks];
extern int32_t D_003F7C40, D_003F7C44;                     // tempo gasto e vezes que foi desenhado
extern void* D_003FAC8C;                                   // lista de atores do quadro
extern char D_00682340[0x10C8];                            // variáveis de texto: nome, 0 e valor
extern uint16_t D_003F7F78;
extern PlayingSound D_00696A10[kSounds];
extern char D_003CDC78[], D_003F7618[], D_003CDD00[], D_003CDD18[], D_003CDD30[], D_003F7C48[], D_003D0800[];

// Sprites do chão (FUN_0014be00)
extern int8_t D_003F73E0;                                  // desenho ligado
extern int32_t D_003F73D8;                                 // sprites criados
extern FloorTile D_00561A50[kFloorTiles];
extern FloorTile* D_00571A50[kFloorGrid][kFloorGrid];      // linha y, coluna x
extern FloorTile* D_003F73DC;                              // o que está perdendo um sprite
extern FloorWave D_00561910[kFloorWaves];
extern int32_t D_003F73F0;                                 // vezes que foi desenhado
extern int32_t D_003F7360;                                 // diferente de 0: nada some
extern int32_t D_003FAAE0;                                 // D_00561900 já montada
extern CachedTexture D_00561900;
extern int64_t D_003F72A0, D_003F72A8;                     // ZBUF: com e sem gravar a profundidade
extern char D_003F73E8[], D_003CBBE8[], D_003CBC28[], D_003CBC38[];

// HUD
extern WindowList* D_003F7AE0;
extern char D_003F7980;                       // contagens de quadros, uma por tarefa e outra só sem pausa
extern int16_t D_003F7982;
extern int32_t D_003FAFE4;
extern void* D_003F79B0;                      // as barras do chefe e dos inimigos, criadas no primeiro uso (hipótese)
extern ActorLink *D_003FAD40, *D_003FAD48;    // o inimigo de cada jogador, com a vida na tela
extern ActorLink* D_003FADE4;                 // nós livres
extern BossLink* D_003FBB98;                  // nulo = sem chefe

// Desenho da HUD (FUN_001694f0). Tamanhos de tabela e papéis são hipóteses tiradas do uso.
extern int32_t D_003F7884;                    // esconde os painéis
extern int32_t D_003FAD60;                    // falta desenhar o ícone do parceiro
extern int16_t D_003F7930[2], D_003F7938[2];  // pisca com pouca vida: tom e passo
extern int32_t D_003FACB8[2];
extern uint8_t D_003F7968[8], D_003F7970[8];  // menu de poderes: opacidade; 1 = abrindo, 2 = fechando
extern int32_t D_003F7978[2];                 // o botão dele está segurado
extern int8_t D_003F7984;
extern int32_t D_003F7988, D_003F7960, D_003F7964;
extern float D_003F7928;                      // giro do ícone de gravação
extern int8_t D_003FAD4C;
extern int16_t D_003FAD52;
extern int32_t D_003FAD58;
extern char D_00575C08[0xC8], D_00575CD0[0x80], D_00575D50[0x80], D_006CB7D0[0x80];
extern int32_t D_003F7380;                    // idioma; 0x11 quebra linha em qualquer letra
extern int8_t D_003F7374;                     // imagem entrelaçada, com o dobro da largura
extern int32_t D_003F7334, D_003F72BC, D_003F72C0;
extern int32_t D_004D5B78[3];                 // o terceiro diz qual campo da imagem está na tela
extern int32_t D_003FAAF8, D_003FAB08, D_003FAB0C, D_003FAB10, D_003FAB14, D_003FAB18, D_003FAB1C, D_003F73F8, D_003F73FC;
extern uint8_t D_003A5CE0[kHeroes * 0x78];    // ficha de cada herói
extern uint8_t D_004C0120[0x24];  // códigos secretos: o que está ligado e a sequência já apertada
extern int32_t D_003F6E40, D_003FA174, D_003FA230, D_003F75B8, D_003F7990, D_003FAB40, D_003F6E08, D_003FB010;
extern int8_t D_003F7EC8;
extern uint8_t D_003FAC53, D_003F7890;
extern char D_003A6608[0x24];                 // o texto que aparece no lugar de um que não existe
extern void *D_003F7378, *D_003F7580, *D_003F7584, *D_003F7588, *D_003FAAFC;  // fontes, e a que está em uso
extern void *D_003F7900, *D_003F7904, *D_003F7908, *D_003F790C, *D_003F7910, *D_003F7914, *D_003F7918;
extern void *D_003F7920[2], *D_003F78EC, *D_003F78D8, *D_003F78DC, *D_003F78E0, *D_003F78E4, *D_003F78E8, *D_003F78F0[2];
extern void *D_003F78F8, *D_003F78FC, *D_003F7958[2], *D_003F793C, *D_003F7940, *D_003A5598[4];
extern void* D_003D51A8[kHeroes][10];         // nome dos poderes de cada herói
extern PowerIcon D_00575AD8[2][5];
extern void* D_003A5B20[kPowers];
extern void* D_003F81D0;                      // tabela de textos do jogo
extern char D_003D5668[];                     // pacote das molduras
extern uint8_t D_006B78F0[];                  // lista de DMA com o estado do GS comum aos sprites

// Código de decomp/src.
void task_add(void (*function)(), int32_t priority, const char* name, int32_t flags);  // registra uma tarefa
void task_remove(void (*function)());                                                     // tira uma tarefa
void task_run_all(int32_t skip, int32_t need);                                             // roda a lista
int32_t frame_steps_due();                                                                    // passos de lógica
void core_run_steps(int32_t steps);                                                          // os passos
void task_runwater();   // tarefa "runwater"
void task_gameSetObjectVis();   // tarefa "gameSetObjectVis"
void task_runObjects();   // tarefa "runObjects"
void task_drawObjects();  // tarefa "drawObjects"
Threads* level_script_threads_get();  // monta o agendador e registra a tarefa "Script"
void task_Script();      // tarefa "Script"
void task_camera();      // tarefa "camera"
void task_gameDrawWorld();      // tarefa de desenho do cenário
void task_updateParticles();      // tarefa "updateParticles"
void task_drawParticles();      // tarefa "drawParticles"
void task_drawFloorSprites();      // tarefa "drawFloorSprites"
void task_gameDrawAutoMap();      // tarefa "gameDrawAutoMap"
void task_transformSceneLight();      // tarefa "transformSceneLight"
void task_HUD_Run();     // tarefa "HUD Run"
void task_HUD_Draw();      // tarefa "HUD Draw"
int32_t FUN_00169160(void* window);  // o botão da janela "controle desligado"
float world_ground_height(void* map, const Vec3* at, float radius);  // altura do terreno
void heap_release(void* memory);  // free
void task_deathTask();              // tarefa "deathTask"
void pad_read_all();              // lê os controles
}

}  // namespace jlh::game
