// A troca de quadro de um filme Flash (FUN_00332418) e o que ela alcança: colocar e tirar objetos, os scripts do quadro, as
// variáveis, as propriedades e os textos. Tudo isso é o C de decomp/src; aqui ficam a memória dos filmes e as fronteiras.
//
// Provisório:
// - os comandos que um filme manda ao jogo estão em flash_commands.cpp, com as fronteiras deles;
// - abrir e soltar um filme estão em flash_load.cpp, com as fronteiras deles;
// - a tabela de textos responde com frases inventadas, iguais às do teste: a carga dela não foi portada;
// - fora dos testes, a memória dos filmes vem de calloc, e não do alocador do jogo.
#include "../../decomp/include/function_names.h"
#include "flash_frame.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "case_io.hpp"
#include "console_memory.hpp"
#include "flash_commands.hpp"
#include "flash_draw.hpp"
#include "flash_run.hpp"
#include "hud_draw.hpp"
#include "misc_sync.hpp"

using namespace jlh::game;

extern "C" {

int32_t D_003FA220;
volatile int32_t D_003F72E0;  // quadros desde a partida (hipótese)
char D_006D54D0[0x80];
// A pilha vazia de um script dá esta string, e "substring" lê além do fim dela: as globais vizinhas também entram.
extern const char D_003FA820[0x90] = {0, 0, 0, 0, 0, 0, 0, 0, '\xFF'};

#define TEXT(name, text) extern const char name[]; alignas(8) const char name[] = text;
#define SILENT(name) TEXT(name, "")
// Mensagens de depuração: o FUN_00380ec0 não faz nada com elas.
SILENT(D_003ECD38) SILENT(D_003ECD68) SILENT(D_003ED8F0) SILENT(D_003ED930) SILENT(D_003ED978) SILENT(D_003ED9A0)
SILENT(D_003ED9F0) SILENT(D_003EDA18) SILENT(D_003EDA50) SILENT(D_003EDAE8) SILENT(D_003EDB78) SILENT(D_003EDBA0)
SILENT(D_003EDBC8) SILENT(D_003EDC00) SILENT(D_003EDC20) SILENT(D_003EDC48) SILENT(D_003EDC60) SILENT(D_003EDC88)
SILENT(D_003EDCA0) SILENT(D_003EDCB0) SILENT(D_003EDCE0) SILENT(D_003EDD08) SILENT(D_003EDD30) SILENT(D_003EDD58)
SILENT(D_003EDD78) SILENT(D_003EDDA0) SILENT(D_003EDDC8) SILENT(D_003EDDE8) SILENT(D_003EDE08) SILENT(D_003EDE28)
SILENT(D_003EDE48) SILENT(D_003EDE70) SILENT(D_003EF2F8)
// O que os scripts comparam e montam.
TEXT(D_003FA258, "%d") TEXT(D_003FA260, "/") TEXT(D_003FA268, "%g") TEXT(D_003FA270, "%f") TEXT(D_003FA278, "100")
TEXT(D_003FA280, "0.000") TEXT(D_003FA288, "null") TEXT(D_003FA290, "%i") TEXT(D_003FA298, "true") TEXT(D_003FA2A0, "false")
TEXT(D_003FA2A8, " ") TEXT(D_003FA2B0, "CMD") TEXT(D_003FA2B8, "%c") TEXT(D_003FA2C0, "_level") TEXT(D_003FA2C8, "swf")
TEXT(D_003FA2D0, "txt") TEXT(D_003FA2D8, "T:") TEXT(D_003FA2E0, "_level0") TEXT(D_003FA2E8, "GET") TEXT(D_003FA2F0, "SET")
TEXT(D_003FA2F8, "CHEAT") TEXT(D_003FA300, "UNICODE") TEXT(D_003FA7E8, "gs") TEXT(D_003FA7F8, "pt") TEXT(D_003FA800, "~~U")
TEXT(D_003FA810, " ") TEXT(D_003EF258, "~~U:uistrings") TEXT(D_003EF280, "~~U:powerText") TEXT(D_003EF290, "~~U:ptChar")
TEXT(D_003FA808, "~~U:")
#undef SILENT
#undef TEXT

// A memória de um filme: em build_port.py (renames), as funções do player chamam estas em vez do alocador do jogo.
void* movie_new(int32_t size) {
    if (!has_console_memory()) return std::calloc(1, size);
    switch (size) {  // o que se cria, para saber onde estão os ponteiros
        case 0x04: return new_console_block(size, {});                                      // número de uma propriedade
        case 0x08: return new_console_block(size, {0, 4});                                  // valor na pilha, ou nó da lista de textos
        case 0x0C: return new_console_block(size, {0, 4, 8});                               // variável
        case 0x10: return new_console_block(size, {0, 4, 0xC});                             // sprite filho, na lista do pai
        case 0x1C: return new_console_block(size, {0, 4, 8, 12, 16, 20, 24});               // propriedades de um sprite
        case 0x24: return new_console_block(size, {});                                      // cor
        case 0x2C: return new_console_block(size, {0xC, 0x28});                             // caminho de um contorno
        case 0x30: return new_console_block(size, {8, 0xC, 0x10, 0x14, 0x28, 0x2C});        // ação de um script
        case 0x44: return new_console_block(size, {0xC, 0x10, 0x14, 0x18, 0x34, 0x38, 0x3C, 0x40});  // contorno
        case 0x48: return new_console_block(size, {0x40, 0x44});                            // aresta
        case 0x50: return new_console_block(size, {0x2C, 0x30});                            // sprite na lista do filme
        case 0x60: return new_console_block(size, {0x28, 0x2C, 0x58});                      // texto fixo
        case 0x70: return new_console_block(size, {4, 0x64, 0x68, 0x6C});                   // comando de um quadro
        case 0x88: return new_console_block(size, {0x28, 0x2C, 0x78});                      // bitmap
        case 0xA0: return new_console_block(size, {0x28, 0x2C, 0x70, 0x74, 0x78, 0x7C});    // forma
        case 0xA8: return new_console_block(size, {0x2C, 0x90, 0x94, 0x98, 0x9C, 0xA0});    // campo de texto
        case 0xC8:                                                                          // sprite
            return new_console_block(size, {0, 4, 8, 0x48, 0x4C, 0x50, 0x80, 0x84, 0x88, 0x8C, 0x90, 0x94, 0xB8, 0xBC, 0xC0, 0xC4});
        case 0x1D8:  // forma em transição: ela, a inicial e a final
            return new_console_block(size, {0x28, 0x2C, 0x3C, 0xB0, 0xB4, 0xF8, 0xFC, 0x100, 0x104, 0x150, 0x154, 0x198, 0x19C, 0x1A0, 0x1A4,
                                            0x1C8, 0x1CC, 0x1D0});
    }
    std::fprintf(stderr, "filme Flash: objeto de tamanho desconhecido (%d)\n", size);
    std::abort();
}
void* movie_new_text(int32_t size) { return has_console_memory() ? new_console_block(size, {}) : std::calloc(1, size); }
void movie_release(void* memory) {
    if (!has_console_memory()) return std::free(memory);
    g_log += " livre" + std::to_string(console_value(memory));
}
void movie_release_text(void* text) { movie_release(text); }

int32_t FUN_00332418(void* sprite, uint16_t frame, int32_t run);
int32_t lib_operator_new(void* list, const char* name, void* data, const char* level);
void FUN_0032f128(void* list, const char* level);
}

