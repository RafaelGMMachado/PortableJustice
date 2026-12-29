// Os vídeos do jogo: Bink versão "i", imagem YUV 4:2:0 e uma faixa de som, ou as seis dos vídeos do Xbox, que aqui saem em estéreo.
#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <vector>

namespace jlh::video {

class Bits;

// Som Bink (DCT): cada pacote tem um ou mais blocos, emendados com uma pequena sobreposição.
class BinkAudio {
public:
    BinkAudio() = default;
    BinkAudio(int rate, int channels);
    void decode(const uint8_t* data, size_t size, std::vector<int16_t>& out);  // canais intercalados
    void reset() { first_ = true; }

private:
    void block(Bits& bits);
    int channels_ = 0, length_ = 0;
    float root_ = 0;
    std::vector<int> bands_;
    std::vector<float> samples_[2], tail_[2], scratch_;
    bool first_ = true;
};

class BinkMovie {
public:
    using Read = std::function<void(size_t at, size_t count, uint8_t* to)>;  // lança std::runtime_error se não der
    BinkMovie(size_t size, Read read);              // lê um quadro de cada vez; std::runtime_error se não for um arquivo destes
    explicit BinkMovie(std::vector<uint8_t> file);  // o arquivo inteiro na memória

    int width() const { return width_; }
    int height() const { return height_; }
    int frames() const { return static_cast<int>(offsets_.size()) - 1; }
    double rate() const { return rate_; }  // quadros por segundo
    int audioRate() const { return audioRate_; }
    int channels() const { return channels_; }

    int next() const { return next_; }     // o próximo quadro a decodificar
    void rewind();
    void advance(std::vector<int16_t>& sound);  // decodifica o quadro; o som dele é acrescentado
    void picture(uint32_t* out) const;          // a imagem atual, 0x80BBGGRR

    struct Plane {
        int width = 0, height = 0, stride = 0;  // o tamanho do plano; a memória vai até múltiplos de 8
        std::vector<uint8_t> pixels;
    };
    const Plane& plane(int i) const { return planes_[static_cast<size_t>(i)]; }  // Y, U, V

private:
    struct Tree {
        int number = 0;
        std::array<uint8_t, 16> symbols{};
    };
    struct Bundle {  // valores de um tipo, lidos em lotes por linha de blocos
        int lengthBits = 0;
        Tree tree;
        std::vector<int16_t> values;
        size_t used = 0;
        bool ended = false;
    };
    static Tree readTree(Bits& bits);
    static int symbol(Bits& bits, const Tree& tree);
    static int count(Bits& bits, Bundle& bundle);
    void readTypes(Bits& bits, Bundle& bundle);
    void readColors(Bits& bits, Bundle& bundle);
    void readPlane(Bits& bits, int which);

    std::vector<uint8_t> part(size_t at, size_t count) const;
    void mix(std::vector<int16_t>& sound);

    size_t size_ = 0;
    Read read_;
    std::vector<uint32_t> offsets_;
    int width_ = 0, height_ = 0, audioRate_ = 0, channels_ = 0, next_ = 0;
    double rate_ = 0;
    std::array<Plane, 3> planes_, last_;
    std::array<Bundle, 9> bundles_;
    std::array<Tree, 16> highColors_;
    int lastHigh_ = 0;
    std::vector<BinkAudio> audio_;               // uma por faixa
    std::vector<std::vector<int16_t>> waiting_;  // o som de cada uma das seis, à espera das outras
};

}  // namespace jlh::video
