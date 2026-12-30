// Os vídeos em tela cheia, o fundo do menu principal e os sons dos menus: no disco, todos são arquivos Bink (port/video). O ritmo é o do som.
#include "../../decomp/include/function_names.h"
#include <algorithm>
#include <cctype>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include "../video/bink.hpp"
#include "console.hpp"
#include "disc.hpp"
#include "sound.hpp"
#include "video.hpp"

using namespace jlh::app;
using jlh::audio::Mixer;
using jlh::video::BinkMovie;

namespace {

enum Clip { kMovie, kMenuSound };

std::unique_ptr<BinkMovie> g_movie;
std::vector<uint32_t> g_picture;
bool g_pictureReady = false;
int32_t& g_open = word(0x003FBF0C);        // há um vídeo tocando
int32_t& g_handle = word(0x003FBF18);      // o jogo só olha se é zero
int32_t& g_menuHandle = word(0x003FBF1C);  // idem, do som do menu

std::unique_ptr<BinkMovie> open(std::vector<uint8_t> data, const char* name) {
    try {
        return std::make_unique<BinkMovie>(std::move(data));
    } catch (const std::runtime_error& error) {
        std::fprintf(stderr, "%s: %s\n", name, error.what());
        return nullptr;
    }
}

// Decodifica o próximo quadro e entrega o som dele.
void advance(BinkMovie& movie, Clip clip) {
    std::vector<int16_t> sound;
    movie.advance(sound);
    if (movie.channels())
        withMixer([&](Mixer& mixer) { mixer.pushClip(clip, sound.data(), sound.size() / static_cast<size_t>(movie.channels()), movie.channels()); });
}

void start(BinkMovie& movie) {
    withMixer([&](Mixer& mixer) { mixer.startClip(kMovie, std::max(movie.audioRate(), 1)); });
    movie.rewind();
    advance(movie, kMovie);
    g_pictureReady = false;
}

// Manda a imagem à memória de vídeo e a desenha no meio da tela, como o original.
void draw(const BinkMovie& movie) {
    const uint32_t width = static_cast<uint32_t>(movie.width()), height = static_cast<uint32_t>(movie.height());
    if (width > 1024 || height > 512) fail("movie too large: %ux%u", width, height);
    if (!g_pictureReady) movie.picture(g_picture.data()), g_pictureReady = true;
    const uint64_t stride = (width + 63) / 64, base = static_cast<uint32_t>(word(0x003FAA70)) >> 8;
    std::vector<uint64_t> list;
    const auto registers = [&](std::initializer_list<std::pair<uint64_t, uint64_t>> pairs, bool last) {
        list.insert(list.end(), {pairs.size() | uint64_t{last} << 15 | uint64_t{1} << 60, 0xE});
        for (const auto& [reg, value] : pairs) list.insert(list.end(), {value, reg});
    };
    registers({{0x50, base << 32 | stride << 48}, {0x51, 0}, {0x52, width | uint64_t{height} << 32}, {0x53, 0}}, false);
    std::vector<uint32_t> pixels = g_picture;
    pixels.resize((pixels.size() + 3) & ~size_t{3});
    for (size_t at = 0; at < pixels.size();) {
        const size_t quads = std::min<size_t>(0x7000, (pixels.size() - at) / 4);
        list.insert(list.end(), {quads | uint64_t{1} << 15 | uint64_t{2} << 58, 0});
        const size_t from = list.size();
        list.resize(from + 2 * quads);
        std::memcpy(&list[from], &pixels[at], 16 * quads);
        at += 4 * quads;
    }
    // O buffer de desenho tem 1280 de largura. Os vídeos de 60 quadros por segundo têm metade das linhas. Os do Xbox (240, 360 e 480) são para uma tela de 480 linhas, e a daqui tem 448.
    const uint32_t shown = height % 120 ? height : height * 14 / 15, lines = movie.rate() >= 50 && movie.rate() <= 60 ? 2 * shown : shown, left = (2048 - width) * 16, top = (2048 - lines / 2) * 16;
    const uint64_t texture = base | stride << 14 | uint64_t{10} << 26 | uint64_t{9} << 30 | uint64_t{1} << 35;
    registers({{0x3F, 0}, {0x14, 0x60}, {0x08, 5}, {0x06, texture}, {0x00, 0x116}, {0x03, 0}, {0x05, left | uint64_t{top} << 16}, {0x03, width * 16 | uint64_t{height * 16} << 16},
               {0x05, (left + 2 * width * 16) | uint64_t{top + lines * 16} << 16}}, true);
    g_video.movie = true, g_video.movieLines = static_cast<int>(lines);
    g_video.gs->transfer(2, reinterpret_cast<const uint8_t*>(list.data()), 8 * list.size());
}

// Quantos quadros já deviam ter aparecido.
int due(const BinkMovie& movie) {
    uint64_t clock = 0;
    withMixer([&](Mixer& mixer) { clock = mixer.clipClock(kMovie); });
    return static_cast<int>(static_cast<double>(clock) / jlh::audio::kRate * movie.rate()) + 1;
}

}  // namespace

