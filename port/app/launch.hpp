// O jogo aberto com dois cliques: configuração, arquivos do disco e avisos numa caixa, já que não há terminal.
#pragma once

#include <filesystem>

#include "../input/pad.hpp"
#include "settings.hpp"

namespace jlh::app {

extern bool g_launched;  // aberto para jogar: sem argumentos, ou só com os de launch()

struct Launch {
    Settings settings;
    std::filesystem::path disc, extras, movies, controls, saves, achievements;
    std::filesystem::path textures, extract;  // os pacotes, e onde gravar as texturas do jogo; o segundo só com --extract
};

// Os argumentos são para jogar? Nenhum, ou estes, que um programa que abre jogos passa (recomplauncher.json):
//   --game ARQUIVO  a imagem do disco (.iso) ou a pasta com os arquivos dele, no lugar da linha "game ="
//   --psp=ARQUIVO   opcional: o disco da versão de PSP, no lugar da linha "psp ="; num argumento só porque o launcher deixa de fora o que não foi escolhido
//   --data PASTA    onde fica tudo o que o jogo grava: configuração, controles, saves e game.log. Também vale RECOMPLAUNCHER_DATA
//   --extract PASTA para quem faz pacotes de texturas (port/textures/README.md): grava ali as que aparecerem
bool wantsLaunch();
Launch launch();                 // lê (ou cria) settings.txt na pasta de dados (recompdata, ao lado do programa, se ninguém disser outra), e acha os arquivos; a saída vai para game.log. Os arquivos com os nomes de antes, em português, passam para os de agora
void tell(const char* message);  // só com g_launched: mostra a caixa e espera
std::filesystem::path usualControls();  // o arquivo de controles que vem com o port; vazio se não está por perto
bool saveOptions(const Settings& settings, const input::PadConfig* hero, const input::PadConfig* menus);  // só com g_launched; controles nulos: não mudaram
bool saveWindow(const Settings& settings);  // só o tamanho e o lugar da janela
std::string launchProblem();    // o que falta para jogar; vazio se nada

// Os códigos de saída que recomplauncher.json explica.
constexpr int kNoGame = 20, kBadSettings = 21;
int problemCode();

}  // namespace jlh::app
