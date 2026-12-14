#include "pad.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <sstream>

namespace jlh::input {

namespace {

struct NamedTarget { const char* name; Target target; };
const NamedTarget kTargets[] = {
    {"SELECT", Target::Select}, {"L3", Target::L3}, {"R3", Target::R3}, {"START", Target::Start},
    {"UP", Target::Up}, {"RIGHT", Target::Right}, {"DOWN", Target::Down}, {"LEFT", Target::Left},
    {"L2", Target::L2}, {"R2", Target::R2}, {"L1", Target::L1}, {"R1", Target::R1},
    {"TRIANGLE", Target::Triangle}, {"CIRCLE", Target::Circle}, {"CROSS", Target::Cross}, {"SQUARE", Target::Square},
    {"LSTICK_UP", Target::LStickUp}, {"LSTICK_DOWN", Target::LStickDown}, {"LSTICK_LEFT", Target::LStickLeft},
    {"LSTICK_RIGHT", Target::LStickRight}, {"RSTICK_UP", Target::RStickUp}, {"RSTICK_DOWN", Target::RStickDown},
    {"RSTICK_LEFT", Target::RStickLeft}, {"RSTICK_RIGHT", Target::RStickRight},
};

std::string upper(std::string s) {
    for (char& c : s)
        if (c >= 'a' && c <= 'z') c = char(c - 'a' + 'A');
    return s;
}

std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r')) ++a;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r')) --b;
    return s.substr(a, b - a);
}

struct NamedMask { const char* name; uint16_t mask; };
const NamedMask kXInputButtons[] = {  // valores de XINPUT_GAMEPAD_*
    {"DPAD_UP", 0x0001}, {"DPAD_DOWN", 0x0002}, {"DPAD_LEFT", 0x0004}, {"DPAD_RIGHT", 0x0008},
    {"START", 0x0010}, {"BACK", 0x0020}, {"LTHUMB", 0x0040}, {"RTHUMB", 0x0080},
    {"LB", 0x0100}, {"RB", 0x0200}, {"A", 0x1000}, {"B", 0x2000}, {"X", 0x4000}, {"Y", 0x8000},
};

// Índice de pressão de um botão que tem sensor, ou -1.
int pressure_index(uint16_t button) {
    switch (button) {
        case kRight: return kPressRight;
        case kLeft: return kPressLeft;
        case kUp: return kPressUp;
        case kDown: return kPressDown;
        case kTriangle: return kPressTriangle;
        case kCircle: return kPressCircle;
        case kCross: return kPressCross;
        case kSquare: return kPressSquare;
        case kL1: return kPressL1;
        case kR1: return kPressR1;
        case kL2: return kPressL2;
        case kR2: return kPressR2;
        default: return -1;
    }
}

uint16_t button_of(Target t) {
    switch (t) {
        case Target::Select: return kSelect; case Target::L3: return kL3; case Target::R3: return kR3;
        case Target::Start: return kStart; case Target::Up: return kUp; case Target::Right: return kRight;
        case Target::Down: return kDown; case Target::Left: return kLeft; case Target::L2: return kL2;
        case Target::R2: return kR2; case Target::L1: return kL1; case Target::R1: return kR1;
        case Target::Triangle: return kTriangle; case Target::Circle: return kCircle;
        case Target::Cross: return kCross; case Target::Square: return kSquare;
        default: return 0;
    }
}

}  // namespace

bool PadState::operator==(const PadState& o) const {
    return buttons == o.buttons && rx == o.rx && ry == o.ry && lx == o.lx && ly == o.ly &&
           std::memcmp(pressure, o.pressure, sizeof(pressure)) == 0;
}

void encode_pad(const PadState& s, PadMode mode, uint8_t out[kPadBufferSize]) {
    std::memset(out, 0, kPadBufferSize);
    const uint16_t word = uint16_t(~s.buttons);  // o hardware entrega 0 = apertado
    out[0] = 0x00;
    out[2] = uint8_t(word & 0xFF);
    out[3] = uint8_t(word >> 8);
    if (mode == PadMode::Digital) {
        out[1] = 0x41;
        return;
    }
    out[4] = s.rx; out[5] = s.ry; out[6] = s.lx; out[7] = s.ly;
    if (mode == PadMode::Analog) {
        out[1] = 0x73;
        return;
    }
    out[1] = 0x79;
    std::memcpy(out + 8, s.pressure, kPressCount);
}

void encode_no_pad(uint8_t out[kPadBufferSize]) {
    std::memset(out, 0, kPadBufferSize);
    out[0] = 0xFF;
}

