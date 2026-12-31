#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <chrono>
#include <cstdio>
#include <thread>
#include <utility>
#include <vector>

#include "mixer.hpp"
#include "output.hpp"

namespace jlh::audio {
namespace {

using Render = std::function<void(size_t, int16_t*)>;

void SDLCALL feed(void* render, SDL_AudioStream* stream, int more, int) {
    if (more <= 0) return;
    static std::vector<int16_t> samples;  // só uma thread passa por aqui
    const size_t frames = (static_cast<size_t>(more) + 3) / 4;
    samples.resize(frames * 2);
    (*static_cast<const Render*>(render))(frames, samples.data());
    SDL_PutAudioStreamData(stream, samples.data(), static_cast<int>(frames * 4));
}

// Depois de aberto, o SDL troca de dispositivo sozinho e, sem nenhum, continua pedindo as amostras.
bool open(const Render* render) {
    const SDL_AudioSpec format{SDL_AUDIO_S16LE, 2, static_cast<int>(kRate)};
    SDL_AudioStream* const stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &format, feed, const_cast<Render*>(render));
    if (stream && SDL_ResumeAudioStreamDevice(stream)) return true;
    SDL_DestroyAudioStream(stream);
    return false;
}

// Sem dispositivo ao abrir o jogo: o tempo do som segue andando, e a cada segundo tenta de novo.
void wait(const Render* render) {
    std::vector<int16_t> discarded(kRate / 100 * 2);
    do {
        for (int i = 0; i < 100; ++i) std::this_thread::sleep_for(std::chrono::milliseconds(10)), (*render)(discarded.size() / 2, discarded.data());
    } while (!open(render));
}

}  // namespace

void startOutput(Render render) {
    static Render kept;  // até o fim do programa
    kept = std::move(render);
    SDL_SetMainReady();
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) && open(&kept)) return;
    std::fprintf(stderr, "no sound: %s\n", SDL_GetError());
    std::thread(wait, &kept).detach();
}

}  // namespace jlh::audio
