// O que psp.cpp e xbox.cpp usam para gravar arquivos no formato do PS2. Tudo lança std::runtime_error se a entrada não é a esperada.
#pragma once

#include <array>
#include <cstdint>
#include <cstring>
#include <functional>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace jlh::app::ps2 {

using Bytes = std::vector<uint8_t>;
using Files = std::vector<std::pair<std::string, Bytes>>;

[[noreturn]] inline void bad(const std::string& what) { throw std::runtime_error(what); }

template <class T> T get(const Bytes& from, size_t at) {
    T value;
    if (at > from.size() || from.size() - at < sizeof value) bad("the file ends too soon");
    std::memcpy(&value, from.data() + at, sizeof value);
    return value;
}
template <class T> void set(Bytes& to, size_t at, T value) {
    if (at > to.size() || to.size() - at < sizeof value) bad("the file ends too soon");
    std::memcpy(to.data() + at, &value, sizeof value);
}
template <class T> void put(Bytes& to, T value) {
    const auto* const bytes = reinterpret_cast<const uint8_t*>(&value);
    to.insert(to.end(), bytes, bytes + sizeof value);
}
inline void align(Bytes& to, size_t unit) { to.resize((to.size() + unit - 1) / unit * unit); }
inline void append(Bytes& to, const Bytes& more) { to.insert(to.end(), more.begin(), more.end()); }

inline void gifTag(Bytes& to, uint64_t count, uint64_t kind, uint64_t registers) { put(to, count | 0x8000 | kind << 58 | registers << 60), put<uint64_t>(to, kind ? 0 : 0xE); }
inline void gsWrite(Bytes& to, uint64_t reg, uint64_t value) { put(to, value), put(to, reg); }

Files unpackLump(const Bytes& lump);  // .LMP
Bytes packLump(const Files& files);
Files unpackLevel(const Bytes& in);   // .GOB
Bytes packLevel(const Files& files);

struct Size { int w, h; };
using Weights = std::vector<std::pair<int, int>>;  // osso e peso, do mais forte ao mais fraco; somam 255
Weights normalized(const Weights& raw);
struct Vertex {
    std::array<int16_t, 3> position;
    std::array<int8_t, 3> normal;
    Weights bones;
    auto operator<=>(const Vertex&) const = default;
};
struct Slot {
    Vertex vertex;
    std::array<int16_t, 2> uv;
    bool skipped;
};
using Strip = std::vector<Slot>;

struct Ball {  // uma esfera da sombra
    std::array<int16_t, 3> position;
    int bone, radius;  // o osso, vezes quatro
};
using Shadow = std::vector<std::pair<int, std::vector<Ball>>>;           // cada grupo só vale com a parte do modelo ligada; -1: sempre
std::vector<Ball> balls(const Bytes& in, size_t at, size_t count);       // como o PSP e o Xbox guardam
void putShadow(Bytes& out, const Shadow& groups);                        // no fim do cabeçalho de um modelo
// .vif; `shines`: a parte tem reflexo; `cape`: um bloco por tira
Bytes model(Bytes header, const std::function<std::vector<Strip>(size_t part)>& strips, const std::function<bool(size_t part)>& shines, bool cape);

using Images = std::map<uint32_t, std::vector<Size>>;  // o tamanho das imagens de cada célula do mapa
Bytes levelTextures(const Bytes& in, Images& images, uint8_t (*alpha)(uint8_t));  // NOME.TEX; `alpha`: a transparência de 0 a 255 na de 0 a 128

struct Shapes {  // de onde world tira as malhas
    std::function<std::vector<Strip>(uint32_t start, Size size)> strips;
    std::function<std::vector<std::pair<size_t, size_t>>(uint32_t start)> places;  // o que cada uma ocupa no arquivo; o primeiro pedaço começa em `start`
    bool rough;                                                                    // os cantos vêm sem a parte quebrada
    std::function<Bytes(const Bytes&)> picture;                                    // o mapa pequeno
};
Bytes world(const Bytes& in, const Images& images, const Shapes& shapes);  // .world

}  // namespace jlh::app::ps2
