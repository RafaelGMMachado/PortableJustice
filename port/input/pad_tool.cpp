// pad_tool: mapeamento de entrada -> buffer do scePad.
//   pad_tool check-config <arquivo>
//   pad_tool encode <arquivo> <digital|analog|dualshock2> [keys=W,SPACE] [xbuttons=A,DPAD_UP] [lt=0] [rt=0]
//                   [lx=0] [ly=0] [rx=0] [ry=0]       (lx..ry em -32768..32767, como o XInput)
//   pad_tool live <arquivo> <digital|analog|dualshock2> [frames=60]   (lê teclado e XInput 0 ao vivo, 60 Hz)
// Imprime "buffer=<32 bytes em hexadecimal>" e um resumo dos botões apertados.
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include <thread>

#include "pad.hpp"

using namespace jlh::input;

namespace {

bool load_config(const std::string& path, PadConfig& config) {
    std::ifstream in(path);
    if (!in) {
        std::printf("erro nao-foi-possivel-abrir-config\n");
        return false;
    }
    std::stringstream text;
    text << in.rdbuf();
    std::vector<std::string> errors;
    if (!config.parse(text.str(), errors)) {
        for (const std::string& e : errors) std::printf("erro %s\n", e.c_str());
        return false;
    }
    return true;
}

bool parse_mode(const std::string& s, PadMode& mode) {
    if (s == "digital") mode = PadMode::Digital;
    else if (s == "analog") mode = PadMode::Analog;
    else if (s == "dualshock2") mode = PadMode::DualShock2;
    else return false;
    return true;
}

std::vector<std::string> split(const std::string& s) {
    std::vector<std::string> out;
    std::stringstream in(s);
    std::string item;
    while (std::getline(in, item, ',')) if (!item.empty()) out.push_back(item);
    return out;
}

void print_buffer(const PadState& state, PadMode mode) {
    uint8_t buffer[kPadBufferSize];
    encode_pad(state, mode, buffer);
    std::printf("buffer=");
    for (uint8_t b : buffer) std::printf("%02x", b);
    std::printf("\n");
}

}  // namespace

int main(int argc, char** argv) {
    const std::string cmd = argc > 1 ? argv[1] : "";
    if (cmd == "check-config" && argc == 3) {
        PadConfig config;
        if (!load_config(argv[2], config)) return 1;
        std::printf("ok keys=%zu xinput_buttons=%zu deadzone=%.2f trigger_threshold=%d\n", config.keys.size(),
                    config.xinput_buttons.size(), config.deadzone, config.trigger_threshold);
        return 0;
    }
    if ((cmd == "encode" || cmd == "live") && argc >= 4) {
        PadConfig config;
        PadMode mode;
        if (!load_config(argv[2], config)) return 1;
        if (!parse_mode(argv[3], mode)) {
            std::printf("erro modo-desconhecido\n");
            return 1;
        }
        std::vector<int> keys;
        XInputPad pad;
        bool have_pad = false;
        int frames = 60;
        for (int i = 4; i < argc; ++i) {
            const std::string arg = argv[i];
            const size_t eq = arg.find('=');
            if (eq == std::string::npos) { std::printf("erro argumento-invalido\n"); return 2; }
            const std::string key = arg.substr(0, eq), value = arg.substr(eq + 1);
            if (key == "keys") {
                for (const std::string& name : split(value)) {
                    const int vk = vk_from_name(name);
                    if (vk < 0) { std::printf("erro tecla-desconhecida %s\n", name.c_str()); return 2; }
                    keys.push_back(vk);
                }
            } else if (key == "xbuttons") {
                // usa o mesmo vocabulário de nomes do arquivo de configuração
                pad.connected = have_pad = true;
                for (const std::string& name : split(value)) {
                    PadConfig probe;
                    std::vector<std::string> errors;
                    probe.parse("xinput " + name + " = CROSS", errors);
                    if (!errors.empty() || probe.xinput_buttons.empty()) { std::printf("erro botao-xinput-desconhecido %s\n", name.c_str()); return 2; }
                    pad.buttons |= probe.xinput_buttons[0].mask;
                }
            } else if (key == "lt" || key == "rt" || key == "lx" || key == "ly" || key == "rx" || key == "ry") {
                pad.connected = have_pad = true;
                const long v = std::strtol(value.c_str(), nullptr, 0);
                if (key == "lt") pad.lt = uint8_t(v);
                else if (key == "rt") pad.rt = uint8_t(v);
                else if (key == "lx") pad.lx = int16_t(v);
                else if (key == "ly") pad.ly = int16_t(v);
                else if (key == "rx") pad.rx = int16_t(v);
                else pad.ry = int16_t(v);
            } else if (key == "frames") {
                frames = std::atoi(value.c_str());
            } else {
                std::printf("erro argumento-desconhecido %s\n", key.c_str());
                return 2;
            }
        }
        if (cmd == "encode") {
            print_buffer(map_inputs(config, keys, have_pad ? &pad : nullptr), mode);
            return 0;
        }
        for (int f = 0; f < frames; ++f) {
            poll_keyboard(keys);
            XInputPad live;
            const bool ok = poll_xinput(0, live);
            print_buffer(map_inputs(config, keys, ok ? &live : nullptr), mode);
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }
        return 0;
    }
    std::fprintf(stderr, "uso: pad_tool check-config|encode|live ... (ver o cabeçalho de pad_tool.cpp)\n");
    return 2;
}
