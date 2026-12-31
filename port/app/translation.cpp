#include "translation.hpp"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <vector>

#include "../graphics/gs_memory.hpp"

namespace jlh::app {
namespace {

[[noreturn]] void bad(const std::string& what) { throw std::runtime_error(what); }

// --- arquivo ---------------------------------------------------------------------------------

// As fontes do jogo só têm letras de 16 bits.
std::u16string fromUtf8(const std::string& text) {
    std::u16string out;
    for (size_t at = 0; at < text.size();) {
        const auto first = static_cast<uint8_t>(text[at++]);
        const int more = first < 0x80 ? 0 : first >> 5 == 6 ? 1 : first >> 4 == 14 ? 2 : 3;
        uint32_t code = more ? first & 0x3F >> more : first;
        if (more > 2 || text.size() - at < static_cast<size_t>(more)) bad("it is not UTF-8, or has a letter that the game does not take");
        for (int i = 0; i < more; ++i) {
            const auto next = static_cast<uint8_t>(text[at++]);
            if (next >> 6 != 2) bad("it is not UTF-8");
            code = code << 6 | (next & 0x3F);
        }
        out.push_back(static_cast<char16_t>(code));
    }
    return out;
}

std::string latin(const std::u16string& text) {
    std::string out;
    for (const char16_t letter : text) out.push_back(letter < 256 ? static_cast<char>(letter) : '?');
    return out;
}

std::map<std::string, std::string> g_ours;

// --- fontes ----------------------------------------------------------------------------------

struct Glyph { uint16_t code; int16_t left, right, top, bottom, rise, advance, kern; };
static_assert(sizeof(Glyph) == 16);

// Quanto branco e quanta cobertura. As letras são brancas com contorno preto.
struct Dot { int white = 0, cover = 0; };

struct Picture {
    int width = 0, height = 0;
    std::vector<Dot> dots;
    Picture(int w, int h) : width(w), height(h), dots(static_cast<size_t>(w) * h) {}
    Dot& at(int x, int y) { return dots[static_cast<size_t>(y) * width + x]; }
    Dot get(int x, int y) const { return x < 0 || y < 0 || x >= width || y >= height ? Dot{} : dots[static_cast<size_t>(y) * width + x]; }
};

// Letra pronta, letra simples e acento.
struct Recipe { char16_t letter, base, mark; };
constexpr Recipe kRecipes[] = {
    {u'À', u'A', u'`'}, {u'Á', u'A', u'´'}, {u'Â', u'A', u'^'}, {u'Ã', u'A', u'~'}, {u'Ä', u'A', u'¨'}, {u'Ç', u'C', u'¸'}, {u'È', u'E', u'`'}, {u'É', u'E', u'´'}, {u'Ê', u'E', u'^'},
    {u'Ë', u'E', u'¨'}, {u'Ì', u'I', u'`'}, {u'Í', u'I', u'´'}, {u'Î', u'I', u'^'}, {u'Ï', u'I', u'¨'}, {u'Ñ', u'N', u'~'}, {u'Ò', u'O', u'`'}, {u'Ó', u'O', u'´'}, {u'Ô', u'O', u'^'},
    {u'Õ', u'O', u'~'}, {u'Ö', u'O', u'¨'}, {u'Ù', u'U', u'`'}, {u'Ú', u'U', u'´'}, {u'Û', u'U', u'^'}, {u'Ü', u'U', u'¨'}, {u'ã', u'a', u'~'}, {u'ë', u'e', u'¨'}, {u'õ', u'o', u'~'}};
// De onde sai cada acento: a letra que o tem e a mesma sem ele. As maiúsculas usam o primeiro par que existir. O circunflexo do ê, na fonte pequena, parece um trema.
struct Source { char16_t mark, with, without; };
constexpr Source kSources[] = {{u'`', u'È', u'E'}, {u'´', u'É', u'E'}, {u'¨', u'Ä', u'A'}, {u'`', u'à', u'a'}, {u'´', u'á', u'a'}, {u'¨', u'ä', u'a'}, {u'^', u'â', u'a'}, {u'~', u'ñ', u'n'}, {u'¸', u'ç', u'c'}};

bool capital(char16_t letter) { return letter < u'a' || (letter >= 0xC0 && letter < 0xDF); }

class Font {
public:
    Font(Bytes& all, size_t at, size_t size) : all_(all), start_(at), size_(size) {
        const auto count = get<int16_t>(0);
        glyphsAt_ = get<uint32_t>(8);
        for (int i = 0; i < count; ++i) glyphs_.push_back(get<Glyph>(glyphsAt_ + sizeof(Glyph) * i));
        openTexture(get<uint32_t>(16));
        for (const Glyph& g : glyphs_)
            if (g.left < 0 || g.top < 0 || g.right > width_ || g.bottom > height_ || g.right < g.left || g.bottom < g.top) bad("unknown font");
    }

