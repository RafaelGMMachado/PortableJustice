#pragma once
#include <cstdint>
// A troca de quadro de um filme Flash (FUN_00332418): colocar e tirar objetos, os scripts do quadro, as variáveis e os textos.

extern "C" {
extern int32_t D_003FA220;     // objetos de texto criados pelos filmes
extern char D_006D54D0[0x80];  // a propriedade de um sprite, como texto (FUN_00332e40)
}

namespace jlh::game {

// Os métodos do alocador de nós de um sprite que pegam e devolvem memória.
void* grow_movie_pool(void* pool, uint32_t size);
void release_movie_slab(void* pool, void* slab);

// O que a tabela de textos do jogo responde a um filme: a frase de uma chave.
void* movie_sentence(const char* key, const char* table);
void* movie_name(void* table, const char* key);  // FUN_001a74d8: a chave já registrada, ou nada

int32_t run_movie_frames();  // comando "filme" do game_tool
int32_t run_movie_loads();   // comando "abre"

}  // namespace jlh::game
