// A tarefa "gameMiscSync" (FUN_0015ec98) é o C de decomp/src: abre e fecha a pausa, chama a segunda tela, lê os códigos
// secretos, põe o segundo jogador no lugar do parceiro, dispara o vídeo pedido e conta até salvar o ponto de controle.
//
// Provisório, cada um só registra a chamada:
// - a segunda tela (FUN_001a6068), com a resposta do caso. No teste do quadro inteiro, também iniciar, parar e fechar o filme da
//   pausa (FUN_0032f710, FUN_0032f6c0, FUN_0032fb00); fora dele, os três são de verdade (flash_run.hpp);
// - salvar e recarregar o ponto de controle (FUN_0019a260, FUN_0019ba58) e a volta ao menu (FUN_00165d68);
// - a troca de herói (FUN_00149230), que carrega pacotes e cria o personagem;
// - calar todos os sons (FUN_001a5210) e juntar a memória livre (FUN_0017c618);
// - a memória do console na tela de depuração: os números vêm do caso, porque no PC não há o que medir.
#include "../../decomp/include/function_names.h"
#include "misc_sync.hpp"

#include <cstdio>

#include "automap.hpp"
#include "case_io.hpp"
#include "character_select.hpp"
#include "fake_objects.hpp"
#include "flash_run.hpp"
#include "globals.hpp"

extern "C" {
extern int32_t D_003FAD8C;
extern uint16_t D_00575DD0[32][2];
}

namespace jlh::game {
namespace {

struct Block {
    void* data;
    size_t size;
};
#define BLOCK(name) {&name, sizeof name}
// Na ordem de BLOCKS, em tests/port_misc_sync.py.
const Block g_blocks[] = {
    BLOCK(D_003FAC6A), BLOCK(D_003FAC6B), BLOCK(D_003FA1A0), BLOCK(D_003FA818), BLOCK(D_003F8054), BLOCK(D_003F8055),
    BLOCK(D_003A63E8), BLOCK(D_003F85F4), BLOCK(D_003FA198), BLOCK(D_003FA20C), BLOCK(D_003FA224), BLOCK(D_003FA210),
    BLOCK(D_003FA158), BLOCK(D_003FA1AC), BLOCK(D_003FA164), BLOCK(D_003FA1A8), BLOCK(D_003FA1B0), BLOCK(D_003FA1A4),
    BLOCK(D_003FA1B8), BLOCK(D_003FA0FC), BLOCK(D_003FA1BC), BLOCK(D_003FA1C0), BLOCK(D_003F8050), BLOCK(D_003FB000),
    BLOCK(D_003F7178), BLOCK(D_003F717C), BLOCK(D_003F7180), BLOCK(D_003F7184), BLOCK(D_003F7188), BLOCK(D_003FA9AC),
    BLOCK(D_003FA9B0), BLOCK(D_00575258), BLOCK(D_00575268), BLOCK(D_003FA9B8), BLOCK(D_003A5460), BLOCK(D_003A5470),
    BLOCK(D_003A5450), BLOCK(D_006D05A0), BLOCK(D_003FAF90),
    BLOCK(D_003FAD8C), BLOCK(D_00575DD0), BLOCK(D_003A5CE0),  // o que os códigos dão: itens e níveis
};
#undef BLOCK

struct {
    uint16_t count, pad;
    struct {
        const char* name;
        void* data;
        int32_t size;
    } entries[2];
} g_menu;
bool g_fake_movies;  // os casos do quadro inteiro, com filmes montados à mão: iniciar, parar e fechar só registram a chamada
int32_t g_screen_answer;  // o que a segunda tela responde: 0 = terminou
int32_t g_program_end, g_free_memory, g_all_memory, g_heap;  // da tela de depuração

}  // namespace

void read_misc_sync() {
    g_fake_movies = true;
    for (const Block& block : g_blocks) read_bytes(static_cast<uint8_t*>(block.data), block.size);
    g_menu.count = 2;
    g_menu.entries[0] = {D_003FA1D4, next_sound(), 0};
    g_menu.entries[1] = {D_003FA1D8, next_sound(), 0};
    D_003F6EFC = &g_menu;
    for (int32_t* value : {&g_screen_answer, &g_program_end, &g_free_memory, &g_all_memory, &g_heap}) *value = next();
    D_003F7FA4 = next(0, kSoundBlocks);
    for (int32_t i = 0; g_ok && i < D_003F7FA4; ++i) D_00697D38[i].size = next();
}

void print_misc_sync() {
    const int32_t movie = D_003FA164, paused = D_003FA158;
    D_003FA164 = movie_number(movie);
    D_003FA158 = movie_number(paused);
    std::printf("diversos");
    for (const Block& block : g_blocks) {
        std::printf(" ");
        for (size_t i = 0; i < block.size; ++i) std::printf("%02x", static_cast<const uint8_t*>(block.data)[i]);
    }
    std::printf("\n");
    D_003FA164 = movie;
    D_003FA158 = paused;
}

namespace {
void note(const char* name) { g_log += std::string(" ") + name; }
void note(const char* name, int32_t a) { g_log += std::string(" ") + name + std::to_string(a); }
void note(const char* name, int32_t a, int32_t b) { note(name, a), g_log += "," + std::to_string(b); }
}  // namespace

}  // namespace jlh::game

using namespace jlh::game;

extern "C" {

void FUN_0032f710(int32_t list, int32_t a, int32_t b) {
    if (!g_fake_movies) return movie_list_start(list, a, b);
    note("flash-abre", movie_number(list)), note("com", a, b);
}
void FUN_0032f6c0(int32_t list) {
    if (!g_fake_movies) return movie_list_stop(list);
    note("flash-para", movie_number(list));
}
void FUN_0032fb00(int32_t list) {
    if (!g_fake_movies) return movie_list_close(list);
    note("flash-fecha", movie_number(list));
}
int32_t two_hero_scene_update() {
    note("tela");
    return g_screen_answer;
}
void save_checkpoint(int32_t kind) { note("salva", kind); }
void FUN_0019ba58() { note("recarrega"); }
void FUN_00165d68() { note("ao-menu"); }
void hero_swap_update() { note("troca-heroi"); }
void sound_clear_game() { note("silencio"); }
void heap_shutdown_all() { note("junta-memoria"); }

int32_t FUN_0031c3e8() { return g_program_end; }
int32_t FUN_0031c358() { return g_free_memory; }
int32_t FUN_0031c398() { return g_all_memory; }
int32_t FUN_0017b4e0() { return g_heap; }

}