    std::u16string add(const std::u16string& wanted) {
        struct New { char16_t letter; Picture picture; int rise, advance; };
        std::vector<New> made;
        std::u16string missing;
        for (const char16_t letter : wanted) {
            if (letter <= u' ' || find(letter)) continue;
            const Recipe* const recipe = std::find_if(std::begin(kRecipes), std::end(kRecipes), [&](const Recipe& r) { return r.letter == letter; });
            int rise = 0, advance = 0;
            std::optional<Picture> picture = recipe == std::end(kRecipes) ? std::nullopt : compose(*recipe, rise, advance);
            if (picture) made.push_back({letter, std::move(*picture), rise, advance});
            else missing.push_back(letter);
        }
        if (made.empty()) return missing;
        // As letras acentuadas que a língua não usa dão o lugar delas, na lista e na imagem.
        std::vector<size_t> spare;
        for (size_t i = 0; i < glyphs_.size(); ++i)
            if (const char16_t code = glyphs_[i].code; ((code >= 0xC0 && code <= 0xFF) || code == u'œ') && wanted.find(code) == std::u16string::npos) spare.push_back(i);
        // `taken`: com um ponto de folga em volta, como as do disco; `covered`: só os pontos de cada letra, para quando a imagem não dá para isso.
        std::vector<bool> taken(static_cast<size_t>(width_) * height_), covered = taken;
        const auto take = [&](int left, int top, int right, int bottom) {
            for (int y = top; y < bottom; ++y)
                for (int x = left; x < right; ++x) covered[static_cast<size_t>(y) * width_ + x] = true;
            for (int y = std::max(0, top - 1); y < std::min(height_, bottom + 1); ++y)
                for (int x = std::max(0, left - 1); x < std::min(width_, right + 1); ++x) taken[static_cast<size_t>(y) * width_ + x] = true;
        };
        for (size_t i = 0; i < glyphs_.size(); ++i)
            if (const Glyph& g = glyphs_[i]; g.right > g.left && std::find(spare.begin(), spare.end(), i) == spare.end()) take(g.left, g.top, g.right, g.bottom);
        std::stable_sort(made.begin(), made.end(), [](const New& a, const New& b) { return a.picture.dots.size() > b.picture.dots.size(); });
        for (const New& one : made) {
            auto place = spare.empty() ? std::nullopt : room(taken, one.picture.width, one.picture.height);
            // A fonte pequena do disco de Xbox tem 4 linhas a menos que a do PS2: as últimas letras encostam nas vizinhas.
            if (!place && !spare.empty()) place = room(covered, one.picture.width, one.picture.height);
            if (!place) {
                missing.push_back(one.letter);
                continue;
            }
            const auto [x, y] = *place;
            take(x, y, x + one.picture.width, y + one.picture.height);
            for (int j = 0; j < one.picture.height; ++j)
                for (int i = 0; i < one.picture.width; ++i) all_[places_[static_cast<size_t>(y + j) * width_ + x + i]] = nearest(one.picture.get(i, j));
            Glyph& g = glyphs_[spare.back()];
            set<int16_t>(20 + 2 * g.code, -1, g.code < 256);
            g = {one.letter, static_cast<int16_t>(x), static_cast<int16_t>(x + one.picture.width), static_cast<int16_t>(y), static_cast<int16_t>(y + one.picture.height),
                 static_cast<int16_t>(one.rise), static_cast<int16_t>(one.advance), -1};
            set<int16_t>(20 + 2 * one.letter, static_cast<int16_t>(spare.back()), one.letter < 256);
            set(glyphsAt_ + sizeof(Glyph) * spare.back(), g);
            spare.pop_back();
        }
        // As que sobraram perderam o desenho: saem da lista, para não aparecerem pela metade.
        for (const size_t i : spare) {
            const Glyph& g = glyphs_[i];
            bool whole = true;
            for (int y = g.top; y < g.bottom; ++y)
                for (int x = g.left; x < g.right; ++x) whole &= !taken[static_cast<size_t>(y) * width_ + x];
            if (!whole) set<int16_t>(20 + 2 * g.code, -1, g.code < 256);
        }
        return missing;
    }

private:
    template <class T> T get(size_t at) const {
        T value;
        if (at > size_ || size_ - at < sizeof value) bad("the font ends too soon");
        std::memcpy(&value, all_.data() + start_ + at, sizeof value);
        return value;
    }
    template <class T> void set(size_t at, T value, bool really = true) {
        if (really) std::memcpy(all_.data() + start_ + at, &value, sizeof value);
    }

