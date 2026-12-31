// Leitura do hardware pelo SDL3: o teclado e os controles. Os eventos são tratados por quem tem a janela (port/app/window.cpp).
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <algorithm>
#include <cstdio>
#include <map>

#include "controllers.hpp"
#include "pad.hpp"

namespace jlh::input {
namespace {

// O código do Windows, que é o do arquivo de controles, de cada tecla que não é letra nem número.
int named_key(SDL_Scancode code) {
    if (code >= SDL_SCANCODE_1 && code <= SDL_SCANCODE_9) return '1' + (code - SDL_SCANCODE_1);  // pelo lugar: no teclado francês elas dão sinais
    if (code >= SDL_SCANCODE_F1 && code <= SDL_SCANCODE_F12) return 0x70 + (code - SDL_SCANCODE_F1);
    if (code >= SDL_SCANCODE_KP_1 && code <= SDL_SCANCODE_KP_9) return 0x61 + (code - SDL_SCANCODE_KP_1);
    switch (code) {
        case SDL_SCANCODE_0: return '0';
        case SDL_SCANCODE_KP_0: return 0x60;
        case SDL_SCANCODE_BACKSPACE: return 0x08;
        case SDL_SCANCODE_TAB: return kKeyTab;
        case SDL_SCANCODE_RETURN: case SDL_SCANCODE_KP_ENTER: return kKeyEnter;
        case SDL_SCANCODE_ESCAPE: return kKeyEscape;
        case SDL_SCANCODE_SPACE: return 0x20;
        case SDL_SCANCODE_PAGEUP: return 0x21;
        case SDL_SCANCODE_PAGEDOWN: return 0x22;
        case SDL_SCANCODE_END: return 0x23;
        case SDL_SCANCODE_HOME: return 0x24;
        case SDL_SCANCODE_LEFT: return 0x25;
        case SDL_SCANCODE_UP: return 0x26;
        case SDL_SCANCODE_RIGHT: return 0x27;
        case SDL_SCANCODE_DOWN: return 0x28;
        case SDL_SCANCODE_INSERT: return 0x2D;
        case SDL_SCANCODE_DELETE: return 0x2E;
        case SDL_SCANCODE_LSHIFT: return 0xA0;
        case SDL_SCANCODE_RSHIFT: return 0xA1;
        case SDL_SCANCODE_LCTRL: return 0xA2;
        case SDL_SCANCODE_RCTRL: return 0xA3;
        case SDL_SCANCODE_LALT: return 0xA4;
        case SDL_SCANCODE_RALT: return 0xA5;
        default: return 0;
    }
}

int key_of(SDL_Scancode code) {
    if (const int named = named_key(code)) return named;
    // As letras são as do idioma do teclado; num sem letras latinas, as do lugar.
    const SDL_Keycode key = SDL_GetKeyFromScancode(code, SDL_KMOD_NONE, false);
    if (key >= SDLK_A && key <= SDLK_Z) return 'A' + static_cast<int>(key - SDLK_A);
    if (key > 0x7F && !(key & SDLK_SCANCODE_MASK) && code >= SDL_SCANCODE_A && code <= SDL_SCANCODE_Z) return 'A' + (code - SDL_SCANCODE_A);
    return kUnnamedKey + code;
}

std::map<SDL_JoystickID, SDL_Gamepad*> g_open;

Device kind_of(SDL_Gamepad* pad) {
    switch (SDL_GetGamepadType(pad)) {
        case SDL_GAMEPAD_TYPE_PS3: case SDL_GAMEPAD_TYPE_PS4: case SDL_GAMEPAD_TYPE_PS5: return Device::playstation;
        default: return Device::xbox;
    }
}

XInputPad read(SDL_Gamepad* pad) {
    static constexpr struct { SDL_GamepadButton button; uint16_t mask; } kButtons[] = {
        {SDL_GAMEPAD_BUTTON_DPAD_UP, 0x0001}, {SDL_GAMEPAD_BUTTON_DPAD_DOWN, 0x0002}, {SDL_GAMEPAD_BUTTON_DPAD_LEFT, 0x0004}, {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, 0x0008},
        {SDL_GAMEPAD_BUTTON_START, 0x0010}, {SDL_GAMEPAD_BUTTON_BACK, 0x0020}, {SDL_GAMEPAD_BUTTON_LEFT_STICK, 0x0040}, {SDL_GAMEPAD_BUTTON_RIGHT_STICK, 0x0080},
        {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, 0x0100}, {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 0x0200},
        {SDL_GAMEPAD_BUTTON_SOUTH, 0x1000}, {SDL_GAMEPAD_BUTTON_EAST, 0x2000}, {SDL_GAMEPAD_BUTTON_WEST, 0x4000}, {SDL_GAMEPAD_BUTTON_NORTH, 0x8000}};
    const auto axis = [pad](SDL_GamepadAxis which) { return static_cast<int>(SDL_GetGamepadAxis(pad, which)); };
    const auto up = [](int down) { return static_cast<int16_t>(std::min(-down, 32767)); };  // no SDL, para baixo é positivo
    XInputPad out;
    out.connected = true;
    for (const auto& [button, mask] : kButtons)
        if (SDL_GetGamepadButton(pad, button)) out.buttons |= mask;
    out.lt = static_cast<uint8_t>(axis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER) >> 7), out.rt = static_cast<uint8_t>(axis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) >> 7);
    out.lx = static_cast<int16_t>(axis(SDL_GAMEPAD_AXIS_LEFTX)), out.ly = up(axis(SDL_GAMEPAD_AXIS_LEFTY));
    out.rx = static_cast<int16_t>(axis(SDL_GAMEPAD_AXIS_RIGHTX)), out.ry = up(axis(SDL_GAMEPAD_AXIS_RIGHTY));
    return out;
}

}  // namespace

