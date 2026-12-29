// De quem é cada controle ligado. Não lê aparelho nenhum: recebe os que existem a cada quadro (poll_controllers).
#pragma once

#include <cstdint>
#include <map>
#include <vector>

#include "pad.hpp"

namespace jlh::input {

enum class Device : uint8_t { keyboard, xbox, playstation };

struct Controller {
    int id;  // o mesmo enquanto ele está ligado
    Device kind;
    XInputPad pad;
};

// O teclado é sempre do jogador 1. O primeiro controle é dele também e o segundo, do 2; com um só, `secondPlayer` o dá ao jogador 2.
// Quem já tem um controle fica com ele: o que cai deixa a vaga, e o próximo a chegar a ocupa.
class Players {
public:
    void update(const std::vector<Controller>& found, bool anyKey, bool gameKey, bool secondPlayer);  // `gameKey`: uma tecla que o jogo usa
    const XInputPad* pad(int player) const { return slots_[player].id < 0 ? nullptr : &slots_[player].pad; }
    int id(int player) const { return slots_[player].id; }
    // Como o jogo vê a porta. O jogador 1 some só se jogava no controle e ele caiu, até voltar ou uma tecla ser apertada.
    bool present(int player) const { return slots_[player].id >= 0 || (player == 0 && !padDropped_); }
    Device used(int player) const { return slots_[player].used; }  // o que ele usou por último

private:
    struct Slot {
        int id = -1;
        Device used = Device::keyboard;
        XInputPad pad;
    };
    struct Watch {
        uint16_t before = 0, asked = 0;
        int wait = 0, alone = 0;
        bool copied = false, own = false;
    };
    bool own(const Controller& one, const std::vector<Controller>& all);

    Slot slots_[2];
    std::map<int, Watch> watched_;
    bool second_ = false, touched_ = false, onPad_ = false, padDropped_ = false;
};

}  // namespace jlh::input
