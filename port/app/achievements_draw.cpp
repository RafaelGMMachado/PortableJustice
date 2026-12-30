// O aviso de uma conquista e o quadro com o que ela pede, com as fontes e o desenho de figuras do jogo. As figuras são daqui: 64 x 64 com 256
// cores, montadas como o jogo guarda as dele (buttons.cpp lê as mesmas), numa memória que o DMA alcança.
#include "../../decomp/include/function_names.h"
#include <algorithm>
#include <cstring>
#include <sstream>
#include <string>
#include <vector>

#include "../graphics/gs_memory.hpp"
#include "achievements.hpp"
#include "console.hpp"
#include "translation.hpp"

extern "C" {
void text_batch_begin(void* font, int32_t layer, uint32_t color, int32_t alpha);
void text_draw_ascii(int32_t x, int32_t y, const char* text, int32_t length);
void text_batch_end();
int32_t text_width(void* font, const char* text, int32_t length);  // largura
void sprite_draw(void* image, int32_t x, int32_t y, int32_t layer, uint32_t color);
}

namespace jlh::app {
namespace {

constexpr int kSide = 64, kLayer = 5;
constexpr int kNoticeLayer = 6;  // o aviso passa por cima do minimapa, que também é desenhado na camada 5
constexpr uint32_t kMedium = 0x003F7584, kSmall = 0x003F7588;                      // as fontes
constexpr uint32_t kGold = 0x7F00607F, kWhite = 0x7F7F7F7F, kPlain = 0x7F5B513C;  // ABGR, com 0x7F no lugar de 255

struct Image {
    int16_t width, height;
    uint16_t blocks, size, flags, magic;
    uint32_t format, data, cache, place;
    int32_t frame;
    uint32_t nodes[24];
    uint64_t packet[(0x4D0 + kSide * kSide) / 8];
};
static_assert(sizeof(Image) == 0x80 + 0x4D0 + kSide * kSide && offsetof(Image, packet) == 0x80);
static_assert(sizeof(Image) * 32 <= kImagesSize);

enum { kLeft, kMiddle, kRight, kIcons };
Image* image(int index) { return reinterpret_cast<Image*>(kImages) + index; }

// A entrada `i` da paleta, na ordem em que o GS a guarda.
uint32_t entry(uint32_t i) { return (i & ~0x18u) | (i & 8) << 1 | (i & 16) >> 1; }

void make(int index, const uint32_t* palette, const uint8_t* dots) {
    Image& out = *image(index);
    out = {kSide, kSide, 20, sizeof out.packet / 16, 0x44, 0xA7FB, 0x001664C2, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out.packet)), 0, 0, -1, {}, {}};
    uint64_t* at = out.packet;
    const auto put = [&](uint64_t a, uint64_t b) { *at++ = a, *at++ = b; };
    const auto send = [&](uint64_t across, uint64_t down) { put(across | down << 32, 0x52), put(0, 0x51), put(0, 0x53); };
    put(0x1000000000008004, 0xE), put(uint64_t{1} << 48, 0x50), send(16, 16);
    put(0x0800000000008040, 0);
    uint32_t* const colors = reinterpret_cast<uint32_t*>(at);
    for (uint32_t i = 0; i < 256; ++i) colors[entry(i)] = palette[i];
    at += 128;
    put(0x1000000000008001, 0xE), put(uint64_t{1} << 48, 0x50);
    put(0x1000000000008003, 0xE), send(32, 32);
    put(0x0800000000008100, 0);
    // Enviada como 32 bits por ponto, com metade do tamanho; as linhas pares da figura vêm antes das ímpares.
    uint8_t* const texels = reinterpret_cast<uint8_t*>(at);
    static const std::vector<uint32_t> places = [] {
        std::vector<uint32_t> sent(gs::kVramSize / 4, ~0u), found(kSide * kSide);
        for (uint32_t y = 0; y < 32; ++y)
            for (uint32_t x = 0; x < 32; ++x) sent[gs::Memory::address(gs::PSMCT32, 0, 1, x, y)] = (y * 32 + x) * 4;
        for (uint32_t y = 0; y < kSide; ++y)
            for (uint32_t x = 0; x < kSide; ++x) {
                const uint32_t to = gs::Memory::address(gs::PSMT8, 0, 2, x, y / 2 + (y & 1) * (kSide / 2));
                found[y * kSide + x] = sent[to / 4] + to % 4;
            }
        return found;
    }();
    for (int i = 0; i < kSide * kSide; ++i) texels[places[i]] = dots[i];
}

