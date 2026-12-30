// Segue o decodificador do FFmpeg (libavcodec/bink.c, binkdsp.c e binkaudio.c), reescrito só para a versão que o jogo usa.
// Copyright (c) 2009 Konstantin Shishkov, (c) 2011 Peter Ross, (c) 2007-2011 Peter Ross e Daniel Verkamp (som). LGPL 2.1 ou posterior; aqui, sob a
// GPL 3 deste projeto.
#include "bink.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>

#include "bink_tables.hpp"

namespace jlh::video {

namespace {
[[noreturn]] void broken(const char* what) { throw std::runtime_error(std::string("damaged Bink movie: ") + what); }
}  // namespace

// Bits do menos para o mais significativo; depois do fim, erro.
class Bits {
public:
    Bits(const uint8_t* data, size_t size) : data_(data), end_(size * 8) {}
    uint32_t get(int count) {
        const uint32_t value = peek(count);
        skip(static_cast<size_t>(count));
        return value;
    }
    bool one() { return get(1) != 0; }
    uint32_t peek(int count) const {
        uint64_t word = 0;
        const size_t byte = at_ / 8, size = end_ / 8;
        if (byte < size) std::memcpy(&word, data_ + byte, std::min<size_t>(8, size - byte));
        return static_cast<uint32_t>(word >> (at_ & 7) & ((uint64_t{1} << count) - 1));
    }
    void skip(size_t count) {
        at_ += count;
        if (at_ > end_) broken("it ended too soon");
    }
    int withSign(int value) { return value && one() ? -value : value; }
    void align32() { at_ = std::min(end_, (at_ + 31) & ~size_t{31}); }
    bool ended() const { return at_ >= end_; }

private:
    const uint8_t* data_;
    size_t at_ = 0, end_;
};

namespace {

uint32_t word(const std::vector<uint8_t>& file, size_t at) {
    if (at + 4 > file.size()) broken("header");
    uint32_t value;
    std::memcpy(&value, &file[at], 4);
    return value;
}

int lengthBits(int most) { return std::bit_width(static_cast<uint32_t>(most + 511)); }

// Código curto -> folha da árvore e tamanho do código, para as 16 árvores fixas.
struct Codes {
    struct Leaf { uint8_t index, length; };
    std::array<std::array<Leaf, 128>, 16> leaves{};
    Codes() {
        for (size_t tree = 0; tree < 16; ++tree)
            for (size_t i = 0; i < 16; ++i)
                for (size_t code = kTreeBits[tree][i]; code < 128; code += size_t{1} << kTreeLengths[tree][i]) leaves[tree][code] = {static_cast<uint8_t>(i), kTreeLengths[tree][i]};
    }
};
const Codes g_codes;

// Transformada inversa, em inteiros.
int scaled(int a, int b) { return static_cast<int>(static_cast<uint32_t>(a) * static_cast<uint32_t>(b)) >> 11; }
template <int kStep, int kShift> void transform(const int32_t* in, int32_t* out) {
    const auto s = [&](int i) { return in[i * kStep]; };
    const int a0 = s(0) + s(4), a1 = s(0) - s(4), a2 = s(2) + s(6), a3 = scaled(2896, s(2) - s(6));
    const int a4 = s(5) + s(3), a5 = s(5) - s(3), a6 = s(1) + s(7), a7 = s(1) - s(7);
    const int b0 = a4 + a6, b1 = scaled(3784, a5 + a7), b2 = scaled(-5352, a5) - b0 + b1, b3 = scaled(2896, a6 - a4) - b2, b4 = scaled(2217, a7) + b3 - b1;
    const int values[] = {a0 + a2 + b0, a1 + a3 - a2 + b2, a1 - a3 + a2 + b3, a0 - a2 - b4, a0 - a2 + b4, a1 - a3 + a2 - b3, a1 + a3 - a2 - b2, a0 + a2 - b0};
    for (int i = 0; i < 8; ++i) out[i * kStep] = kShift ? (values[i] + 0x7F) >> 8 : values[i];
}
void inverse(int32_t (&block)[64]) {
    int32_t middle[64];
    for (int i = 0; i < 8; ++i) transform<8, 0>(block + i, middle + i);
    for (int i = 0; i < 64; i += 8) transform<1, 8>(middle + i, block + i);
}

// Os coeficientes vêm por planos de bits: uma lista de grupos de 4 a abrir (0 a 2) ou de coeficientes já separados (3).
struct Walk {
    int index[128], mode[128], first = 64, last = 64;
    void add(int i, int m) { index[last] = i, mode[last++] = m; }
    template <class Found> void pass(Bits& bits, const Found& found) {
        for (int at = first; at < last;) {
            if (!(mode[at] | index[at]) || !bits.one()) {
                ++at;
                continue;
            }
            int i = index[at];
            const int kind = mode[at];
            if (kind == 1) {
                mode[at] = 2;
                for (int k = 0; k < 3; ++k) {
                    if (last == 128) broken("too many coefficients");
                    add(i += 4, 2);
                }
            } else if (kind == 3) {
                index[at] = mode[at] = 0, ++at;
                if (!found(i)) return;
            } else {
                if (kind == 0) index[at] = i + 4, mode[at] = 1;
                else index[at] = mode[at] = 0, ++at;
                for (int k = 0; k < 4; ++k, ++i) {
                    if (bits.one()) {
                        if (!first) broken("too many coefficients");
                        index[--first] = i, mode[first] = 3;
                    } else if (!found(i)) return;
                }
            }
        }
    }
};

void readBlock(Bits& bits, int32_t (&block)[64], int first, const uint32_t (&quant)[16][64]) {
    std::memset(block, 0, sizeof block);
    block[0] = first;
    Walk walk;
    walk.add(4, 0), walk.add(24, 0), walk.add(44, 0), walk.add(1, 3), walk.add(2, 3), walk.add(3, 3);
    int found[64], total = 0;
    for (int plane = static_cast<int>(bits.get(4)) - 1; plane >= 0; --plane)
        walk.pass(bits, [&](int i) {
            if (total == 63) broken("too many coefficients");
            const int value = static_cast<int>(bits.get(plane) | 1u << plane);
            block[kScan[i]] = bits.one() ? -value : value;
            found[total++] = i;
            return true;
        });
    const uint32_t(&scale)[64] = quant[bits.get(4)];
    const auto apply = [&](int at, int i) { block[at] = static_cast<int32_t>(static_cast<uint32_t>(block[at]) * scale[i]) >> 11; };
    apply(0, 0);
    for (int k = 0; k < total; ++k) apply(kScan[found[k]], found[k]);
    inverse(block);
}

void readResidue(Bits& bits, int32_t (&block)[64]) {
    std::memset(block, 0, sizeof block);
    int left = static_cast<int>(bits.get(7));
    Walk walk;
    walk.add(4, 0), walk.add(24, 0), walk.add(44, 0), walk.add(0, 2);
    int found[64], total = 0;
    for (int bit = 1 << bits.get(3); bit; bit >>= 1) {
        for (int k = 0; k < total; ++k) {
            if (!bits.one()) continue;
            block[found[k]] += block[found[k]] < 0 ? -bit : bit;
            if (--left < 0) return;
        }
        walk.pass(bits, [&](int i) {
            if (total == 64) broken("too many coefficients");
            found[total++] = kScan[i];
            block[kScan[i]] = bits.one() ? -bit : bit;
            return --left >= 0;
        });
        if (left < 0) return;
    }
}

enum Source { kTypes, kBigTypes, kColors, kPattern, kMoveX, kMoveY, kIntra, kInter, kRuns };
enum Block { kSkip, kBig, kMotion, kRun, kResidue, kIntraBlock, kFill, kInterBlock, kTwoColors, kRaw };

}  // namespace

BinkMovie::Tree BinkMovie::readTree(Bits& bits) {
    Tree tree;
    tree.number = static_cast<int>(bits.get(4));
    for (uint8_t i = 0; i < 16; ++i) tree.symbols[i] = i;
    if (!tree.number) return tree;
    if (bits.one()) {  // os primeiros símbolos, e o resto em ordem
        bool used[16] = {};
        size_t next = 0;
        for (const size_t last = bits.get(3); next <= last;) used[tree.symbols[next++] = static_cast<uint8_t>(bits.get(4))] = true;
        for (uint8_t i = 0; i < 16 && next < 16; ++i)
            if (!used[i]) tree.symbols[next++] = i;
        return tree;
    }
    const int rounds = static_cast<int>(bits.get(2));  // intercalações sucessivas
    for (int round = 0; round <= rounds; ++round) {
        const size_t size = size_t{1} << round;
        const std::array<uint8_t, 16> in = tree.symbols;
        for (size_t start = 0; start < 16; start += 2 * size)
            for (size_t a = 0, b = 0; a + b < 2 * size;) {
                const bool second = a == size || (b < size && bits.one());
                const size_t from = start + (second ? size + b : a), to = start + a + b;
                tree.symbols[to] = in[from];
                ++(second ? b : a);
            }
    }
    return tree;
}

int BinkMovie::symbol(Bits& bits, const Tree& tree) {
    const Codes::Leaf leaf = g_codes.leaves[static_cast<size_t>(tree.number)][bits.peek(7)];
    bits.skip(leaf.length);
    return tree.symbols[leaf.index];
}

// Quantos valores vêm agora: nenhum enquanto ainda houver dos anteriores, ou depois do fim.
int BinkMovie::count(Bits& bits, Bundle& bundle) {
    if (bundle.ended || bundle.values.size() > bundle.used) return 0;
    const int total = static_cast<int>(bits.get(bundle.lengthBits));
    if (!total) bundle.ended = true;
    bundle.values.clear(), bundle.used = 0;
    return total;
}

void BinkMovie::readTypes(Bits& bits, Bundle& bundle) {
    static constexpr size_t kRepeats[] = {4, 8, 12, 32};
    const size_t total = static_cast<size_t>(count(bits, bundle));
    if (!total) return;
    if (bits.one()) return bundle.values.assign(total, static_cast<int16_t>(bits.get(4)));
    int16_t last = 0;
    while (bundle.values.size() < total) {
        const int value = symbol(bits, bundle.tree);
        if (value < 12) bundle.values.push_back(last = static_cast<int16_t>(value));
        else bundle.values.insert(bundle.values.end(), kRepeats[value - 12], last);
    }
    if (bundle.values.size() != total) broken("too many block types");
}

void BinkMovie::readColors(Bits& bits, Bundle& bundle) {
    const size_t total = static_cast<size_t>(count(bits, bundle));
    if (!total) return;
    const auto color = [&] {
        lastHigh_ = symbol(bits, highColors_[static_cast<size_t>(lastHigh_)]);
        return static_cast<int16_t>(lastHigh_ << 4 | symbol(bits, bundle.tree));
    };
    if (bits.one()) return bundle.values.assign(total, color());
    while (bundle.values.size() < total) bundle.values.push_back(color());
}

void BinkMovie::readPlane(Bits& bits, int which) {
    Plane& plane = planes_[static_cast<size_t>(which)];
    const Plane& old = last_[static_cast<size_t>(which)];
    const int shift = which ? 4 : 3, columns = (width_ + (1 << shift) - 1) >> shift, rows = (height_ + (1 << shift) - 1) >> shift, stride = plane.stride;
    const int width = std::max(plane.width, 8), aligned = (width + 7) & ~7;

    const int lengths[] = {aligned >> 3, aligned >> 4, columns * 64, columns << 3, aligned >> 3, aligned >> 3, aligned >> 3, aligned >> 3, columns * 48};
    for (int i = 0; i < 9; ++i) {
        Bundle& bundle = bundles_[static_cast<size_t>(i)];
        if (i == kColors) {
            for (Tree& tree : highColors_) tree = readTree(bits);
            lastHigh_ = 0;
        }
        if (i != kIntra && i != kInter) bundle.tree = readTree(bits);
        bundle.lengthBits = lengthBits(lengths[i]), bundle.values.clear(), bundle.used = 0, bundle.ended = false;
    }
    const auto value = [&](Source source) -> int {
        Bundle& bundle = bundles_[source];
        if (bundle.used >= bundle.values.size()) broken("missing values");
        return bundle.values[bundle.used++];
    };
    const auto bulk = [&](Source source, const auto& read, const auto& same) {  // um valor só, ou um por um
        Bundle& bundle = bundles_[source];
        const size_t total = static_cast<size_t>(count(bits, bundle));
        if (!total) return;
        if (bits.one()) return bundle.values.assign(total, static_cast<int16_t>(same()));
        while (bundle.values.size() < total) bundle.values.push_back(static_cast<int16_t>(read(bundle)));
    };
    const auto starts = [&](Source source, bool sign) {
        Bundle& bundle = bundles_[source];
        const int total = count(bits, bundle);
        if (!total) return;
        int now = static_cast<int>(bits.get(sign ? 10 : 11));
        if (sign) now = bits.withSign(now);
        bundle.values.push_back(static_cast<int16_t>(now));
        for (int left = total - 1; left > 0; left -= 8) {
            const int size = static_cast<int>(bits.get(4));
            for (int i = 0; i < std::min(left, 8); ++i) {
                if (size) now += bits.withSign(static_cast<int>(bits.get(size)));
                bundle.values.push_back(static_cast<int16_t>(now));
            }
        }
    };

    for (int row = 0; row < rows; ++row) {
        readTypes(bits, bundles_[kTypes]);
        readTypes(bits, bundles_[kBigTypes]);
        readColors(bits, bundles_[kColors]);
        {
            Bundle& bundle = bundles_[kPattern];
            for (int left = count(bits, bundle); left > 0; --left) {
                const int low = symbol(bits, bundle.tree);
                bundle.values.push_back(static_cast<int16_t>(low | symbol(bits, bundle.tree) << 4));
            }
        }
        for (const Source source : {kMoveX, kMoveY})
            bulk(source, [&](const Bundle& bundle) { return bits.withSign(symbol(bits, bundle.tree)); }, [&] { return bits.withSign(static_cast<int>(bits.get(4))); });
        starts(kIntra, false);
        starts(kInter, true);
        bulk(kRuns, [&](const Bundle& bundle) { return symbol(bits, bundle.tree); }, [&] { return bits.get(4); });

        for (int column = 0; column < columns; ++column) {
            uint8_t* const to = &plane.pixels[static_cast<size_t>(8 * (row * stride + column))];
            const auto copy = [&](int x, int y) {
                x += 8 * column, y += 8 * row;
                if (x < 0 || y < 0 || x > 8 * (columns - 1) || y > 8 * (rows - 1)) broken("movement out of the picture");
                const uint8_t* const from = &old.pixels[static_cast<size_t>(y * stride + x)];
                for (int i = 0; i < 8; ++i) std::memcpy(to + i * stride, from + i * stride, 8);
            };
            const auto moved = [&] {
                const int x = value(kMoveX);
                copy(x, value(kMoveY));
            };
            int32_t block[64];
            // Os blocos que são feitos do nada, em 8x8.
            const auto make = [&](int type) {
                switch (type) {
                case kRun: {
                    const uint8_t* order = kPatterns[bits.get(4)];
                    int filled = 0;
                    while (filled < 63) {
                        const int run = value(kRuns) + 1;
                        if ((filled += run) > 64) broken("repetition too long");
                        const bool same = bits.one();
                        const int color = same ? value(kColors) : 0;
                        for (int i = 0; i < run; ++i) block[*order++] = same ? color : value(kColors);
                    }
                    if (filled == 63) block[*order] = value(kColors);
                    break;
                }
                case kIntraBlock: {
                    const int first = value(kIntra);
                    readBlock(bits, block, first, kIntraQuant);
                    break;
                }
                case kFill: std::fill_n(block, 64, value(kColors)); break;
                case kTwoColors: {
                    const int zero = value(kColors), one = value(kColors);
                    for (int y = 0; y < 8; ++y)
                        for (int x = 0, pattern = value(kPattern); x < 8; ++x, pattern >>= 1) block[8 * y + x] = pattern & 1 ? one : zero;
                    break;
                }
                case kRaw:
                    for (int32_t& pixel : block) pixel = value(kColors);
                    break;
                default: broken("block type");
                }
            };
            const auto each = [&](const auto& what) {
                for (int y = 0; y < 8; ++y)
                    for (int x = 0; x < 8; ++x) what(to[y * stride + x], block[8 * y + x]);
            };
            const auto add = [](uint8_t& pixel, int32_t by) { pixel = static_cast<uint8_t>(pixel + by); };

            const int type = value(kTypes);
            switch (type) {
            case kSkip: copy(0, 0); break;
            case kBig:  // um bloco de 8x8 esticado para 16x16; na linha de baixo ele já foi feito
                if (!(row & 1) && !(column & 1)) {
                    make(value(kBigTypes));
                    if (row + 1 >= rows || column + 1 >= columns) broken("large block at the edge");
                    for (int y = 0; y < 16; ++y)
                        for (int x = 0; x < 16; ++x) to[y * stride + x] = static_cast<uint8_t>(block[y / 2 * 8 + x / 2]);
                }
                ++column;
                break;
            case kMotion: moved(); break;
            case kResidue:
                moved();
                readResidue(bits, block);
                each(add);
                break;
            case kInterBlock: {
                moved();
                const int first = value(kInter);
                readBlock(bits, block, first, kInterQuant);
                each(add);
                break;
            }
            default:
                make(type);
                each([](uint8_t& pixel, int32_t color) { pixel = static_cast<uint8_t>(color); });
            }
        }
    }
    bits.align32();
}

// As seis faixas do Xbox, uma por canal: frente (esquerda e direita), trás (esquerda e direita), graves e centro. A ordem e os pesos saíram da comparação com a faixa
// estéreo dos mesmos vídeos no PS2 (mínimos quadrados), e o atraso também: lá o som começa 9586 amostras depois, com a mesma imagem.
constexpr size_t kSurround = 6, kSurroundDelay = 9586;
constexpr float kFront = 0.92f, kBack = 0.45f, kLow = 0.25f, kCenter = 0.66f;

BinkMovie::BinkMovie(std::vector<uint8_t> file)
    : BinkMovie(file.size(), [kept = std::make_shared<const std::vector<uint8_t>>(std::move(file))](size_t at, size_t count, uint8_t* to) { std::memcpy(to, kept->data() + at, count); }) {}

std::vector<uint8_t> BinkMovie::part(size_t at, size_t count) const {
    if (at > size_ || count > size_ - at) broken("the file ends too soon");
    std::vector<uint8_t> out(count);
    if (count) read_(at, count, out.data());
    return out;
}

BinkMovie::BinkMovie(size_t size, Read read) : size_(size), read_(std::move(read)) {
    std::vector<uint8_t> file = part(0, std::min<size_t>(size_, 44));
    if (word(file, 0) != 0x694B4942) broken("it is not a BIKi");
    const uint32_t frames = word(file, 8), tracks = word(file, 40);
    width_ = static_cast<int>(word(file, 20)), height_ = static_cast<int>(word(file, 24));
    rate_ = static_cast<double>(word(file, 28)) / word(file, 32);
    if (width_ < 1 || height_ < 1 || width_ > 4096 || height_ > 4096 || !frames || frames > 1000000 || (tracks > 1 && tracks != kSurround) || !(rate_ > 0 && rate_ < 1000) || word(file, 36) & 0x120000)
        broken("a format that the game does not use");
    file = part(0, std::min<size_t>(size_, 44 + 12 * size_t{tracks} + 4 * (size_t{frames} + 1)));
    for (uint32_t track = 0; track < tracks; ++track) {  // três listas, com uma linha por faixa: o maior pacote, o formato e o número
        const uint32_t format = word(file, 44 + 4 * (tracks + track));
        const int rate = static_cast<int>(format & 0xFFFF), channels = format >> 29 & 1 ? 2 : 1;
        if (rate < 8000 || !(format >> 28 & 1) || (track && rate != audioRate_) || (tracks > 1 && channels != 1)) broken("a sound that the game does not use");
        audioRate_ = rate, channels_ = tracks > 1 ? 2 : channels;
        audio_.emplace_back(rate, channels);
    }
    waiting_.resize(audio_.size());
    const size_t at = 44 + 12 * size_t{tracks};
    for (uint32_t i = 0; i <= frames; ++i) offsets_.push_back(word(file, at + 4 * i) & ~1u);
    for (uint32_t i = 0; i < frames; ++i)
        if (offsets_[i] > offsets_[i + 1] || offsets_[i + 1] > size_) broken("the table of frames");
    for (size_t i = 0; i < 3; ++i) {
        Plane& plane = planes_[i];
        const int shift = i ? 1 : 0, block = i ? 16 : 8;
        plane.width = width_ >> shift, plane.height = height_ >> shift;
        plane.stride = (width_ + block - 1) / block * 8;
        plane.pixels.assign(static_cast<size_t>(plane.stride * ((height_ + block - 1) / block * 8)), i ? 128 : 16);
    }
    last_ = planes_;
}

void BinkMovie::rewind() {
    next_ = 0;
    for (BinkAudio& track : audio_) track.reset();
    for (auto& track : waiting_) track.clear();
}

// Seis faixas em duas, até onde todas já chegaram.
void BinkMovie::mix(std::vector<int16_t>& sound) {
    size_t ready = waiting_[0].size();
    for (const auto& track : waiting_) ready = std::min(ready, track.size());
    for (size_t i = 0; i < ready; ++i) {
        const float both = kLow * waiting_[4][i] + kCenter * waiting_[5][i];
        for (size_t side = 0; side < 2; ++side)
            sound.push_back(static_cast<int16_t>(std::lrint(std::clamp(kFront * waiting_[side][i] + kBack * waiting_[2 + side][i] + both, -32768.0f, 32767.0f))));
    }
    for (auto& track : waiting_) track.erase(track.begin(), track.begin() + static_cast<std::ptrdiff_t>(ready));
}

void BinkMovie::advance(std::vector<int16_t>& sound) {
    if (next_ >= frames()) return;
    const size_t first = offsets_[static_cast<size_t>(next_)];
    const std::vector<uint8_t> file = part(first, offsets_[static_cast<size_t>(next_) + 1] - first);
    size_t at = 0;
    const size_t end = file.size();
    if (audio_.size() > 1 && !next_) sound.resize(sound.size() + 2 * kSurroundDelay);
    ++next_;
    for (size_t track = 0; track < audio_.size(); ++track) {
        const size_t size = word(file, at);
        at += 4;
        if (size > end - std::min(end, at)) broken("sound larger than the frame");
        if (size > 4) audio_[track].decode(&file[at], size, audio_.size() > 1 ? waiting_[track] : sound);
        at += size;
    }
    if (audio_.size() > 1) mix(sound);
    if (at + 4 >= end) return;  // imagem repetida
    Bits bits(&file[at + 4], end - at - 4);
    std::swap(planes_, last_);
    for (const int which : {0, 2, 1}) {
        if (bits.ended()) planes_[static_cast<size_t>(which)] = last_[static_cast<size_t>(which)];
        else readPlane(bits, which);
    }
}

void BinkMovie::picture(uint32_t* out) const {
    const auto byte = [](int value) { return static_cast<uint32_t>(std::clamp(value >> 16, 0, 255)); };
    for (int y = 0; y < height_; ++y) {
        const auto row = [&](size_t i, int line) { return &planes_[i].pixels[static_cast<size_t>(std::min(line, std::max(0, planes_[i].height - 1)) * planes_[i].stride)]; };
        const uint8_t *const light = row(0, y), *const blue = row(1, y / 2), *const red = row(2, y / 2);
        for (int x = 0; x < width_; ++x) {
            const int l = (light[x] - 16) * 76309 + 0x8000, u = blue[x / 2] - 128, v = red[x / 2] - 128;
            *out++ = 0x80000000 | byte(l + 132201 * u) << 16 | byte(l - 25675 * u - 53279 * v) << 8 | byte(l + 104597 * v);
        }
    }
}

BinkAudio::BinkAudio(int rate, int channels) : channels_(channels) {
    static constexpr int kEdges[] = {100, 200, 300, 400, 510, 630, 770, 920, 1080, 1270, 1480, 1720, 2000, 2320, 2700, 3150, 3700, 4400, 5300, 6400, 7700, 9500, 12000, 15500, 24500};
    length_ = rate < 22050 ? 512 : rate < 44100 ? 1024 : 2048;
    root_ = 2.0f / std::sqrt(static_cast<float>(length_));
    const int half = (rate + 1) / 2;
    bands_.push_back(2);
    for (size_t i = 0; i < 24 && half > kEdges[i]; ++i) bands_.push_back(static_cast<int>(static_cast<int64_t>(kEdges[i]) * length_ / half) & ~1);
    bands_.push_back(length_);
    for (int i = 0; i < 2; ++i) samples_[i].resize(static_cast<size_t>(length_)), tail_[i].resize(static_cast<size_t>(length_ / 16));
    scratch_.resize(static_cast<size_t>(length_));
}

namespace {

// Transformada inversa do cosseno (DCT-III), pela divisão de Lee.
void cosine(float* values, float* spare, size_t size) {
    if (size == 1) return;
    static const std::vector<float> table = [] {  // 1 / (2 cos), para cada tamanho, em sequência
        std::vector<float> all(4096);
        for (size_t n = 2; n <= 2048; n *= 2)
            for (size_t i = 0; i < n / 2; ++i) all[n / 2 + i] = static_cast<float>(0.5 / std::cos((static_cast<double>(i) + 0.5) * 3.14159265358979323846 / static_cast<double>(n)));
        return all;
    }();
    const size_t half = size / 2;
    spare[0] = values[0], spare[half] = values[1];
    for (size_t i = 1; i < half; ++i) spare[i] = values[2 * i], spare[half + i] = values[2 * i - 1] + values[2 * i + 1];
    cosine(spare, values, half), cosine(spare + half, values + half, half);
    for (size_t i = 0; i < half; ++i) {
        const float a = spare[i], b = spare[half + i] * table[half + i];
        values[i] = a + b, values[size - 1 - i] = a - b;
    }
}

}  // namespace

void BinkAudio::block(Bits& bits) {
    static constexpr int kRuns[] = {2, 3, 4, 5, 6, 8, 9, 10, 11, 12, 13, 14, 15, 16, 32, 64};
    bits.skip(2);
    for (int channel = 0; channel < channels_; ++channel) {
        std::vector<float>& out = samples_[channel];
        for (size_t i = 0; i < 2; ++i) {
            const int power = static_cast<int>(bits.get(5));
            const float value = std::ldexp(static_cast<float>(bits.get(23)), power - 23) * root_;
            out[i] = bits.one() ? -value : value;
        }
        float scales[25];
        const size_t bands = bands_.size() - 1;
        for (size_t i = 0; i < bands; ++i) scales[i] = std::exp(static_cast<float>(std::min(bits.get(8), 95u)) * 0.15289164787221953823f) * root_;
        size_t band = 0;
        float scale = scales[0];
        for (int i = 2; i < length_;) {
            const int end = std::min(length_, i + 8 * (bits.one() ? kRuns[bits.get(4)] : 1)), size = static_cast<int>(bits.get(4));
            for (; i < end; ++i) {
                while (band < bands && bands_[band] <= i) scale = scales[band++];
                const float value = size ? static_cast<float>(bits.get(size)) * scale : 0;
                out[static_cast<size_t>(i)] = value != 0 && bits.one() ? -value : value;
            }
        }
        cosine(out.data(), scratch_.data(), static_cast<size_t>(length_));
    }
    const int overlap = length_ / 16, total = overlap * channels_;
    for (int channel = 0; channel < channels_; ++channel) {
        std::vector<float>&out = samples_[channel], &tail = tail_[channel];
        if (!first_)
            for (int i = 0, weight = channel; i < overlap; ++i, weight += channels_) {
                const size_t at = static_cast<size_t>(i);
                out[at] = (tail[at] * static_cast<float>(total - weight) + out[at] * static_cast<float>(weight)) / static_cast<float>(total);
            }
        std::copy(out.end() - overlap, out.end(), tail.begin());
    }
    first_ = false;
}

void BinkAudio::decode(const uint8_t* data, size_t size, std::vector<int16_t>& out) {
    Bits bits(data, size);
    bits.skip(32);  // o tamanho das amostras
    while (!bits.ended()) {
        block(bits);
        for (size_t i = 0; i < static_cast<size_t>(length_ - length_ / 16); ++i)
            for (int channel = 0; channel < channels_; ++channel)
                out.push_back(static_cast<int16_t>(std::lrint(std::clamp(samples_[channel][i], -32768.0f, 32767.0f))));
        bits.align32();
    }
}

}  // namespace jlh::video
