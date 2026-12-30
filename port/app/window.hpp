// Janela, teclado e controle.
#pragma once

#include <cstdint>
#include <filesystem>

#include "buttons.hpp"
#include "options.hpp"
#include "settings.hpp"

namespace jlh::app {

void openWindow(const std::filesystem::path& controls, const Settings& settings);  // `controls`: arquivo como port/input/pad_default.cfg
void loadControls(const std::filesystem::path& controls);        // só o arquivo, sem a janela. As linhas depois de [heroes] ou [menus] valem só ali
void chooseButtons(ButtonStyle style, int frame = 0, int player = 0);  // a partir de um quadro; os do 1 valem para os dois, se nada se disser do 2
void useSettings(const Settings& settings);     // as que as opções mostram e mudam; a imagem e o som passam a segui-las
Options openOptions(Options::Page page);        // com o que vale agora
void updateOptions(Options& options, uint32_t menu, uint32_t held);  // um quadro da página aberta
void keepOptions(const Options& options);       // ao fechar: passa a valer e grava
void keepOptionsIn(const char* prefix);         // nos testes: grava com este começo de nome
void pickIn(const std::filesystem::path& disc); // nos testes, sem janela: o que se escolhe como disco de PSP ou de Xbox
bool leaving();                                 // escolheram sair
void keepWindow();                              // ao fechar: grava o tamanho e o lugar da janela, se mudaram
bool windowOpen();
double windowAspect();  // largura / altura; 0 sem janela                      // trata as mensagens; falso depois que a pessoa fecha
void presentFrame();                    // mostra o quadro (ou o entrega a quem desenha entre os passos), espera a hora do próximo e diz quantos passos ele faz (pace.hpp)

// Sem janela: "10:CROSS 40: 60:LSTICKUP,CROSS" aperta X no quadro 10, solta no 40... "10:CROSS|SQUARE": X para os menus e quadrado para o personagem.
// "10:-": o controle caiu. O jogador 2 só tem controle a partir do primeiro passo do roteiro dele.
void scriptPad(const char* script, int player = 0);
void nextPad(int frame);
void vibratePad(int port, bool small, uint8_t big);  // só com janela
void stopPads();                                     // ao sair
bool readGamePad(int port, bool hero, uint8_t out[8]);  // no formato do jogo; `hero`: com as teclas do personagem, e não as dos menus

}  // namespace jlh::app
