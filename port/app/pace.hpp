// O relógio do jogo na janela. A lógica anda em passos de 1/60 de segundo (59,94 por segundo, como no console); cada quadro desenhado faz os passos
// que o tempo real pede. Um PC que não chega a 60 quadros por segundo desenha menos, e o jogo continua na mesma velocidade.
#pragma once

#include <algorithm>
#include <cstdint>

namespace jlh::app {

class Pace {
public:
    static constexpr int kMost = 4;        // passos num quadro: abaixo de 15 quadros por segundo, o jogo fica lento
    static constexpr int64_t kStall = 15;  // atraso, em passos, que é uma parada (carregar uma fase, arrastar a janela) e não se recupera

    // `rate`: tiques do relógio por segundo.
    Pace(int64_t rate, int64_t now) : rate_(rate), start_(now) {}

    // O quadro está pronto. Diz quantos passos faz o próximo; antes dele, é preciso esperar até `due()`.
    int next(int64_t now) {
        done_ += steps_;
        const int64_t late = now > due() ? (now - due()) * 60000 / (rate_ * 1001) : 0;
        if (late >= kStall) start_ = now, done_ = 0;
        else if (late >= kMost) done_ += late - (kMost - 1);  // o que passa do limite se perde
        return steps_ = late >= kStall ? 1 : static_cast<int>(std::min<int64_t>(late + 1, kMost));
    }
    int64_t due() const { return start_ + done_ * rate_ * 1001 / 60000; }  // sem somar arredondamentos

private:
    const int64_t rate_;
    int64_t start_, done_ = 0;
    int steps_ = 1;
};

}  // namespace jlh::app