namespace jlh::game {

void release_movie_slab(void*, void* slab) {
    if (!has_console_memory()) return std::free(slab);
    g_log += " bloco-livre" + std::to_string(console_value(slab));
}

void* grow_movie_pool(void* pool, uint32_t size) {
    int32_t count, each;
    std::memcpy(&count, static_cast<uint8_t*>(pool) + 8, 4);
    std::memcpy(&each, static_cast<uint8_t*>(pool) + 12, 4);
    g_log += " bloco" + std::to_string(size);
    if (!has_console_memory()) return std::calloc(1, size);
    std::vector<int32_t> pointers{0, 4};
    for (int32_t i = 0; i < count; ++i)
        for (const int32_t at : {0, 0x14, 0x18, 0x1C, 0x20}) pointers.push_back(static_cast<int32_t>(size) - (count - i) * each + at);
    return new_console_block(size, std::move(pointers));
}

// Uma em cada quatro chaves não tem frase, e algumas têm a frase vazia; as outras são a chave com um enfeite.
void* movie_sentence(const char* key, const char* table) {
    static uint16_t text[0x100];
    const size_t size = std::strlen(key), sum = size + std::strlen(table);
    g_log += " frase:" + shown_text(key) + "," + shown_text(table);
    if (sum % 4 == 0) return nullptr;
    size_t at = 0;
    if (sum % 7) {
        for (size_t i = 0; i < size && at < 0x80; ++i) text[at++] = static_cast<uint8_t>(key[i]);
        text[at++] = sum % 3 ? '!' : 0x0D;
    }
    text[at] = 0;
    return text;
}
void* movie_name(void*, const char* key) {
    static Name found;
    g_log += " nome:" + shown_text(key);
    if (std::strlen(key) % 3) return nullptr;
    found = {key, static_cast<int32_t>(std::strlen(key) % 5)};
    return &found;
}

// O começo de um caso: globais e a memória dos filmes abertos.
void read_movies() {
    add_flash_regions();
    add_command_globals();
    add_shared_command_globals();
    add_run_globals();
    D_003FA1AC = next(), D_003FA220 = next(), D_003F7278 = static_cast<uint32_t>(next());
    D_003F72E0 = next();
    use_invented_card();
    const auto movies = static_cast<uint32_t>(next());
    D_003F81D0 = game_texts();
    read_console_blocks();
    D_003FA164 = static_cast<int32_t>(reinterpret_cast<uintptr_t>(native_address(movies)));
    keep_console_blocks();
}

// Quadros avulsos: as chamadas (sprite, quadro, com ou sem script, e o que mudar antes).
int32_t run_movie_frames() {
    read_movies();
    const int32_t stopped = D_003FA1AC;
    for (int32_t count = next(0, 1 << 20); g_ok && count > 0; --count) {
        void* sprite = native_address(static_cast<uint32_t>(next()));
        const int32_t frame = next(0, 0xFFFF), run = next(0, 1);
        for (int32_t pokes = next(0, 4096); g_ok && pokes > 0; --pokes) {  // endereço, tamanho (5: um ponteiro) e valor
            void* at = native_address(static_cast<uint32_t>(next()));
            const int32_t size = next(1, 5), value = next();
            if (g_ok) std::memcpy(at, &value, std::min(size, 4));
            if (g_ok && size == 5) to_native(at);
        }
        if (!g_ok) break;
        g_log.clear();
        const int32_t result = FUN_00332418(sprite, static_cast<uint16_t>(frame), run);
        std::printf("quadro %d %d %d %u %.127s\neventos%s\n", result, D_003FA1AC, D_003FA220, D_003F7278, D_006D54D0, g_log.c_str());
        print_console_changes();
        D_003FA1AC = stopped;  // um comando que fecha o filme (EXIT) pararia os próximos
    }
    return g_ok ? 0 : 1;
}

// Abrir (1: nome, conteúdo e nível), soltar (2: nível), rodar um quadro (0: sprite, quadro, com ou sem script), trocar um
// ponteiro (3: onde, valor) ou um número (4: onde, tamanho, valor), a tarefa "flashPlayerRun" (5) e iniciar (6: quadro, modo),
// parar (7) e fechar (8) os filmes da lista.
int32_t run_movie_loads() {
    read_movies();
    void* const list = reinterpret_cast<void*>(static_cast<uintptr_t>(D_003FA164));
    for (int32_t count = next(0, 1 << 20); g_ok && count > 0; --count) {
        const int32_t kind = next(0, 8);
        uint32_t values[3];
        for (uint32_t& value : values) value = static_cast<uint32_t>(next());
        const auto text = [&](int i) { return static_cast<const char*>(native_address(values[i])); };
        if (!g_ok) break;
        g_log.clear();
        int32_t result = 0;
        if (kind == 0) result = FUN_00332418(native_address(values[0]), static_cast<uint16_t>(values[1]), static_cast<int32_t>(values[2]));
        if (kind == 1) result = lib_operator_new(list, text(0), native_address(values[1]), text(2));
        if (kind == 2) FUN_0032f128(list, text(0));
        if (kind == 3) {
            void* const value = native_address(values[1]);
            std::memcpy(native_address(values[0]), &value, sizeof value);
        }
        if (kind == 4) std::memcpy(native_address(values[0]), &values[2], std::min<uint32_t>(values[1], 4));
        if (kind == 5) task_flashPlayerRun();
        const auto shown = static_cast<int32_t>(reinterpret_cast<uintptr_t>(list));
        if (kind == 6) movie_list_start(shown, static_cast<int32_t>(values[0]), static_cast<int32_t>(values[1]));
        if (kind == 7) movie_list_stop(shown);
        if (kind == 8) movie_list_close(shown);
        std::printf("quadro %d %d %d %u %.127s\neventos%s\n", result, D_003FA1AC, D_003FA220, D_003F7278, D_006D54D0, g_log.c_str());
        print_console_changes();
    }
    return g_ok ? 0 : 1;
}

}  // namespace jlh::game
