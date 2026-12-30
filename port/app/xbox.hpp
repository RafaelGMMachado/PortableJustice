// Os arquivos da versão de Xbox no formato da de PS2. Não depende do jogo: tests/test_port_xbox.py usa sozinho.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace jlh::app {

using Bytes = std::vector<uint8_t>;

Bytes pictureFromXbox(const Bytes& in, const std::string& name = {}, bool effect = false);  // uma textura solta (.tex)

Bytes filmFromXbox(const Bytes& in);  // um menu (.swb)
Bytes fontFromXbox(const Bytes& in);  // .fnt

Bytes modelFromXbox(const Bytes& in, const Bytes& picture, const std::string& name);  // .vif; `picture`: a textura dele
Bytes soundFromXbox(const Bytes& in, const std::string& name);  // .wav; `name`: o do PS2, "sup_atk1.vag"

// Falas, músicas e sons ambientes (.vat). `list`: o dialog.bin do Xbox, que sai com os lugares e as taxas do PS2.
Bytes streamsFromXbox(const Bytes& in, Bytes& list);

std::vector<int16_t> samplesFromXbox(const uint8_t* in, size_t size, int channels, int channel);  // o som aberto, de um dos lados

// Comprime um lado de um som em blocos de 16 bytes, 28 amostras cada. Um som longo pode vir em partes.
class Ps2Sound {
public:
    Bytes add(const std::vector<int16_t>& samples);
private:
    int history_[2] = {};
};

// `pack`: "ENGINE.LMP"; `sounds`: em MOUTH.LMP, as falas (.vat), que são trocadas pelas convertidas
Bytes lumpFromXbox(const std::string& pack, const Bytes& lump, Bytes* sounds = nullptr);

// O cenário, as texturas e as músicas de uma fase, com `sounds` vazio nas que não têm .vat.
struct XboxLevel { Bytes gob, textures, sounds; };
XboxLevel levelFromXbox(const Bytes& xboxGob, const Bytes& xboxTextures, const Bytes& xboxSounds);

}  // namespace jlh::app