// O fundo do aviso, em três pedaços: as duas pontas, com os cantos redondos, e o meio.
void makePanel() {
    const uint32_t palette[256] = {0, 0x78301808, 0x80308CC0};  // nada, dentro e a borda
    for (const int part : {kLeft, kMiddle, kRight}) {
        uint8_t dots[kSide * kSide];
        for (int y = 0; y < kSide; ++y)
            for (int x = 0; x < kSide; ++x) {
                constexpr int kRound = 12;
                const int in = part == kLeft ? x : part == kRight ? kSide - 1 - x : kRound, across = std::max(kRound - in, 0), down = std::max({kRound - y, y - (kSide - 1 - kRound), 0});
                const int far = across * across + down * down;
                const bool corner = across && down, edge = corner ? far > (kRound - 2) * (kRound - 2) : in < 2 || y < 2 || y >= kSide - 2;
                dots[y * kSide + x] = corner && far > kRound * kRound ? 0 : edge ? 2 : 1;
            }
        make(part, palette, dots);
    }
}

// Cada ícone duas vezes: como é e, para a que falta, cinza e escuro.
Image* icon(int index, bool unlocked) {
    static const bool ready = [] {
        makePanel();
        int count = 0;
        for (int i = 0; i < kAchievementCount; ++i) count = std::max(count, kAchievements[i].icon + 1);
        if ((kIcons + 2 * count) * sizeof(Image) > kImagesSize) fail("achievements: too many icons");
        for (int i = 0; i < count; ++i) {
            const uint8_t* const dots = reinterpret_cast<const uint8_t*>(kAchievementIcons[i] + 256);
            uint32_t gray[256];
            for (int c = 0; c < 256; ++c) {
                const uint32_t color = kAchievementIcons[i][c], light = ((color & 255) * 3 + (color >> 8 & 255) * 6 + (color >> 16 & 255)) / 25;
                gray[c] = light * 0x010101 | (color & 0xFF000000);
            }
            make(kIcons + 2 * i, kAchievementIcons[i], dots), make(kIcons + 2 * i + 1, gray, dots);
        }
        return true;
    }();
    (void)ready;
    return image(kIcons + 2 * kAchievements[index].icon + !unlocked);
}

int widthOf(uint32_t font, const std::string& text) { return text_width(at<void*>(font), text.c_str(), static_cast<int32_t>(text.size())); }

void write(uint32_t font, int x, int y, const std::string& text, uint32_t color, int layer = kLayer) {
    text_batch_begin(at<void*>(font), layer, color, 0x7F);
    text_draw_ascii(x, y, text.c_str(), static_cast<int32_t>(text.size()));
    text_batch_end();
}

}  // namespace

int textWidth(const std::string& text) { return widthOf(kMedium, text); }

// A lista de desenho é de trás para a frente: o texto antes, o fundo por último.
void drawNotice(int index) {
    constexpr int kTiles = 5, kX = 320 - kTiles * kSide / 2, kY = 352;
    const Achievement& a = kAchievements[index];
    const std::string points = std::to_string(a.points), title = ours(a.title);
    write(kSmall, kX + 74, kY + 22, ours("Achievement Unlocked"), kGold, kNoticeLayer);
    write(kSmall, kX + kTiles * kSide - 14 - widthOf(kSmall, points), kY + 22, points, kGold, kNoticeLayer);
    write(widthOf(kMedium, title) <= kTiles * kSide - 88 ? kMedium : kSmall, kX + 74, kY + 46, title, kWhite, kNoticeLayer);
    sprite_draw(icon(index, true), kX + 4, kY, kNoticeLayer, 0x80808080);
    for (int i = 0; i < kTiles; ++i) sprite_draw(image(i == 0 ? kLeft : i == kTiles - 1 ? kRight : kMiddle), kX + i * kSide, kY, kNoticeLayer, 0x80808080);
}

void drawAchievement(int index, int x, int y) {
    constexpr int kWide = 214, kLine = 17;
    const Achievement& a = kAchievements[index];
    const AchievementState state = achievementState(index);
    std::vector<std::string> lines(1);
    std::istringstream words(ours(a.description));
    for (std::string word; words >> word;) {
        const std::string longer = lines.back().empty() ? word : lines.back() + " " + word;
        if (widthOf(kSmall, longer) > kWide && !lines.back().empty()) lines.push_back(word);
        else lines.back() = longer;
    }
    std::string last = std::to_string(a.points) + " " + ours("points");
    if (!state.when.empty()) last = ours("Unlocked") + " " + state.when.substr(0, 10);
    else if (state.target) last += " - " + std::to_string(state.value) + " " + ours("of") + " " + std::to_string(state.target);
    int down = y;
    for (const std::string& line : lines) write(kSmall, x + 70, down, line, kWhite), down += kLine;
    write(kSmall, x + 70, down, last, state.when.empty() ? kPlain : kGold);
    sprite_draw(icon(index, !state.when.empty()), x, y - 14, kLayer, 0x80808080);
}

}  // namespace jlh::app