bool decode_pad(const uint8_t in[kPadBufferSize], PadState& s, PadMode& mode) {
    s = PadState{};
    if (in[0] != 0x00) return false;
    if (in[1] == 0x41) mode = PadMode::Digital;
    else if (in[1] == 0x73) mode = PadMode::Analog;
    else if (in[1] == 0x79) mode = PadMode::DualShock2;
    else return false;
    s.buttons = uint16_t(~(in[2] | in[3] << 8));
    if (mode != PadMode::Digital) { s.rx = in[4]; s.ry = in[5]; s.lx = in[6]; s.ly = in[7]; }
    if (mode == PadMode::DualShock2) std::memcpy(s.pressure, in + 8, kPressCount);
    return true;
}

Target target_from_name(const std::string& name) {
    const std::string u = upper(name);
    for (const NamedTarget& t : kTargets)
        if (u == t.name) return t.target;
    return Target::None;
}

const char* target_name(Target target) {
    for (const NamedTarget& t : kTargets)
        if (t.target == target) return t.name;
    return "NONE";
}

int vk_from_name(const std::string& raw) {
    const std::string n = upper(raw);
    if (n.size() == 1 && n[0] >= 'A' && n[0] <= 'Z') return n[0];
    if (n.size() == 1 && n[0] >= '0' && n[0] <= '9') return n[0];
    if (n.size() >= 2 && n[0] == 'F' && std::all_of(n.begin() + 1, n.end(), [](char c) { return c >= '0' && c <= '9'; })) {
        const int f = std::atoi(n.c_str() + 1);
        if (f >= 1 && f <= 12) return 0x6F + f;
    }
    if (n.size() == 7 && n.compare(0, 6, "NUMPAD") == 0 && n[6] >= '0' && n[6] <= '9') return 0x60 + (n[6] - '0');
    static const struct { const char* name; int vk; } kNames[] = {
        {"BACKSPACE", 0x08}, {"TAB", 0x09}, {"ENTER", 0x0D}, {"ESC", 0x1B}, {"SPACE", 0x20}, {"PAGEUP", 0x21},
        {"PAGEDOWN", 0x22}, {"END", 0x23}, {"HOME", 0x24}, {"LEFT", 0x25}, {"UP", 0x26}, {"RIGHT", 0x27},
        {"DOWN", 0x28}, {"INSERT", 0x2D}, {"DELETE", 0x2E}, {"LSHIFT", 0xA0}, {"RSHIFT", 0xA1}, {"LCTRL", 0xA2},
        {"RCTRL", 0xA3}, {"LALT", 0xA4}, {"RALT", 0xA5},
    };
    for (const auto& e : kNames)
        if (n == e.name) return e.vk;
    return -1;
}

bool PadConfig::parse(const std::string& text, std::vector<std::string>& errors) {
    *this = PadConfig{};
    errors.clear();
    std::istringstream in(text);
    std::string raw;
    int number = 0;
    auto bad = [&](const std::string& why) { errors.push_back("linha " + std::to_string(number) + ": " + why); };
    while (std::getline(in, raw)) {
        ++number;
        const size_t hash = raw.find('#');
        const std::string line = trim(hash == std::string::npos ? raw : raw.substr(0, hash));
        if (line.empty()) continue;
        const size_t eq = line.find('=');
        if (eq == std::string::npos) { bad("falta '='"); continue; }
        const std::string lhs = trim(line.substr(0, eq)), rhs = trim(line.substr(eq + 1));
        std::istringstream words(lhs);
        std::string kind, name, extra;
        words >> kind >> name;
        if (words >> extra) { bad("texto sobrando antes do '='"); continue; }
        kind = upper(kind);
        if (name.empty()) {  // "deadzone = 0.3"
            char* end = nullptr;
            const double value = std::strtod(rhs.c_str(), &end);
            if (rhs.empty() || *end) { bad("valor numérico inválido"); continue; }
            if (upper(kind) == "DEADZONE") {
                if (value < 0 || value >= 1) bad("deadzone deve estar em [0, 1)");
                else deadzone = value;
            } else if (upper(kind) == "TRIGGER_THRESHOLD") {
                if (value < 0 || value > 255) bad("trigger_threshold deve estar em [0, 255]");
                else trigger_threshold = int(value);
            } else {
                bad("chave desconhecida '" + kind + "'");
            }
            continue;
        }
        const Target target = target_from_name(rhs);
        if (target == Target::None) { bad("destino desconhecido '" + rhs + "'"); continue; }
        if (kind == "KEY") {
            const int vk = vk_from_name(name);
            if (vk < 0) bad("tecla desconhecida '" + name + "'");
            else keys.push_back({vk, target});
        } else if (kind == "XINPUT") {
            const std::string u = upper(name);
            if (u == "LTRIGGER" || u == "RTRIGGER") {
                if (button_of(target) == 0 || pressure_index(button_of(target)) < 0) bad("gatilho precisa de um botão com pressão");
                else (u == "LTRIGGER" ? left_trigger : right_trigger) = target;
                continue;
            }
            const NamedMask* found = nullptr;
            for (const NamedMask& m : kXInputButtons)
                if (u == m.name) found = &m;
            if (!found) bad("botão XInput desconhecido '" + name + "'");
            else xinput_buttons.push_back({found->mask, target});
        } else {
            bad("tipo desconhecido '" + kind + "' (use key ou xinput)");
        }
    }
    return errors.empty();
}

