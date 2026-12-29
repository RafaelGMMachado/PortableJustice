// Abrir um filme Flash (FUN_0032eee0) e soltar um inteiro (FUN_0032a900): o leitor do arquivo, os objetos que ele cria e a
// memória deles são o C de decomp/src. A triangulação das formas é triangulate.cpp.
//
// Provisório:
// - as texturas de um filme são só copiadas: prepará-las (FUN_001aed90) e tirá-las da memória de vídeo (FUN_001b3560) é do
//   renderizador, e aqui só registra a chamada;
// - juntar a memória livre (FUN_0017c618, em misc_sync.cpp) só registra a chamada, e a memória livre das mensagens é zero.
#include "../../decomp/include/function_names.h"
#include "flash_load.hpp"

#include <xmmintrin.h>

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

#include "case_io.hpp"
#include "console_memory.hpp"
#include "cxx_runtime.hpp"
#include "flash_draw.hpp"
#include "flash_frame.hpp"
#include "misc_sync.hpp"
#include "triangulate.hpp"

using namespace jlh::game;

namespace {
// As contas em double do console são por software e arredondam para o mais próximo; o port corta.
struct Nearest {
    const unsigned mode = _MM_GET_ROUNDING_MODE();
    Nearest() { _MM_SET_ROUNDING_MODE(_MM_ROUND_NEAREST); }
    ~Nearest() { _MM_SET_ROUNDING_MODE(mode); }
};
template <typename Run>
double nearest(double a, double b, Run run) {
    const Nearest mode;
    const volatile double x = a, y = b;
    const volatile double result = run(x, y);
    return result;
}
}  // namespace

extern "C" {

// O leitor: se a forma é uma transição (a inicial e a final), se está dentro de um sprite, se o preenchimento é um bitmap,
// se o traço ainda não saiu do lugar, e os quadros lidos fora e dentro de um sprite.
int32_t D_003FA118, D_003FA11C, D_003FA120, D_003FA124, D_003FA128;
int64_t D_003FA130, D_003FA138;
extern int32_t D_003FA1A4;  // um filme acaba de abrir
int32_t D_003FA21C;         // quantos sprites foram criados pelos quadros
extern const int32_t D_003FA208 = 15;   // passos de cada trecho de uma transição
// Os contornos que estão sendo triangulados: o de fora, todos os cantos (a partir do 1), os triângulos e as cores.
double D_006D3AD0[128][2], D_006D42D0[128][2];
int32_t D_006D4AD0[128][3];
uint64_t D_006D50D0[128];

#define TEXT(name, text) extern const char name[]; alignas(8) const char name[] = text;
#define SILENT(name) TEXT(name, "")
// Mensagens de depuração: o FUN_00380ec0 não faz nada com elas.
SILENT(D_003ECE90) SILENT(D_003ECEC0) SILENT(D_003ECF00) SILENT(D_003ECFF8) SILENT(D_003ED0E8) SILENT(D_003ED110)
SILENT(D_003ED128) SILENT(D_003ED140) SILENT(D_003ED160) SILENT(D_003ED178) SILENT(D_003ED190) SILENT(D_003ED1A8)
SILENT(D_003ED448) SILENT(D_003ED460) SILENT(D_003ED480) SILENT(D_003ED4B0) SILENT(D_003ED4D0) SILENT(D_003ED510)
SILENT(D_003EF120) SILENT(D_003EF150) SILENT(D_003EF180)
TEXT(D_003FA140, "%f") TEXT(D_003FA148, "") TEXT(D_003FA7F0, "cr") TEXT(D_003EF268, "~~U:creditStrings") TEXT(D_003F7CE0, "%s_%p")
TEXT(D_003ED880, "Flash Display List") TEXT(D_003ECFB0, "   uncompressed samples\n") TEXT(D_003ECFD0, "   MP3: SamplesPerFrame:%d Delay:%d\n")
#undef SILENT
#undef TEXT

// O som: versão, frequência e taxa de bits do MP3; por quantos bits, quanto o índice do ADPCM anda; e os passos dele.
extern const int32_t D_003AA4D0[4] = {2, 3, 1, 0}, D_003AA4E0[4] = {44100, 48000, 32000, 0};
extern const int32_t D_003AA4F0[96] = {
    0, 32, 64, 96, 128, 160, 192, 224, 256, 288, 320, 352, 384, 416, 448, 0, 0, 32, 48, 56, 64, 80, 96, 112, 128, 160, 192,
    224, 256, 320, 384, 0, 0, 32, 40, 48, 56, 64, 80, 96, 112, 128, 160, 192, 224, 256, 320, 0, 0, 32, 48, 56, 64, 80, 96, 112,
    128, 144, 160, 176, 192, 224, 256, 0, 0, 8, 16, 24, 32, 40, 48, 56, 64, 80, 96, 112, 128, 144, 160, 0, 0, 8, 16, 24, 32,
    40, 48, 56, 64, 80, 96, 112, 128, 144, 160, 0,
};
extern const int32_t D_003ED268[89] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130,
    143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282,
    1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630,
    9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767,
};
static const int32_t kIndex2[2] = {-1, 2}, kIndex3[4] = {-1, -1, 2, 4},
                     kIndex4[8] = {-1, -1, -1, -1, 2, 4, 6, 8},
                     kIndex5[16] = {-1, -1, -1, -1, -1, -1, -1, -1, 1, 2, 4, 6, 8, 10, 13, 16};
