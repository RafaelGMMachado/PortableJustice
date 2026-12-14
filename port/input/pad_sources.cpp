// Leitura do hardware: teclado (GetAsyncKeyState) e XInput (carregado em tempo de execução, sem
// depender de xinput.lib; tenta xinput1_4, xinput1_3 e xinput9_1_0).
#include "pad.hpp"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace jlh::input {

#ifdef _WIN32

namespace {

struct RawGamepad { WORD buttons; BYTE lt, rt; SHORT lx, ly, rx, ry; };
struct RawState { DWORD packet; RawGamepad gamepad; };
using GetStateFn = DWORD(WINAPI*)(DWORD, RawState*);

GetStateFn load_xinput() {
    static GetStateFn fn = [] {
        for (const char* dll : {"xinput1_4.dll", "xinput1_3.dll", "xinput9_1_0.dll"}) {
            if (HMODULE m = LoadLibraryA(dll)) {
                if (auto f = reinterpret_cast<GetStateFn>(reinterpret_cast<void*>(GetProcAddress(m, "XInputGetState")))) return f;
            }
        }
        return GetStateFn(nullptr);
    }();
    return fn;
}

}  // namespace

void poll_keyboard(std::vector<int>& keys_down) {
    keys_down.clear();
    for (int vk = 8; vk < 255; ++vk) {
        if (vk == 0x10 || vk == 0x11 || vk == 0x12) continue;  // VK_SHIFT/CONTROL/MENU genéricos: valem os L/R
        if (GetAsyncKeyState(vk) & 0x8000) keys_down.push_back(vk);
    }
}

bool poll_xinput(int user, XInputPad& out) {
    out = XInputPad{};
    GetStateFn fn = load_xinput();
    if (!fn) return false;
    RawState raw{};
    if (fn(DWORD(user), &raw) != ERROR_SUCCESS) return false;
    out.connected = true;
    out.buttons = raw.gamepad.buttons;
    out.lt = raw.gamepad.lt;
    out.rt = raw.gamepad.rt;
    out.lx = raw.gamepad.lx; out.ly = raw.gamepad.ly;
    out.rx = raw.gamepad.rx; out.ry = raw.gamepad.ry;
    return true;
}

#else

void poll_keyboard(std::vector<int>& keys_down) { keys_down.clear(); }
bool poll_xinput(int, XInputPad& out) {
    out = XInputPad{};
    return false;
}

#endif

}  // namespace jlh::input
