// As opções, em seções: as do próprio jogo (brilho, volumes, experiência, números de dano e vibração) junto com as do port. E a pergunta de sair. Quem as mostra é menus.cpp.
#pragma once

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "../input/pad.hpp"
#include "../textures/packs.hpp"
#include "settings.hpp"

namespace jlh::app {

// Os botões do controle como o jogo os guarda (FUN_0018a110); nos lados, o direcional e o analógico.
constexpr uint32_t kMenuStart = 0x800, kMenuTriangle = 0x10, kMenuCross = 0x40, kMenuUp = 0x101000, kMenuRight = 0x802000, kMenuDown = 0x204000, kMenuLeft = 0x408000;

class Options {
public:
    enum Page { sections, graphics, sound, gameplay, controls, buttons, achievements, textures, levels, cheats, quit };  // `sections`: a primeira, que abre as outras
    struct Row {
        std::string label, value;
        bool arrows = false;  // muda com os lados
        bool dim = false;     // ainda não é da pessoa
    };

    Options(Page page, const Settings& settings, const input::PadConfig& hero, const input::PadConfig& menus, const input::PadConfig& heroUsual, const input::PadConfig& menusUsual);

    // `menu`: os botões do menu recém-apertados. As teclas e o controle do PC só servem para escolher um botão novo.
    void update(const std::vector<int>& keys, const input::XInputPad& pad, uint32_t menu, uint32_t menuHeld);
    std::vector<Row> rows() const;
    std::string title() const;
    Page page() const { return page_; }
    int line() const { return line_; }
    int achievement() const { return page_ == achievements ? line_ : -1; }  // a da linha atual
    bool waiting() const { return waiting_; }
    const std::string& note() const { return note_; }
    void picked(const std::string& disc, bool good);  // o que saiu da escolha do disco; vazio: desistiu

    // As opções do jogo, com os números que ele mostra. Quem as lê e muda é menus.cpp; os nomes são os do disco, no idioma escolhido.
    struct Game {
        int brightness = 50, music = 100, effects = 100, split = 70;  // `split`: a parte da experiência de quem derrota, de 50 a 100
        bool damage = false, vibration = true;
        bool operator==(const Game&) const = default;
    } game;
    enum Name { kOptions, kBrightness, kMusic, kEffects, kSplit, kDamage, kVibration, kNames };
    std::string names[kNames] = {"Options Menu", "Brightness", "Music Volume", "Sfx Volume", "Exp Split", "Damage Numbers", "Vibration"};

    Settings settings;
    input::PadConfig configs[2];  // dos menus e do personagem, como em window.cpp
    bool closed = false, leave = false;
    bool sony = false;     // chamar os botões do controle pelos nomes de PlayStation
    bool extras = true;    // o jogo já abriu com o disco de PSP; senão a primeira página oferece pôr
    std::vector<Row> places;  // a lista de fases, quando se pode escolher uma
    int here = 0;             // a fase em que se está, nessa lista
    int place = -1;           // a escolhida, ao fechar
    std::vector<jlh::textures::Pack> packs;  // de texturas, em ordem
    // As trapaças do próprio jogo, só na pausa. Quem as liga é menus.cpp.
    bool canCheat = false;
    uint32_t cheating = 0;   // as ligadas, como o jogo as guarda (0x4C0120)
    bool cheated = false;    // por causa delas as conquistas não saem agora: o título da página o diz
    bool cheatsKept = false; // este save já não tem conquistas
    int cheat = -1;          // a pedida neste quadro, pelo número que o jogo lhe dá (FUN_001115d8), e se é para ligar
    bool cheatOn = false;
    bool movies = true;    // idem, com os vídeos do Xbox
    bool picking = false;  // a janela de escolher o arquivo está aberta (window.cpp)
    bool xbox = false;     // e o disco pedido é o de Xbox, e não o de PSP

private:
    void choose(int side);
    void open(Page page);
    void back();
    void look(uint32_t menu, int count);
    void tellPack();
    void trick(bool confirmed, bool sure);
    void assign(int key, uint32_t button);

    input::PadConfig usual_[2];
    Page page_;
    int line_ = 0;
    std::vector<std::pair<Page, int>> back_;  // de onde se veio
    bool sure_ = false;    // confirmar outra vez: esta trapaça fica no save
    bool moving_ = false;  // um pacote, com os botões de cima e de baixo
    bool hero_ = true, pad_ = false, waiting_ = false, held_ = true, started_ = false;
    std::string note_;
    std::vector<int> keys_;
    uint32_t buttons_ = 0;
};

// O nome de um botão do console no teclado ou no controle, em Latin-1; vazio com os do PS2 ou se nada faz as vezes dele.
std::string buttonWord(input::Target target, ButtonStyle style, const input::PadConfig& config);
std::string controlsText(const input::PadConfig& hero, const input::PadConfig& menus);  // o arquivo de controles
std::string settingsText(std::string text, const Settings& settings);                   // o de configuração, com os valores novos
std::string settingsNow(const std::string& old);  // o arquivo de quando os nomes eram em português, com os de agora
std::string placeText(std::string text, const Settings& settings);                      // só com o tamanho e o lugar da janela

}  // namespace jlh::app