extern "C" {

void movie_init() {}  // prepara a biblioteca original

// Abre um vídeo de CUTS ou CUTS2 e apaga a tela.
int32_t movie_open(const char* wanted) {
    call(0x001A5510), call(0x001A0CD8);  // cala o jogo, já
    call(0x00147C78, 4);
    for (int i = 0; i < 4; ++i) call(0x00147710);
    const bool field = call<int32_t>(0x00148CD8);
    if (field) call(0x00147E60, 0, 0);
    for (int i = 0; i < 5; ++i) call(0x00147C80, 0x80000000, 0), call(0x00147E60, 0, 0);
    if (field) call(0x00147C80, 0x80000000, 0);
    while (call<int32_t>(0x001767C8)) call(0x00176878, 0), call(0x001B25D0, -1);  // as leituras em andamento
    call(0x001B36C0);

    std::string name = wanted;
    for (char& c : name) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    name += ".BIK;1";
    g_movie = nullptr;
    if (onDisc(name)) try {
        const DiscReader file = discReader(name);
        g_movie = std::make_unique<BinkMovie>(file.size, file.read);
        g_picture.assign(static_cast<size_t>(g_movie->width() * g_movie->height()), 0);
        start(*g_movie);
    } catch (const std::runtime_error& error) {
        std::fprintf(stderr, "%s: %s\n", name.c_str(), error.what());
        g_movie = nullptr;
    }
    if (!g_movie) {
        std::fprintf(stderr, "movie that did not open: %s\n", name.c_str());
        call(0x00319A40, 1);
        return 0;
    }
    g_handle = 1;
    return g_open = 1;
}

// Um quadro do jogo: avança o vídeo até onde o som está e o desenha. No fim, recomeça (loop) ou fecha.
void movie_show_frame(int32_t, int32_t loop) {
    if (!g_movie) {  // aberto por um savestate: o jogo abre de novo
        call(0x00319A40, 1);
        return;
    }
    try {
        const int until = due(*g_movie);
        if (until > g_movie->frames()) {
            if (!loop) {
                call(0x00319A40, 0);
                return;
            }
            start(*g_movie);
        }
        while (g_movie->next() < std::min(until, g_movie->frames())) advance(*g_movie, kMovie), g_pictureReady = false;
    } catch (const std::runtime_error& error) {
        std::fprintf(stderr, "%s\n", error.what());
        call(0x00319A40, 1);
        return;
    }
    draw(*g_movie);
}

// BinkClose, dos dois.
void BinkClose(int32_t handle) {
    if (handle == g_menuHandle && handle != g_handle) return withMixer([](Mixer& mixer) { mixer.stopClip(kMenuSound); });
    g_movie.reset();
    withMixer([](Mixer& mixer) { mixer.stopClip(kMovie); });
}
void FUN_00360930() {}  // a saída de som da biblioteca

void BinkSetVolume(int32_t handle, int32_t, int32_t volume) {  // BinkSetVolume, de 0 a 32768
    if (handle) withMixer([&](Mixer& mixer) { mixer.setClipVolume(handle == g_handle ? kMovie : kMenuSound, static_cast<float>(std::clamp(volume, 0, 32768)) / 32768); });
}

// Um som de menu, pelo nome: os arquivos ficam na memória, dentro de frontbik.lmp.
void audio_movie_open(const char* name) {
    if (g_menuHandle) BinkClose(g_menuHandle);
    g_menuHandle = 0;
    const std::string file = std::string(name).substr(0, 0x70) + ".bik";
    const uint8_t* const data = call<const uint8_t*>(0x00176F38, 0x003EBA30, file.c_str(), 1);
    if (!data) return;
    uint32_t size;
    std::memcpy(&size, data + 4, 4);
    if (size > 1 << 20) fail("%s does not look like a sound", file.c_str());
    const auto sound = open({data, data + 8 + size}, file.c_str());
    if (!sound || !sound->channels()) return;
    withMixer([&](Mixer& mixer) { mixer.startClip(kMenuSound, sound->audioRate()); });
    try {
        while (sound->next() < sound->frames()) advance(*sound, kMenuSound);
    } catch (const std::runtime_error& error) {
        std::fprintf(stderr, "%s: %s\n", file.c_str(), error.what());
    }
    g_menuHandle = 2;
}

// Um quadro do som de menu: o volume de agora, e fecha no fim.
void FUN_00319ba8() {
    if (!g_menuHandle) return;
    BinkSetVolume(g_menuHandle, 0, static_cast<int32_t>(at<float>(0x003F7F7C) * 32768.0f));
    bool ended = false;
    withMixer([&](Mixer& mixer) { ended = mixer.clipEnded(kMenuSound); });
    if (ended) call(0x00319C60);
}

}  // extern "C"
