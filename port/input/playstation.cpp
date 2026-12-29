#include "playstation.hpp"

#include <algorithm>

namespace jlh::input {

SonyModel sony_model(uint32_t vendor, uint32_t product) {
    if (vendor != 0x054C) return SonyModel::none;
    if (product == 0x05C4 || product == 0x09CC) return SonyModel::dualshock4;
    if (product == 0x0CE6 || product == 0x0DF2) return SonyModel::dualsense;  // o segundo é o Edge
    return SonyModel::none;
}

bool read_sony_report(SonyModel model, bool bluetooth, const uint8_t* report, size_t size, XInputPad& out) {
    // Por Bluetooth os dois começam com um relatório curto, igual ao do DualShock 4 por USB; o completo vem depois que alguém lhes escreve.
    size_t at = 1, buttons = 4, triggers = 7;
    if (size < 10 || model == SonyModel::none) return false;
    if (report[0] == 0x01) {
        if (model == SonyModel::dualsense && !bluetooth) triggers = 4, buttons = 7;
    } else if (bluetooth && model == SonyModel::dualshock4 && report[0] == 0x11) at = 3;
    else if (bluetooth && model == SonyModel::dualsense && report[0] == 0x31) at = 2, triggers = 4, buttons = 7;
    else return false;
    if (size < at + std::max(buttons + 3, triggers + 2)) return false;

    const uint8_t *const sticks = report + at, *const b = sticks + buttons;
    static constexpr uint16_t kCross[] = {0x1, 0x9, 0x8, 0xA, 0x2, 0x6, 0x4, 0x5};  // o direcional, em volta a partir de cima
    static constexpr struct { int byte; uint8_t bit; uint16_t button; } kButtons[] = {
        {0, 0x10, 0x4000}, {0, 0x20, 0x1000}, {0, 0x40, 0x2000}, {0, 0x80, 0x8000},   // quadrado, X, círculo, triângulo
        {1, 0x01, 0x0100}, {1, 0x02, 0x0200}, {1, 0x10, 0x0020}, {1, 0x20, 0x0010},   // L1, R1, Share ou Create, Options
        {1, 0x40, 0x0040}, {1, 0x80, 0x0080}};                                        // L3, R3
    const auto axis = [](int v) { return static_cast<int16_t>(std::clamp(v * 258, -32768, 32767)); };
    out = {};
    out.connected = true;
    if ((b[0] & 15) < 8) out.buttons = kCross[b[0] & 15];
    for (const auto& one : kButtons)
        if (b[one.byte] & one.bit) out.buttons |= one.button;
    out.lx = axis(sticks[0] - 128), out.ly = axis(128 - sticks[1]), out.rx = axis(sticks[2] - 128), out.ry = axis(128 - sticks[3]);
    out.lt = sticks[triggers], out.rt = sticks[triggers + 1];
    return true;
}

std::vector<uint8_t> sony_rumble(SonyModel model, bool bluetooth, bool small, uint8_t big, uint8_t sequence) {
    const bool sense = model == SonyModel::dualsense;
    std::vector<uint8_t> out(bluetooth ? 78 : sense ? 48 : 32);
    size_t at = 1;  // onde começa a parte comum
    if (!bluetooth) out[0] = sense ? 0x02 : 0x05;
    else if (sense) out[0] = 0x31, out[1] = static_cast<uint8_t>(sequence << 4), out[2] = 0x10, at = 3;
    else out[0] = 0x11, out[1] = 0xC0, at = 3;
    out[at] = sense ? 0x03 : 0x01;  // o que o relatório muda: só os motores
    const size_t motors = at + (sense ? 2 : 3);
    out[motors] = small ? 255 : 0, out[motors + 1] = big;
    if (bluetooth) {  // CRC-32 nos últimos quatro bytes, contado a partir de um 0xA2 que não vai no relatório
        uint32_t crc = ~0u;
        const auto add = [&](uint8_t byte) {
            crc ^= byte;
            for (int i = 0; i < 8; ++i) crc = crc >> 1 ^ (crc & 1 ? 0xEDB88320u : 0);
        };
        add(0xA2);
        for (size_t i = 0; i < 74; ++i) add(out[i]);
        for (size_t i = 0; i < 4; ++i) out[74 + i] = static_cast<uint8_t>(~crc >> 8 * i);
    }
    return out;
}

}  // namespace jlh::input