extern const int32_t* const D_003AA670[4] = {kIndex2, kIndex3, kIndex4, kIndex5};

uint64_t FUN_003448b8(float value) { return value < 0 ? 0 : static_cast<uint64_t>(value); }
double lib_dpsub(double a, double b) { return nearest(a, b, [](double x, double y) { return x - y; }); }
double lib_dpmul(double a, double b) { return nearest(a, b, [](double x, double y) { return x * y; }); }
double lib_dpdiv(double a, double b) { return nearest(a, b, [](double x, double y) { return x / y; }); }

// snprintf: só o alocador de nós de um sprite o usa, para guardar o nome com o próprio endereço no fim.
int32_t lib_snprintf(char* to, uint32_t size, const char* form, const char* name, const void* self) {
    const uint32_t address = has_console_memory() ? console_value(self) : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    if (std::strcmp(form, D_003F7CE0)) std::abort();
    return std::snprintf(to, size, "%s_0x%x", name, static_cast<unsigned>(address));
}

int32_t FUN_0017b418() { return 0; }
void sprite_relocate_block(void* texture) { g_log += " prepara-textura" + std::to_string(console_value(texture)); }
void FUN_001b3560(void* texture) { g_log += " solta-textura" + std::to_string(console_value(texture)); }

// O alocador dos nós de um sprite: pega e devolve blocos de memória como os outros pedidos do player.
void MemPool_destroy(void* pool, int32_t flags);
VtableEntry D_003B6728[4] = {{}, {0, 0, reinterpret_cast<void*>(MemPool_destroy)}, {0, 0, reinterpret_cast<void*>(grow_movie_pool)},
                             {0, 0, reinterpret_cast<void*>(release_movie_slab)}};

}

namespace jlh::game {

namespace {

void* block(int32_t size, std::vector<int32_t> pointers) {
    return has_console_memory() ? new_console_block(size, std::move(pointers)) : std::calloc(1, size);
}

}  // namespace

// Os tamanhos que servem a mais de um tipo de objeto. As outras formas de pedir memória estão em flash_frame.cpp.
extern "C" {
void* movie_new_opened(int32_t size) {  // o filme aberto e o nó dele na lista
    return size == 0x50 ? block(size, {0, 0x48, 0x4C}) : block(size, {0, 4, 8, 0xC, 0x10, 0x2C, 0x490, 0x4C4});
}
void* movie_new_button(int32_t size) { return block(size, {0x28, 0x2C, 0x38, 0x3C, 0x40}); }
void* movie_new_record(int32_t size) {  // o que um botão mostra em cada estado, e a cor
    return size == 0x30 ? block(size, {4, 0x28, 0x2C}) : block(size, {});
}
void* movie_new_mesh(int32_t size) { return block(size, {4, 8}); }  // os triângulos de um contorno, ou uma ação de botão
void* movie_new_line(int32_t size) { return block(size, {0, 0x28}); }  // um trecho de um texto fixo
void* movie_new_frames(int32_t size) {  // o rótulo e os comandos de cada quadro
    std::vector<int32_t> pointers;
    for (int32_t at = 0; at < size; at += 4) pointers.push_back(at);
    return block(size, std::move(pointers));
}
}

void add_movie_loader() {
    add_console_region(0x003B6728, D_003B6728, sizeof D_003B6728);
    add_console_global(0x003FA118, &D_003FA118, 4), add_console_global(0x003FA11C, &D_003FA11C, 4);
    add_console_global(0x003FA120, &D_003FA120, 4), add_console_global(0x003FA124, &D_003FA124, 4);
    add_console_global(0x003FA128, &D_003FA128, 4), add_console_global(0x003FA130, &D_003FA130, 8);
    add_console_global(0x003FA138, &D_003FA138, 8), add_console_global(0x003FA1A4, &D_003FA1A4, 4);
    add_console_global(0x003FA21C, &D_003FA21C, 4), add_console_global(0x003B04A8, &g_random, 4);
    add_console_global(0x006D3AD0, D_006D3AD0, sizeof D_006D3AD0), add_console_global(0x006D42D0, D_006D42D0, sizeof D_006D42D0);
    add_console_global(0x006D4AD0, D_006D4AD0, sizeof D_006D4AD0), add_console_global(0x006D50D0, D_006D50D0, sizeof D_006D50D0);
}

}  // namespace jlh::game