namespace {

uint8_t stick_byte(double f) {  // f em [-1, 1]
    f = std::clamp(f, -1.0, 1.0);
    const long v = 128 + std::lround(f * (f < 0 ? 128.0 : 127.0));  // -1 -> 0, 0 -> 128, +1 -> 255
    return uint8_t(std::clamp<long>(v, 0, 255));
}

double apply_deadzone(int16_t raw, double deadzone) {
    const double f = std::clamp(raw / 32767.0, -1.0, 1.0);
    const double m = std::fabs(f);
    if (m <= deadzone) return 0.0;
    return std::copysign((m - deadzone) / (1.0 - deadzone), f);
}

}  // namespace

PadState map_inputs(const PadConfig& config, const std::vector<int>& keys_down, const XInputPad* pad) {
    PadState s;
    // Direções do teclado em cada stick: -1, 0 ou +1 (esquerda+direita se anulam).
    int lkx = 0, lky = 0, rkx = 0, rky = 0;
    auto press = [&](uint16_t button, int value) {
        s.buttons |= button;
        const int idx = pressure_index(button);
        if (idx >= 0) s.pressure[idx] = uint8_t(std::max<int>(s.pressure[idx], value));
    };
    for (const auto& b : config.keys) {
        if (std::find(keys_down.begin(), keys_down.end(), b.vk) == keys_down.end()) continue;
        switch (b.target) {
            case Target::LStickUp: --lky; break;
            case Target::LStickDown: ++lky; break;
            case Target::LStickLeft: --lkx; break;
            case Target::LStickRight: ++lkx; break;
            case Target::RStickUp: --rky; break;
            case Target::RStickDown: ++rky; break;
            case Target::RStickLeft: --rkx; break;
            case Target::RStickRight: ++rkx; break;
            default: press(button_of(b.target), 255); break;
        }
    }
    double lx = std::clamp(lkx, -1, 1), ly = std::clamp(lky, -1, 1);
    double rx = std::clamp(rkx, -1, 1), ry = std::clamp(rky, -1, 1);

    if (pad && pad->connected) {
        for (const auto& b : config.xinput_buttons) {
            if (!(pad->buttons & b.mask)) continue;
            switch (b.target) {
                case Target::LStickUp: ly = -1; break;
                case Target::LStickDown: ly = 1; break;
                case Target::LStickLeft: lx = -1; break;
                case Target::LStickRight: lx = 1; break;
                case Target::RStickUp: ry = -1; break;
                case Target::RStickDown: ry = 1; break;
                case Target::RStickLeft: rx = -1; break;
                case Target::RStickRight: rx = 1; break;
                default: press(button_of(b.target), 255); break;
            }
        }
        auto trigger = [&](Target t, uint8_t value) {
            if (value >= config.trigger_threshold && value > 0) press(button_of(t), value);
        };
        trigger(config.left_trigger, pad->lt);
        trigger(config.right_trigger, pad->rt);
        // O stick do controle vale se passar do teclado em módulo (o XInput tem Y para cima positivo).
        const double plx = apply_deadzone(pad->lx, config.deadzone), ply = -apply_deadzone(pad->ly, config.deadzone);
        const double prx = apply_deadzone(pad->rx, config.deadzone), pry = -apply_deadzone(pad->ry, config.deadzone);
        if (std::fabs(plx) > std::fabs(lx)) lx = plx;
        if (std::fabs(ply) > std::fabs(ly)) ly = ply;
        if (std::fabs(prx) > std::fabs(rx)) rx = prx;
        if (std::fabs(pry) > std::fabs(ry)) ry = pry;
    }
    s.lx = stick_byte(lx); s.ly = stick_byte(ly);
    s.rx = stick_byte(rx); s.ry = stick_byte(ry);
    return s;
}

}  // namespace jlh::input
