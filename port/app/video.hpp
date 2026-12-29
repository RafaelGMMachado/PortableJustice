// O vídeo do port: quem recebe as listas de desenho do jogo e guarda a imagem.
#pragma once

#include <algorithm>
#include <memory>
#include <string>

#include "../textures/packs.hpp"
#include "dma.hpp"

extern "C" float port_across;  // em camera.c
extern "C" int32_t port_camera_used, port_select_open;
extern "C" int32_t port_hud_both;  // em hud.cpp: sem entrelaçamento
extern "C" int32_t port_pictures;  // em text.c: há pacotes de texturas
extern "C" int32_t port_waves_limit;  // em hud.cpp, para ripples.c: quantas ondas de calor cobrem um ponto; 0: todas
extern "C" int32_t port_heat;  // idem; 0: nenhuma onda

namespace jlh::app {

// Quando o jogo cai para 30 quadros por segundo, os dois buffers da tela viram um só, de 448 linhas. A última mistura o que vem depois do buffer
// de desenho (no console também, mas a TV a escondia): fica de fora.
constexpr int kBothFields = 447;

struct Video {
    gs::Memory memory;
    gs::Report report;
    int scale = 0;            // vezes a resolução do console; 0: na janela, a que o monitor pede; sem janela, 1
    bool movie = false;       // um vídeo foi desenhado neste quadro
    int movieLines = 0;       // das 448 da tela, as que ele ocupa: as cenas da história são 16:9, com faixas pretas
    double widest = 0;        // proporção da imagem no jogo; 0: a da janela, até 21:9; sem janela, 4:3
    int fine = -1;            // cor de 8 bits e a imagem inteira na janela; -1: na janela ou com escala maior que 1 (--fine)
    float sharpness = 0.3f;   // da imagem na janela, de 0 a 1
    bool lighting = false;   // luz do que brilha sobre a cena (Gs::lightScene)
    gs::Backend::Lens lens{0, 1};  // para este quadro; distância 0: sem ela
    bool trail = true;        // o rastro do quadro anterior, que o jogo pede no zoom da câmera e ao entrar numa fase
    std::unique_ptr<gs::Backend> backend;
    std::unique_ptr<textures::Packs> packs;  // sem nenhum pacote, nenhum
    std::unique_ptr<gs::Gs> core;
    std::unique_ptr<GsThread> gs;
    std::unique_ptr<Vif1> vif;
    uint32_t shown = 0;     // endereço (em bytes) do buffer que o vblank escolheu
    int shownHeight = 224;  // ou kBothFields
    gs::Region shownRegion() const { return {0, shown >> 8, 10, 0, 0, 640, shownHeight}; }
    gs::Region drawn{};     // o buffer que o fim do quadro acabou de preencher; x1 = 0: nenhum
    double wanted() const;  // a proporção que as opções e a janela pedem, de 4:3 a 32:9
    // O que mostrar na janela. Um vídeo com faixas aparece sem elas, até a proporção pedida. O que sobra dos lados leva a própria imagem, desfocada:
    // nos vídeos, na tela de carga e no que mais for 4:3.
    gs::Fit fit() const {
        const double tall = movie ? std::max(movieLines / 448.0, 4.0 / 3 / wanted()) : 1;
        return {4.0 / 3 / port_across / tall, tall, wanted()};
    }
    int vblanks = 0;
    int steps = 0;       // passos de lógica do próximo quadro; 0: o que o jogo escolher, como no console
    int stepsTaken = 0;  // desde o começo
};
extern Video g_video;

// 640x448 pixels 0x00RRGGBB do buffer exibido, entregues a `show` na thread do GS.
void withPicture(std::function<void(const uint32_t*)> show);
void savePicture(const std::string& path);  // PPM do buffer exibido
void saveTarget(const std::string& path);   // PPM do buffer de desenho, para diagnóstico
void saveLarge(const std::string& path);    // PPM do buffer exibido (224 linhas) com todos os pixels de --scale
void saveWindow(const char* size);          // --window 1920x1080: saveScreen passa a gravar
void saveScreen(const std::string& path);   // PPM do que uma janela desse tamanho mostraria
void reportMissing();                       // funções do console sem versão nativa que o jogo chamou

}  // namespace jlh::app