    // O pacote que envia a imagem: a paleta e os pontos, de 8 bits enviados como se fossem 32, com as linhas pares antes das ímpares (como em buttons.cpp).
    void openTexture(size_t texture) {
        width_ = get<uint16_t>(texture), height_ = get<uint16_t>(texture + 2);
        const auto after = [&](size_t at) {
            while (get<uint64_t>(at) != 0x53) at += 4;
            return at + 24;
        };
        const size_t palette = after(texture + get<uint32_t>(texture + 16)), texels = after(palette + 1024);
        // O tamanho do envio (TRXREG); no pacote convertido do disco de Xbox, ele vem um registro mais perto dos pontos.
        const size_t sent = get<uint64_t>(texels - 40) == 0x52 ? texels - 48 : texels - 64;
        const uint32_t w = get<uint32_t>(sent), h = get<uint32_t>(sent + 4), buffer = (w + 63) / 64;
        if (!width_ || !height_ || width_ > 256 || height_ > 256 || w * 2 < static_cast<uint32_t>(width_) || h * 2 < static_cast<uint32_t>(height_) || w > 128 || h > 128 ||
            texels + size_t{w} * h * 4 > size_) bad("unknown font");
        for (uint32_t i = 0; i < 256; ++i) {
            const auto color = get<uint32_t>(palette + ((i & ~0x18u) | (i & 8) << 1 | (i & 16) >> 1) * 4);
            const int cover = color >> 24, r = color & 255, g = color >> 8 & 255, b = color >> 16 & 255;
            colors_[i] = {r * cover / 255, cover};
            gray_[i] = std::max({r, g, b}) - std::min({r, g, b}) <= 8;  // as outras são dos botões, que ficam na mesma imagem
        }
        std::map<uint32_t, size_t> from;
        for (uint32_t y = 0; y < h; ++y)
            for (uint32_t x = 0; x < w; ++x) from[gs::Memory::address(gs::PSMCT32, 0, buffer, x, y)] = start_ + texels + (size_t{y} * w + x) * 4;
        for (int y = 0; y < height_; ++y)
            for (int x = 0; x < width_; ++x) {
                const uint32_t at = gs::Memory::address(gs::PSMT8, 0, buffer * 2, x, y / 2 + (y & 1) * ((height_ + 1) / 2));
                const auto found = from.find(at / 4);
                if (found == from.end()) bad("unknown font");
                places_.push_back(found->second + at % 4);
            }
    }

    const Glyph* find(char16_t letter) const {
        const auto found = std::find_if(glyphs_.begin(), glyphs_.end(), [&](const Glyph& g) { return g.code == letter; });
        return found == glyphs_.end() ? nullptr : &*found;
    }
    Picture picture(const Glyph& g) const {
        Picture out(g.right - g.left, g.bottom - g.top);
        for (int y = 0; y < out.height; ++y)
            for (int x = 0; x < out.width; ++x) out.at(x, y) = colors_[all_[places_[static_cast<size_t>(g.top + y) * width_ + g.left + x]]];
        return out;
    }
    uint8_t nearest(Dot dot) const {
        int best = 0, least = 1 << 30;
        for (int i = 0; i < 256; ++i) {
            const int white = colors_[i].white - dot.white, cover = colors_[i].cover - dot.cover, far = white * white + cover * cover;
            if (gray_[i] && far < least) best = i, least = far;
        }
        return static_cast<uint8_t>(best);
    }

