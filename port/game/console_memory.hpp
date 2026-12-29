// Pedaços da memória do console entregues por um caso de teste: grafos com ponteiros (fontes, filmes Flash, modelos).
// Cada bloco leva o endereço original, e os ponteiros dentro dele viram endereços do PC.
#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>

namespace jlh::game {

void read_console_blocks();
// Uma faixa do console que já existe no port com outro conteúdo (tabela de métodos, buffer de pose, global).
void add_console_region(uint32_t original, void* native, size_t size);

// Uma global que o caso pode entregar como um bloco (mesmo endereço e tamanho): o conteúdo vai para ela, e as mudanças saem dela.
void add_console_global(uint32_t original, void* native, size_t size);

// Um endereço fora de tudo o que foi entregue fica opaco: 0x80000000 a mais. Dá para guardar, comparar e devolver, e
// quem o ler ou chamar para o programa na hora, porque um processo de 32 bits não tem memória ali.
void* native_address(uint32_t original);
uint32_t original_address(const void* pointer);  // 0 se não é de um bloco, de uma região nem opaco
uint32_t console_value(const void* pointer);     // o endereço original ou, sem ele, o próprio valor
bool has_console_block(uint32_t original);

// Memória que o próprio trecho testado aloca: endereços em sequência a partir de kNewMemory, iguais aos que o teste dá ao
// original. Nada é reaproveitado. `pointers`: onde estão os ponteiros.
constexpr uint32_t kNewMemory = 0x02000000;
void* new_console_block(size_t size, std::vector<int32_t> pointers);
bool has_console_memory();  // falso fora dos testes

void to_native(void* field);  // o ponteiro guardado em `field`
void to_original(void* field);
void keep_console_blocks();    // guarda o conteúdo de agora para a próxima linha de mudanças
void print_console_changes();  // as palavras de 32 bits que mudaram desde então, com o endereço
void print_console_blocks();  // os que o caso pediu para comparar: endereço e hash do conteúdo

}  // namespace jlh::game