void poll_keyboard(std::vector<int>& keys_down) {
    keys_down.clear();
    int count = 0;
    const bool* const down = SDL_GetKeyboardState(&count);
    for (int code = SDL_SCANCODE_A; code < count; ++code)
        if (down[code]) keys_down.push_back(key_of(static_cast<SDL_Scancode>(code)));
    std::sort(keys_down.begin(), keys_down.end());
    keys_down.erase(std::unique(keys_down.begin(), keys_down.end()), keys_down.end());  // os dois Enter são um só
}

void open_devices() {
    SDL_SetMainReady();
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    if (!SDL_InitSubSystem(SDL_INIT_GAMEPAD)) std::fprintf(stderr, "no controllers: %s\n", SDL_GetError());
}

std::vector<Controller> poll_controllers() {
    int count = 0;
    SDL_JoystickID* const found = SDL_GetGamepads(&count);
    const auto here = [&](SDL_JoystickID id) { return std::find(found, found + count, id) != found + count; };
    for (auto it = g_open.begin(); it != g_open.end();) {
        if (found && here(it->first)) ++it;
        else SDL_CloseGamepad(it->second), it = g_open.erase(it);
    }
    for (int i = 0; i < count; ++i)
        if (!g_open.contains(found[i]))
            if (SDL_Gamepad* const pad = SDL_OpenGamepad(found[i])) g_open[found[i]] = pad;
    SDL_free(found);
    std::vector<Controller> out;
    for (const auto& [id, pad] : g_open) out.push_back({static_cast<int>(id), kind_of(pad), read(pad)});
    std::stable_partition(out.begin(), out.end(), [](const Controller& one) { return one.kind != Device::playstation; });
    return out;
}

void vibrate(int id, bool small, uint8_t big) {
    const auto pad = g_open.find(static_cast<SDL_JoystickID>(id));
    if (id > 0 && pad != g_open.end()) SDL_RumbleGamepad(pad->second, static_cast<Uint16>(big * 257), small ? 0xFFFF : 0, 0xFFFF);  // quem para é o jogo
}

}  // namespace jlh::input