    std::optional<Picture> compose(const Recipe& recipe, int& rise, int& advance) const {
        const Glyph* const base = find(recipe.base);
        const bool below = recipe.mark == u'¸';
        for (const Source& source : kSources) {
            const Glyph *const with = find(source.with), *const without = find(source.without);
            if (source.mark != recipe.mark || !base || !with || !without) continue;
            if (!capital(recipe.letter) && capital(source.with)) continue;
            const Picture letter = picture(*base), marked = picture(*with), bare = picture(*without);
            const int up = without->rise - with->rise, down = marked.height - up - bare.height;  // o que o acento põe em cima e embaixo
            // O acento: o que passa da letra e, onde encosta nela, só o que é mais branco do que ela era.
            Picture mark = marked;
            int first = mark.width, last = -1;
            for (int y = 0; y < mark.height; ++y)
                for (int x = 0; x < mark.width; ++x) {
                    const bool outside = below ? y >= up + bare.height : y < up, near = below ? y >= up + bare.height - 2 : y < up + 2;
                    Dot& dot = mark.at(x, y);
                    if (!outside && !(near && dot.white > bare.get(x, y - up).white + 24)) dot = {};
                    if (dot.white > 24) first = std::min(first, x), last = std::max(last, x);
                }
            if (last < 0) continue;
            // Sobre uma maiúscula, a altura é a das que o disco já tem com acento.
            const Glyph *const tall = find(u'É'), *const plain = find(u'E');
            const int over = below ? 0 : capital(recipe.letter) && tall && plain ? plain->rise - tall->rise : up;
            const int ink = last - first + 3, width = std::max(letter.width, ink);  // com o contorno
            Picture out(width, letter.height + over + (below ? down : 0));
            const int left = (width - letter.width) / 2, shiftX = (width - ink + 1) / 2 - (first - 1);
            const int shiftY = below ? letter.height - bare.height - up : over - up - (over > up ? 1 : 0);
            for (int y = 0; y < out.height; ++y)
                for (int x = 0; x < width; ++x) {
                    const Dot a = letter.get(x - left, y - over), b = mark.get(x - shiftX, y - shiftY);
                    out.at(x, y) = {std::max(a.white, b.white), std::max(a.cover, b.cover)};
                }
            rise = base->rise - over, advance = base->advance + width - letter.width;
            return out;
        }
        return std::nullopt;
    }

    // Um lugar livre. A linha é par, como a de todas as letras: o jogo desenha as pares e as ímpares em separado.
    std::optional<std::pair<int, int>> room(const std::vector<bool>& taken, int width, int height) const {
        for (int y = 0; y + height <= height_; y += 2)
            for (int x = 0; x + width <= width_; ++x) {
                bool free = true;
                for (int j = 0; free && j < height; ++j)
                    for (int i = 0; free && i < width; ++i) free = !taken[static_cast<size_t>(y + j) * width_ + x + i];
                if (free) return std::pair{x, y};
            }
        return std::nullopt;
    }

