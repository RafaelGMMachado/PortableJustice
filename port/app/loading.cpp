// A tela de carga. No console ela é uma thread que desenha um quadro, dorme e deixa a carga andar. Aqui as duas se revezam na mesma thread, em
// pontos certos: a tela ganha a vez a cada pedaço lido do disco e no fim da carga.
#include "../../decomp/include/function_names.h"
#include <windows.h>

#include "console.hpp"
#include "loading.hpp"

using namespace jlh::app;

namespace {

constexpr uint32_t kBytesPerPicture = 512 * 1024;  // no PC a leitura não demora; isso dá cerca de um segundo por fase
constexpr uint32_t kLoop = 0x00116370;             // desenha até D_003F6F39 e então libera o que a tela usa
int32_t& g_thread = word(0x003F6F44);

LPVOID g_game = nullptr, g_screen = nullptr;
bool g_running = false;
uint32_t g_bytes = 0;

void WINAPI screen(void*) {
    for (;;) {
        consoleFloat();
        call(kLoop);
        g_running = false;
        SwitchToFiber(g_game);
    }
}

void giveTurn() {
    if (g_running && GetCurrentFiber() == g_game) SwitchToFiber(g_screen);
}

}  // namespace

namespace jlh::app {
bool loadingScreen() { return g_running; }

void loadedFromDisc(uint32_t bytes) {
    if (!g_running || GetCurrentFiber() != g_game || (g_bytes += bytes) < kBytesPerPicture) return;
    g_bytes = 0;
    giveTurn();
}
}  // namespace jlh::app

extern "C" {

int32_t CreateThread_(void*) __asm__("_CreateThread");
int32_t CreateThread_(void*) {
    static int32_t next = 100;
    return ++next;
}

// Começa uma thread do jogo, do início. Só a da tela de carga roda.
int32_t FUN_0034f220(int32_t id, int32_t) {
    if (id != g_thread || g_running) return 0;
    if (!g_game) {
        g_game = ConvertThreadToFiberEx(nullptr, FIBER_FLAG_FLOAT_SWITCH);
        g_screen = CreateFiberEx(0x10000, 0x100000, FIBER_FLAG_FLOAT_SWITCH, screen, nullptr);
        if (!g_game || !g_screen) fail("could not create the loading screen");
    }
    g_running = true;
    g_bytes = 0;
    giveTurn();
    return 0;
}

// Dorme alguns milésimos: a vez volta para a carga.
int32_t FUN_0034f158(int32_t) {
    if (g_game && GetCurrentFiber() == g_screen) SwitchToFiber(g_game);
    return 0;
}

// Fim da carga: espera a tela terminar.
void loading_thread_stop() {
    while (word(0x003F6F3C) && g_running) giveTurn();
    at<int8_t>(0x003F6F39) = 1;
    while (g_running) giveTurn();
    at<int8_t>(0x003F6F38) = 0;
    word(0x003F6ED4) = 0;
}

}  // extern "C"
