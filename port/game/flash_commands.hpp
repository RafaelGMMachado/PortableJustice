#pragma once
#include <cstdint>
#include <string>
// Os comandos que um filme Flash manda ao jogo (repartidos pela FUN_00335578) e o estado do jogo que eles leem.

namespace jlh::game {

// Um nome já registrado: o texto e o número dele (FUN_001a74d8).
struct Name {
    const char* text;
    int32_t number;
};

std::string shown_text(const char* text);  // um texto no registro das chamadas: sem espaços nem letras fora do ASCII

// As globais que um caso de teste pode entregar como blocos da memória do console.
void add_command_globals();
void add_shared_command_globals();

// O mesmo para os comandos de flash_settings.cpp, com as classes e as respostas inventadas dos quadros avulsos.
void add_setting_globals();
void add_setting_regions();
void use_invented_channels();

// O memory card inventado dos quadros avulsos: responde conforme quantos pedidos já recebeu.
void use_invented_card();
bool invented_card(int32_t command, int32_t* result, int32_t* answer);  // falso se não está em uso

}  // namespace jlh::game