    Bytes& all_;
    size_t start_, size_, glyphsAt_ = 0;
    int width_ = 0, height_ = 0;
    std::vector<Glyph> glyphs_;
    std::vector<size_t> places_;  // de cada ponto da imagem, no pacote
    Dot colors_[256];
    bool gray_[256] = {};
};

}  // namespace

Translation readTranslation(const std::string& file) {
    Translation out;
    std::set<char16_t> letters;
    int number = 0;
    for (size_t at = file.starts_with("\xEF\xBB\xBF") ? 3 : 0; at < file.size();) {
        const size_t end = std::min(file.find('\n', at), file.size());
        std::string line = file.substr(at, end - at);
        at = end + 1, ++number;
        if (line.ends_with('\r')) line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        try {
            const size_t one = line.find('\t'), two = one == std::string::npos ? one : line.find('\t', one + 1);
            const bool isName = line.starts_with("language\t") || line.starts_with("idioma\t"), isLetters = line.starts_with("letters\t") || line.starts_with("letras\t");  // o segundo de cada: o nome de antes
            std::u16string text = fromUtf8(line.substr((isName || isLetters ? one : two) + 1));
            if (isName) out.name = text;
            else if (isLetters) {}
            else if (two == std::string::npos) bad("the table, the key or the text is missing");
            else {
                for (size_t next = 0; (next = text.find(u"\\n", next)) != std::u16string::npos;) text.replace(next, 2, u"\n");
                if (!out.texts.emplace(std::pair{line.substr(0, one), line.substr(one + 1, two - one - 1)}, text).second) bad("repeated key");
            }
            letters.insert(text.begin(), text.end());
        } catch (const std::runtime_error& wrong) {
            bad("line " + std::to_string(number) + ": " + wrong.what());
        }
    }
    if (out.name.empty()) bad("the language line is missing");
    out.letters.assign(letters.begin(), letters.end());
    return out;
}

void addLanguages(const std::filesystem::path& folder) {
    std::error_code error;
    std::vector<std::filesystem::path> files;
    for (std::filesystem::directory_iterator item(folder, error), end; !error && item != end; item.increment(error))
        if (item->path().extension() == ".txt") files.push_back(item->path());
    std::sort(files.begin(), files.end());
    for (const auto& file : files) {
        const std::u8string name = file.stem().u8string();
        const std::string setting(name.begin(), name.end());
        if (std::any_of(g_languages.begin(), g_languages.end(), [&](const Language& one) { return one.setting == setting; })) continue;
        std::string label = setting, line;
        std::ifstream in(file, std::ios::binary);
        while (std::getline(in, line))
            if (line.starts_with("language\t") || line.starts_with("idioma\t")) {
                if (line.ends_with('\r')) line.pop_back();
                try {
                    label = latin(fromUtf8(line.substr(line.find('\t') + 1)));
                } catch (const std::runtime_error&) {}  // quem escolher este idioma vê o erro
                break;
            }
        g_languages.push_back({setting, label, "", file});
    }
}

void useOurs(const Translation& translation) {
    g_ours.clear();
    for (const auto& [place, text] : translation.texts)
        if (place.first == "port") g_ours[place.second] = latin(text);
}

std::string ours(const std::string& english) {
    const auto found = g_ours.find(english);
    return found == g_ours.end() ? english : found->second;
}

Fonts fontsWithLetters(const Bytes& lump, std::u16string wanted) {
    wanted += u"éíóò";  // dos nomes nos créditos, que ficam como estão
    Fonts out{lump, {}};
    const auto word = [&](size_t at) {
        uint32_t value;
        if (at + 4 > lump.size()) bad("the package ends too soon");
        std::memcpy(&value, lump.data() + at, 4);
        return value;
    };
    for (uint32_t i = 0, count = word(0); i < count; ++i) {
        const uint32_t name = word(4 + 12 * i), at = word(8 + 12 * i), size = word(12 + 12 * i);
        const auto end = name < lump.size() ? std::find(lump.begin() + name, lump.end(), 0) : lump.end();
        if (end == lump.end() || at > lump.size() || size > lump.size() - at) bad("the package ends too soon");
        if (!std::string(lump.begin() + name, end).ends_with(".fnt")) continue;
        for (const char16_t letter : Font(out.lump, at, size).add(wanted))
            if (out.missing.find(letter) == std::u16string::npos) out.missing.push_back(letter);
    }
    return out;
}

namespace {

// Os botões debaixo da tela de poderes estão no filme (um SWF dentro do STATS.LMP): cada quadro da barra é uma combinação deles, com cada um no seu
// lugar. A barra é o filme de dentro que tem um quadro com este nome.
constexpr char kBarFrame[] = "swappointslotdone";

struct Placed {
    size_t at;  // o bit onde começa o deslocamento, na matriz
    int x, bits;  // em vigésimos de pixel do filme
};

uint32_t take(const Bytes& data, size_t& bit, int count) {
    uint32_t value = 0;
    for (; count--; ++bit) value = value << 1 | (data.at(bit / 8) >> (7 - bit % 8) & 1);
    return value;
}
int signedTake(const Bytes& data, size_t& bit, int count) {
    const int value = static_cast<int>(take(data, bit, count));
    return count && value >> (count - 1) ? value - (1 << count) : value;
}

// Chama `each(código, início, tamanho)` para cada marca do SWF entre `at` e `end`.
template <typename Each> void tags(const Bytes& data, size_t at, size_t end, Each each) {
    while (at + 2 <= end) {
        const unsigned head = data[at] | data[at + 1] << 8;
        size_t size = head & 63;
        at += 2;
        if (size == 63) {
            if (at + 4 > end) return;
            size = data[at] | data[at + 1] << 8 | data[at + 2] << 16 | static_cast<size_t>(data[at + 3]) << 24, at += 4;
        }
        if (!(head >> 6) || size > end - at) return;
        each(head >> 6, at, size);
        at += size;
    }
}

// O botão da direita (o desenho e a palavra) de cada combinação vai `by` pixels para a esquerda.
void moveLastButton(Bytes& data, size_t start, size_t end, int by) {
    std::map<unsigned, Placed> shown;  // por camada
    std::set<size_t> moved;
    tags(data, start, end, [&](unsigned code, size_t at, size_t) {
        if (code == 28) shown.erase(data[at] | data[at + 1] << 8);  // RemoveObject2
        if (code == 26) {  // PlaceObject2
            const unsigned flags = data[at], depth = data[at + 1] | data[at + 2] << 8;
            if (!(flags & 4)) return;
            size_t bit = 8 * (at + 3 + (flags & 2 ? 2 : 0));
            for (int part = 0; part < 2; ++part)  // escala e rotação
                if (take(data, bit, 1)) {
                    const int count = static_cast<int>(take(data, bit, 5));
                    bit += 2 * count;
                }
            const int count = static_cast<int>(take(data, bit, 5));
            const size_t here = bit;
            shown[depth] = {here, signedTake(data, bit, count), count};
        }
        if (code != 1 || shown.empty()) return;  // ShowFrame
        int right = INT32_MIN;
        for (const auto& [depth, one] : shown) right = std::max(right, one.x);
        std::vector<const Placed*> pair;
        for (const auto& [depth, one] : shown)
            if (one.x >= right - 25 * 20) pair.push_back(&one);  // o desenho fica uns 16 pixels antes da palavra
        const auto fits = [&](const Placed* one) { return one->x - 20 * by >= -(1 << (one->bits - 1)); };
        if (!std::all_of(pair.begin(), pair.end(), fits)) return;
        for (const Placed* const one : pair) {
            if (!moved.insert(one->at).second) continue;
            const uint32_t value = static_cast<uint32_t>(one->x - 20 * by);
            for (int i = 0; i < one->bits; ++i) {
                const size_t bit = one->at + i;
                const uint8_t mask = static_cast<uint8_t>(0x80 >> bit % 8);
                data[bit / 8] = static_cast<uint8_t>(value >> (one->bits - 1 - i) & 1 ? data[bit / 8] | mask : data[bit / 8] & ~mask);
            }
        }
    });
}

void moveLastButtons(Bytes& lump, int by) {
    constexpr uint8_t kSwf[] = {'F', 'W', 'S', 4};
    for (auto found = lump.begin(); (found = std::search(found, lump.end(), std::begin(kSwf), std::end(kSwf))) != lump.end(); ++found) {
        const size_t file = static_cast<size_t>(found - lump.begin());
        if (lump.size() - file < 32) return;
        const size_t length = lump[file + 4] | lump[file + 5] << 8 | lump[file + 6] << 16 | static_cast<size_t>(lump[file + 7]) << 24;
        const size_t rect = (5 + 4 * (lump[file + 8] >> 3) + 7) / 8;  // o tamanho da tela
        tags(lump, file + 8 + rect + 4, std::min(lump.size(), file + length), [&](unsigned code, size_t at, size_t size) {
            if (code != 39 || size < 4) return;  // DefineSprite
            bool bar = false;
            tags(lump, at + 4, at + size, [&](unsigned inner, size_t name, size_t bytes) {
                bar |= inner == 43 && bytes >= sizeof kBarFrame && !std::memcmp(lump.data() + name, kBarFrame, sizeof kBarFrame);
            });
            if (bar) moveLastButton(lump, at + 4, at + size, by);
        });
    }
}

}  // namespace

Bytes lumpWithMovieWords(Bytes lump, const Translation& words) {
    // A instrução que põe o texto na pilha: o código, o tamanho, o tipo (texto), o texto e o zero.
    const auto change = [&](const char* key, const std::string& before, size_t skip) {
        const auto word = words.texts.find({"uistrings", key});
        if (word == words.texts.end()) return;
        const std::string text = latin(word->second);
        if (text.size() != before.size() - skip) return;
        std::string push = {'\x96', static_cast<char>(before.size() + 2), 0, 0};
        push += before + '\0';
        const auto same = [](uint8_t a, char b) { return a == static_cast<uint8_t>(b); };
        for (auto at = lump.begin(); (at = std::search(at, lump.end(), push.begin(), push.end(), same)) != lump.end();) at = std::copy(text.begin(), text.end(), at + 4 + skip);
    };
    change("gs206", "rank ", 0);
    change("gs204", " points", 1);  // depois de gastar um ponto, o filme escreve a contagem sozinho
    // O último botão da barra ("Done" no de lá) tem o lugar contado para a palavra em inglês: com uma mais longa, passaria da ponta.
    if (const auto done = words.texts.find({"uistrings", "gs10"}); done != words.texts.end() && done->second.size() > 4) moveLastButtons(lump, 10);
    return lump;
}

}  // namespace jlh::app
