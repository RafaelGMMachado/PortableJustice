#include "buttons.hpp"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <cwchar>
#include <map>
#include <string>
#include <vector>

#include "console.hpp"
#include "../graphics/gs_memory.hpp"

namespace jlh::app {
namespace {

using input::Target;

constexpr int kFirst = 0x5B, kIcons = 14, kFine = 8;  // kFine: pontos do desenho grande por ponto da fonte
// Na ordem da fonte.
constexpr Target kTargets[kIcons] = {Target::Circle, Target::Triangle, Target::Square, Target::Cross, Target::Left, Target::Right, Target::Up,
                                     Target::Down, Target::L1, Target::L2, Target::L3, Target::R1, Target::R2, Target::R3};
constexpr uint16_t kCodes[kIcons] = {123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 136, 133, 134, 135};

struct Glyph { uint16_t code; int16_t left, right, top, bottom, rise, advance, kern; };
struct Font {
    int16_t count;
    uint8_t unused[6];
    const Glyph* glyphs;
    const void* kerns;
    const uint8_t* texture;
};
static_assert(sizeof(Font) == 20 && sizeof(Glyph) == 16);

struct Color {
    float r = 0, g = 0, b = 0, a = 0;
};

struct Label {
    std::wstring text;  // vazio: fica o desenho original
    uint32_t color = 0xE8E8E8;
    bool round = false;
};

// Onde há um botão numa imagem.
struct Cell {
    Target target;
    int left, top, right, bottom;
    bool beside = false;  // encosta em outro: sempre redondo, e só o que está dentro do círculo muda
};

// Uma imagem na memória do jogo, com o que ela tinha antes.
struct Sheet {
    int width = 0, height = 0;
    const uint8_t* texture = nullptr;
    uint8_t *data = nullptr, *palette = nullptr, *texels = nullptr;
    std::vector<uint8_t> oldPalette, oldTexels, newPalette, newTexels;
    std::vector<uint32_t> places;  // de cada ponto da imagem, em `texels`
    std::vector<Cell> cells;
    ButtonStyle style = ButtonStyle::ps2;
    enum Side { hero, menus, words } side = hero;  // de quem são as teclas; `words`: dos menus quando há um aberto
    bool byMenus = false;
    int revision = 0;
    bool xbox = false;  // convertida do disco de Xbox (xbox.cpp)
};
int g_revision;
std::map<const uint8_t*, Sheet> g_sheets;

// Os dados que vêm depois do próximo "envie" (TRXDIR e a etiqueta da imagem).
uint8_t* imageAfter(uint8_t* from, size_t reach) {
    static constexpr uint8_t kSend[8] = {0x53};
    for (size_t at = 0; at + 24 <= reach; at += 4)
        if (!std::memcmp(from + at, kSend, 8)) return from + at + 24;
    return nullptr;
}

// Os pacotes que enviam a paleta e os pontos. O jogo já trocou a distância por um endereço (FUN_001aed90).
uint8_t* dataOf(const uint8_t* texture) {
    uint32_t place;
    std::memcpy(&place, texture + 16, 4);
    return ((place >= 0x00100000 && place < 0x01FF0000) || isReserve(place)) && place % 4 == 0 ? reinterpret_cast<uint8_t*>(place) : nullptr;
}

// Uma imagem de 256 cores, com a largura e a altura em +0 e +2. `fields`: as linhas pares vêm antes das ímpares.
bool openSheet(const uint8_t* texture, bool fields, Sheet& sheet) {
    uint16_t size[2];
    std::memcpy(size, texture, 4);
    sheet.width = size[0], sheet.height = size[1];
    if (!sheet.width || !sheet.height || sheet.width > 256 || sheet.height > 256) return false;
    sheet.texture = texture, sheet.data = dataOf(texture);
    sheet.palette = sheet.data ? imageAfter(sheet.data, 1024) : nullptr;
    sheet.texels = sheet.palette ? imageAfter(sheet.palette + 1024, 1024) : nullptr;
    if (!sheet.texels) return false;
    // O jogo envia os 8 bits como se fossem 32, com metade da largura e da altura; o tamanho do envio está no pacote (TRXREG).
    uint32_t sent[3];
    std::memcpy(sent, sheet.texels - 48, 12);
    sheet.xbox = sent[2] == 0x52;  // no pacote convertido do disco de Xbox (xbox.cpp), ele vem um registro mais perto dos pontos
    if (!sheet.xbox) std::memcpy(sent, sheet.texels - 64, 12);
    if (sent[2] != 0x52 || sent[0] * 2 < size[0] || sent[1] * 2 < size[1] || sent[0] > 128 || sent[1] > 128) return false;
    const uint32_t buffer = (sent[0] + 63) / 64;
    const size_t count = static_cast<size_t>(sent[0]) * sent[1] * 4;
    sheet.oldPalette.assign(sheet.palette, sheet.palette + 1024);
    sheet.oldTexels.assign(sheet.texels, sheet.texels + count);
    sheet.newPalette = sheet.oldPalette, sheet.newTexels = sheet.oldTexels;
    std::map<uint32_t, uint32_t> from;
    for (uint32_t y = 0; y < sent[1]; ++y)
        for (uint32_t x = 0; x < sent[0]; ++x) from[gs::Memory::address(gs::PSMCT32, 0, buffer, x, y)] = (y * sent[0] + x) * 4;
    sheet.places.resize(static_cast<size_t>(sheet.width) * sheet.height, ~0u);
    for (int y = 0; y < sheet.height; ++y)
        for (int x = 0; x < sheet.width; ++x) {
            const int row = fields ? y / 2 + (y & 1) * ((sheet.height + 1) / 2) : y;
            const uint32_t at = gs::Memory::address(gs::PSMT8, 0, buffer * 2, x, row);
            if (const auto found = from.find(at / 4); found != from.end()) sheet.places[y * sheet.width + x] = found->second + at % 4;
        }
    return true;
}

// Desenha em preto e branco num quadro kFine vezes maior e devolve quanto de cada ponto ficou coberto.
class Drawing {
public:
    Drawing(int width, int height) : width_(width), height_(height), dc_(CreateCompatibleDC(nullptr)) {
        BITMAPINFO info = {};
        info.bmiHeader = {sizeof info.bmiHeader, width * kFine, -height * kFine, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
        bitmap_ = CreateDIBSection(dc_, &info, DIB_RGB_COLORS, reinterpret_cast<void**>(&dots_), nullptr, 0);
        before_ = SelectObject(dc_, bitmap_);
        SelectObject(dc_, GetStockObject(WHITE_BRUSH)), SelectObject(dc_, GetStockObject(NULL_PEN));
        SetTextColor(dc_, RGB(255, 255, 255)), SetBkMode(dc_, TRANSPARENT);
    }
    ~Drawing() { SelectObject(dc_, before_), DeleteObject(bitmap_), DeleteDC(dc_); }
    Drawing(const Drawing&) = delete;

    std::vector<float> shape(bool round, float margin) {
        clear();
        const int in = static_cast<int>(margin * kFine), right = width_ * kFine - in + 1, bottom = height_ * kFine - in + 1;
        round ? Ellipse(dc_, in, in, right, bottom) : RoundRect(dc_, in, in, right, bottom, 7 * kFine - in, 7 * kFine - in);
        return covered();
    }
    // Os quatro do PlayStation: na Arial eles faltam ou somem neste tamanho.
    std::vector<float> symbol(wchar_t what) {
        clear();
        const int x = width_ * kFine / 2, y = height_ * kFine / 2, size = std::min(x, y), r = size * 45 / 100;
        const HPEN pen = CreatePen(PS_SOLID, size / 5, RGB(255, 255, 255));
        const HGDIOBJ oldPen = SelectObject(dc_, pen), oldBrush = SelectObject(dc_, GetStockObject(NULL_BRUSH));
        const POINT triangle[] = {{x, y - r * 11 / 10}, {x + r * 11 / 10, y + r * 8 / 10}, {x - r * 11 / 10, y + r * 8 / 10}};
        switch (what) {
            case L'\u00D7': MoveToEx(dc_, x - r, y - r, nullptr), LineTo(dc_, x + r, y + r), MoveToEx(dc_, x + r, y - r, nullptr), LineTo(dc_, x - r, y + r); break;
            case L'\u25CB': Ellipse(dc_, x - r - 2, y - r - 2, x + r + 3, y + r + 3); break;
            case L'\u25A1': Rectangle(dc_, x - r, y - r, x + r + 1, y + r + 1); break;
            default: Polygon(dc_, triangle, 3); break;
        }
        SelectObject(dc_, oldPen), SelectObject(dc_, oldBrush), DeleteObject(pen);
        return covered();
    }
    // No meio, do maior tamanho que couber.
    std::vector<float> text(const std::wstring& what, float share) {
        if (what.size() == 1 && std::wcschr(L"\u00D7\u25CB\u25A1\u25B3", what[0])) return symbol(what[0]);
        for (int size = height_ * kFine * 3 / 4;; size = size * 9 / 10) {
            const HFONT font = CreateFontW(-size, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, NONANTIALIASED_QUALITY, 0, L"Arial");
            const HGDIOBJ old = SelectObject(dc_, font);
            RECT ink = {};
            const auto write = [&](int x, int y) {
                clear();
                TextOutW(dc_, x, y, what.c_str(), static_cast<int>(what.size()));
                GdiFlush();
            };
            write(kFine, 0);
            ink = {width_ * kFine, height_ * kFine, 0, 0};
            for (int y = 0; y < height_ * kFine; ++y)
                for (int x = 0; x < width_ * kFine; ++x)
                    if (dots_[y * width_ * kFine + x] & 0xFF)
                        ink = {std::min<LONG>(ink.left, x), std::min<LONG>(ink.top, y), std::max<LONG>(ink.right, x + 1), std::max<LONG>(ink.bottom, y + 1)};
            const bool fits = ink.right < width_ * kFine && ink.right - ink.left <= width_ * kFine * share && ink.bottom - ink.top <= height_ * kFine * 0.55f;
            if (fits || size < 2 * kFine) write(kFine + (width_ * kFine - ink.left - ink.right) / 2, (height_ * kFine - ink.top - ink.bottom) / 2);
            SelectObject(dc_, old), DeleteObject(font);
            if (fits || size < 2 * kFine) return covered();
        }
    }

private:
    void clear() { GdiFlush(), std::memset(dots_, 0, static_cast<size_t>(width_) * height_ * kFine * kFine * 4); }
    std::vector<float> covered() const {
        GdiFlush();
        std::vector<float> result(static_cast<size_t>(width_) * height_);
        for (int y = 0; y < height_ * kFine; ++y)
            for (int x = 0; x < width_ * kFine; ++x) result[y / kFine * width_ + x / kFine] += (dots_[y * width_ * kFine + x] & 0xFF) ? 1.0f / (kFine * kFine) : 0;
        return result;
    }
    int width_, height_;
    HDC dc_;
    HBITMAP bitmap_;
    HGDIOBJ before_;
    uint32_t* dots_ = nullptr;
};

std::vector<Color> draw(const Label& label, int width, int height, float margin) {
    Drawing drawing(width, height);
    const std::vector<float> edge = drawing.shape(label.round, margin), face = drawing.shape(label.round, margin + 1.25f), text = drawing.text(label.text, label.round ? 0.6f : 0.75f);
    std::vector<Color> result(edge.size());
    for (size_t i = 0; i < result.size(); ++i) {
        const auto mix = [&](int shift) {
            const float line = 0x78, inside = 0x1E, ink = static_cast<float>(label.color >> shift & 255);
            const float under = line + (inside - line) * face[i];
            return under + (ink - under) * text[i];
        };
        if (edge[i] > 0) result[i] = {mix(16), mix(8), mix(0), edge[i] * 128};
    }
    return result;
}

std::wstring keyName(int key) {
    if ((key >= 'A' && key <= 'Z') || (key >= '0' && key <= '9')) return std::wstring(1, static_cast<wchar_t>(key));
    if (key >= VK_NUMPAD0 && key <= VK_NUMPAD9) return std::wstring(1, static_cast<wchar_t>(L'0' + key - VK_NUMPAD0));
    if (key >= VK_F1 && key <= VK_F12) return L"F" + std::to_wstring(key - VK_F1 + 1);
    switch (key) {
        case VK_LEFT: return L"\u2190";
        case VK_UP: return L"\u2191";
        case VK_RIGHT: return L"\u2192";
        case VK_DOWN: return L"\u2193";
        case VK_SPACE: return L"Esp";
        case VK_RETURN: return L"Ent";
        case VK_ESCAPE: return L"Esc";
        case VK_TAB: return L"Tab";
        case VK_BACK: return L"Bks";
        case VK_LSHIFT: case VK_RSHIFT: return L"Shf";
        case VK_LCONTROL: case VK_RCONTROL: return L"Ctl";
        case VK_LMENU: case VK_RMENU: return L"Alt";
        case VK_INSERT: return L"Ins";
        case VK_DELETE: return L"Del";
        case VK_HOME: return L"Hom";
        case VK_END: return L"End";
        case VK_PRIOR: return L"PgU";
        case VK_NEXT: return L"PgD";
        default: return {};
    }
}

// `xbox`: o desenho do jogo é o dos botões de Xbox, então os de PlayStation também são feitos aqui.
Label labelOf(Target target, ButtonStyle style, const input::PadConfig& config, bool xbox) {
    if (style == ButtonStyle::keys) {
        static constexpr std::pair<Target, int> kArrows[] = {{Target::Left, VK_LEFT}, {Target::Right, VK_RIGHT}, {Target::Up, VK_UP}, {Target::Down, VK_DOWN}};
        for (const auto& key : config.keys) {
            if (key.target != target) continue;
            for (const auto& [side, arrow] : kArrows)
                if (side == target && arrow == key.vk) return {};  // o desenho do jogo já é uma seta
            return {keyName(key.vk)};
        }
        return {};
    }
    if (style == ButtonStyle::playstation || style == ButtonStyle::ps2) {  // o desenho do jogo já é o do botão que está no lugar de sempre
        static const struct { uint32_t mask; Target usual; Label label; } kSony[] = {
            {0x1000, Target::Cross, {L"\u00D7", 0x8FA8F0, true}}, {0x2000, Target::Circle, {L"\u25CB", 0xF06060, true}},
            {0x4000, Target::Square, {L"\u25A1", 0xF08CC8, true}}, {0x8000, Target::Triangle, {L"\u25B3", 0x50D0A0, true}},
            {0x0100, Target::L1, {L"L1"}}, {0x0200, Target::R1, {L"R1"}}, {0x0040, Target::L3, {L"L3", 0xE8E8E8, true}}, {0x0080, Target::R3, {L"R3", 0xE8E8E8, true}},
            {0x0010, Target::Start, {L"Op"}}, {0x0020, Target::Select, {L"Sh"}}, {0x10000, Target::L2, {L"L2"}}, {0x20000, Target::R2, {L"R2"}}};
        if (style == ButtonStyle::ps2) {
            for (const auto& known : kSony)
                if (xbox && known.usual == target) return known.label;
            return {};
        }
        uint32_t place = target == config.left_trigger ? 0x10000 : target == config.right_trigger ? 0x20000 : 0;
        for (const auto& button : config.xinput_buttons)
            if (!place && button.target == target) place = button.mask;
        for (const auto& known : kSony)
            if (known.mask == place) return known.usual == target && !xbox ? Label{} : known.label;
        return {};
    }
    if (target == config.left_trigger) return {L"LT"};
    if (target == config.right_trigger) return {L"RT"};
    for (const auto& button : config.xinput_buttons) {
        if (button.target != target) continue;
        switch (button.mask) {  // XINPUT_GAMEPAD_*
            case 0x1000: return {L"A", 0x5FD04A, true};
            case 0x2000: return {L"B", 0xF0503C, true};
            case 0x4000: return {L"X", 0x4A9CF0, true};
            case 0x8000: return {L"Y", 0xF5C230, true};
            case 0x0100: return {L"LB"};
            case 0x0200: return {L"RB"};
            case 0x0040: return {L"LS", 0xE8E8E8, true};
            case 0x0080: return {L"RS", 0xE8E8E8, true};
            case 0x0010: return {L"St"};
            case 0x0020: return {L"Bk"};
            default: return {};
        }
    }
    return {};
}

// A entrada `i` da paleta, na ordem em que o GS a guarda.
size_t entry(uint32_t i) { return ((i & ~0x18u) | (i & 8) << 1 | (i & 16) >> 1) * 4; }

void apply(Sheet& sheet, ButtonStyle style, const input::PadConfig& config) {
    std::vector<uint8_t> palette = sheet.oldPalette, texels = sheet.oldTexels;
    struct Dot { uint32_t place; Color color; };
    std::vector<Dot> dots;
    std::vector<bool> replaced(texels.size());
    for (const Cell& cell : sheet.cells) {
        Label label = labelOf(cell.target, style, config, sheet.xbox && sheet.side != Sheet::menus);  // nos menus o disco de Xbox tem os de PlayStation
        if (label.text.empty() || cell.left < 0 || cell.top < 0 || cell.right > sheet.width || cell.bottom > sheet.height || cell.right <= cell.left || cell.bottom <= cell.top) continue;
        label.round |= cell.beside;
        const std::vector<Color> icon = draw(label, cell.right - cell.left, cell.bottom - cell.top, cell.beside ? 0 : 0.5f);
        for (int y = cell.top, i = 0; y < cell.bottom; ++y)
            for (int x = cell.left; x < cell.right; ++x, ++i) {
                const uint32_t place = sheet.places[y * sheet.width + x];
                if (place == ~0u || (cell.beside && !(icon[i].a > 0))) continue;
                dots.push_back({place, icon[i]}), replaced[place] = true;
            }
    }
    // Cores que nada do que fica usa.
    bool used[256] = {};
    for (size_t i = 0; i < texels.size(); ++i)
        if (!replaced[i]) used[texels[i]] = true;
    std::vector<uint8_t> free;
    for (int i = 0; i < 256; ++i)
        if (!used[i]) free.push_back(static_cast<uint8_t>(i));
    // Junta as cores parecidas até caberem.
    struct Mean { Color sum; int count = 0; uint8_t index = 0; };
    std::map<uint32_t, Mean> means;
    float step = 4;
    const auto keyOf = [&](const Color& c) {
        const auto part = [&](float v) { return static_cast<uint32_t>(std::lround(v / step)); };
        return part(c.r) | part(c.g) << 8 | part(c.b) << 16 | part(c.a) << 24;
    };
    for (;; step *= 1.25f) {
        means.clear();
        for (const auto& [place, c] : dots) {
            Mean& m = means[keyOf(c)];
            m.sum.r += c.r, m.sum.g += c.g, m.sum.b += c.b, m.sum.a += c.a, ++m.count;
        }
        if (means.size() <= free.size()) break;
        if (step > 256) return;
    }
    size_t next = 0;
    for (auto& [key, m] : means) {
        m.index = free[next++];
        const float parts[4] = {m.sum.r, m.sum.g, m.sum.b, m.sum.a};
        for (int k = 0; k < 4; ++k) palette[entry(m.index) + k] = static_cast<uint8_t>(std::lround(parts[k] / static_cast<float>(m.count)));
    }
    for (const auto& [place, c] : dots) texels[place] = means[keyOf(c)].index;
    std::memcpy(sheet.palette, palette.data(), palette.size());
    std::memcpy(sheet.texels, texels.data(), texels.size());
    sheet.newPalette = std::move(palette), sheet.newTexels = std::move(texels);
    sheet.style = style;
}


// O jogo está com a imagem que ficou aqui? Ele pode ter soltado a memória ou carregado outra no lugar.
bool same(const Sheet& sheet, bool all) {
    return dataOf(sheet.texture) == sheet.data && !std::memcmp(sheet.palette, sheet.newPalette.data(), sheet.newPalette.size()) && (!all || !std::memcmp(sheet.texels, sheet.newTexels.data(), sheet.newTexels.size()));
}

void add(const uint8_t* texture, bool fields, Sheet::Side side, std::vector<Cell> cells) {
    if (const auto found = g_sheets.find(texture); found != g_sheets.end()) {
        if (same(found->second, false)) return;
        g_sheets.erase(found);
    }
    Sheet sheet;
    if (!openSheet(texture, fields, sheet)) return;
    sheet.cells = std::move(cells), sheet.side = side;
    if (sheet.xbox) sheet.revision = -1;
    g_sheets.emplace(texture, std::move(sheet));
}

void addFonts() {
    for (const uint32_t place : {0x003F7580u, 0x003F7584u, 0x003F7588u, 0x003F7378u}) {  // grande, média, pequena e a dos avisos
        const Font* const font = at<const Font*>(place);
        if (!font || font->count < kFirst + kIcons) continue;
        std::vector<Cell> cells;
        for (int i = 0; i < kIcons; ++i)
            if (const Glyph& g = font->glyphs[kFirst + i]; g.code == kCodes[i]) cells.push_back({kTargets[i], g.left, g.top, g.right, g.bottom});
        if (cells.size() == kIcons) add(font->texture, true, Sheet::words, std::move(cells));
    }
}

// A roda dos poderes, que aparece com L1: as duas imagens de buttonas.lmp.
void addWheel() {
    const auto sized = [](const uint8_t* texture, uint16_t width, uint16_t height) {
        uint16_t size[2] = {};
        if (texture) std::memcpy(size, texture, 4);
        return size[0] == width && size[1] == height;
    };
    if (const uint8_t* const wheel = at<const uint8_t*>(0x003F793C); sized(wheel, 137, 136))
        add(wheel, true, Sheet::hero, {{Target::Triangle, 58, 39, 79, 61, true}, {Target::Square, 41, 58, 62, 79, true}, {Target::Circle, 75, 58, 96, 79, true}, {Target::Cross, 58, 75, 79, 96, true}});
    if (const uint8_t* const fifth = at<const uint8_t*>(0x003F7940); sized(fifth, 72, 44)) add(fifth, true, Sheet::hero, {{Target::R1, 5, 18, 33, 39}});
}

// O resumo de uma imagem de 32x32 de um menu: da paleta e dos pontos.
uint64_t digestOf(const uint8_t* palette, const uint8_t* texels) {
    uint64_t digest = 0xCBF29CE484222325ull;
    for (const uint8_t* part : {palette, texels})
        for (int i = 0; i < 1024; i += 4) {
            uint32_t word;
            std::memcpy(&word, part + i, 4);
            digest = (digest ^ word) * 0x100000001B3ull, digest ^= digest >> 31;
        }
    return digest;
}

// Os pontos de uma imagem de 32x32 do disco de Xbox na ordem das linhas, que é a dos resumos dela abaixo: o envio é de 16x16 pontos de 32 bits.
void inLines(const uint8_t* texels, uint8_t* out) {
    static const auto places = [] {
        std::map<uint32_t, int> from;
        for (int y = 0; y < 16; ++y)
            for (int x = 0; x < 16; ++x) from[gs::Memory::address(gs::PSMCT32, 0, 1, x, y)] = (y * 16 + x) * 4;
        std::vector<int> made;
        for (int y = 0; y < 32; ++y)
            for (int x = 0; x < 32; ++x) {
                const uint32_t at = gs::Memory::address(gs::PSMT8, 0, 2, x, y);
                made.push_back(from.at(at / 4) + static_cast<int>(at % 4));
            }
        return made;
    }();
    for (int i = 0; i < 1024; ++i) out[i] = texels[places[i]];
}

// Os menus são filmes Flash, cada um com as suas imagens. Os botões são reconhecidos entre as que o último quadro usou.
void addMenus() {
    static constexpr struct { uint64_t digest; Target target; } kKnown[] = {
        {0xDAD5D7E0532D1858ull, Target::Cross},    {0x58EDB2402CDA79FEull, Target::Cross},    {0x225B711187D599E2ull, Target::Square}, {0x69BBB8945B5E333Dull, Target::Square},
        {0x2FB1CC29D2A05CE1ull, Target::Triangle}, {0xC0E1C55A0FD33B9Bull, Target::Triangle}, {0xCB30FCEB1455FF27ull, Target::Circle}, {0x16D804855E7DD95Dull, Target::Circle},
        // Os mesmos, convertidos do disco de Xbox.
        {0x59892F76C574E333ull, Target::Cross},    {0x792CE8E99A5E8C16ull, Target::Cross},    {0xAB7D15F31D378F08ull, Target::Square}, {0x54520BDD24E43936ull, Target::Square},
        {0xEC9EAB302FB1D9C1ull, Target::Triangle}, {0x1250279C777B7156ull, Target::Triangle}, {0x5CCD303F79912873ull, Target::Circle}, {0x783A1FDA508E3E2Aull, Target::Circle}};
    struct Node { uint32_t packet, flags, texture, next; };  // da lista de desenho (FUN_0011a3e0): duas, uma por quadro
    const Node* const nodes = reinterpret_cast<const Node*>(0x004C2280);
    std::vector<uint32_t> seen;
    for (int i = 0; i < 2 * 0x800; ++i) {
        const uint32_t place = nodes[i].texture;
        if (((place < 0x00400000 || place > 0x01FFF000) && !isReserve(place)) || place % 4 || at<uint32_t>(place) != (32 | 32 << 16)) continue;
        seen.push_back(place);
    }
    std::sort(seen.begin(), seen.end());
    seen.erase(std::unique(seen.begin(), seen.end()), seen.end());
    for (const uint32_t place : seen) {
        const uint8_t* const texture = reinterpret_cast<const uint8_t*>(place);
        if (const auto found = g_sheets.find(texture); found != g_sheets.end() && same(found->second, false)) continue;
        uint8_t* const data = dataOf(texture);
        uint8_t* const palette = data ? imageAfter(data, 512) : nullptr;
        const uint8_t* const texels = palette ? imageAfter(palette + 1024, 512) : nullptr;
        if (!texels) continue;
        uint64_t digest = digestOf(palette, texels);
        uint32_t reg;
        std::memcpy(&reg, texels - 40, 4);
        if (reg == 0x52) {  // do disco de Xbox
            uint8_t lines[1024];
            inLines(texels, lines);
            digest = digestOf(palette, lines);
        }
        for (const auto& known : kKnown)
            if (known.digest == digest) add(texture, false, Sheet::menus, {{known.target, 4, 4, 27, 27}});
    }
}

}  // namespace

void buttonsChanged() { ++g_revision; }

void showButtons(ButtonStyle style, const input::PadConfig& hero, const input::PadConfig& menus) {
    if (style == ButtonStyle::automatic) return;
    addFonts(), addWheel(), addMenus();
    const bool menuOpen = at<int32_t>(0x003F786C) != 0;  // a pausa e tudo o que se abre dela
    for (auto next = g_sheets.begin(); next != g_sheets.end();) {
        const auto current = next++;
        Sheet& sheet = current->second;
        const bool byMenus = sheet.side == Sheet::menus || (sheet.side == Sheet::words && menuOpen);
        if (sheet.style == style && sheet.byMenus == byMenus && sheet.revision == g_revision) continue;
        sheet.byMenus = byMenus, sheet.revision = g_revision;
        if (same(sheet, true)) apply(sheet, style, byMenus ? menus : hero);
        else g_sheets.erase(current);
    }
}

}  // namespace jlh::app
