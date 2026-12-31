// pad_tool: mapeamento de entrada -> buffer do scePad.
//   pad_tool check-config <arquivo>
//   pad_tool encode <arquivo> <digital|analog|dualshock2> [keys=W,SPACE] [xbuttons=A,DPAD_UP] [lt=0] [rt=0]
//                   [lx=0] [ly=0] [rx=0] [ry=0]       (lx..ry em -32768..32767, como o XInput)
//   pad_tool live <arquivo> <digital|analog|dualshock2> [frames=60]   (lê o teclado, com a janelinha dele em foco, e o primeiro controle ao vivo, 60 Hz)
//   pad_tool controllers [segundos=5]                 (os controles ligados e o que está apertado neles)
//   pad_tool virtual <xbox|ds4|ds5> [b<N>] [a<N>=<V>] ...   (um controle de mentira do SDL, com estes botões e eixos, nos números do SDL)
//   pad_tool players <passo> ...                      (de quem é cada controle; cada passo é uma leitura, com itens separados por vírgula:
//       x0 ou x0=1000 um controle de Xbox e os botões dele, s100=... um de PlayStation, k uma tecla do jogo, o outra tecla,
//       2 o controle único é do jogador 2; "*N" no fim repete o passo)
// Imprime "buffer=<32 bytes em hexadecimal>" e um resumo dos botões apertados.
#include <SDL3/SDL.h>

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include <thread>

#include "controllers.hpp"
#include "pad.hpp"
#include "players.hpp"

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

void print_pad(const XInputPad& pad) {
    std::printf("buttons=%04x lt=%d rt=%d lx=%d ly=%d rx=%d ry=%d\n", pad.buttons, pad.lt, pad.rt, pad.lx, pad.ly, pad.rx, pad.ry);
}

void print_players(const Players& players) {
    static const char* const kDevices[] = {"keyboard", "xbox", "playstation"};
    for (int i = 0; i < 2; ++i)
        std::printf("%d/%s/%s%s", players.id(i), kDevices[int(players.used(i))], players.present(i) ? "on" : "off", i ? "\n" : " ");
}

void play(Players& players, std::string step) {
    int times = 1;
    if (const size_t star = step.find('*'); star != std::string::npos) times = std::atoi(step.c_str() + star + 1), step.resize(star);
    std::vector<Controller> found;
    bool any = false, game = false, second = false;
    for (const std::string& item : split(step)) {
        if (item == "k") any = game = true;
        else if (item == "o") any = true;
        else if (item == "2") second = true;
        else {
            const size_t eq = item.find('=');
            Controller one{std::atoi(item.c_str() + 1), item[0] == 's' ? Device::playstation : Device::xbox, {}};
            one.pad.connected = true;
            if (eq != std::string::npos) one.pad.buttons = uint16_t(std::strtoul(item.c_str() + eq + 1, nullptr, 16));
            found.push_back(one);
        }
    }
    while (times--) players.update(found, any, game, second);
}

int play_virtual(const std::string& kind, char** first, char** last) {
    open_devices();
    SDL_VirtualJoystickDesc about;
    SDL_INIT_INTERFACE(&about);
    about.type = SDL_JOYSTICK_TYPE_GAMEPAD, about.naxes = SDL_GAMEPAD_AXIS_COUNT, about.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    about.vendor_id = kind == "xbox" ? 0x045E : 0x054C, about.product_id = kind == "xbox" ? 0x028E : kind == "ds4" ? 0x09CC : 0x0CE6;
    about.Rumble = [](void*, Uint16 low, Uint16 high) { return std::printf("rumble=%04x,%04x\n", low, high), true; };
    const SDL_JoystickID id = SDL_AttachVirtualJoystick(&about);
    SDL_Joystick* const stick = SDL_OpenJoystick(id);
    if (!stick) return std::printf("erro %s\n", SDL_GetError()), 1;
    poll_controllers(), SDL_PumpEvents(), SDL_UpdateGamepads();  // tudo solto: o SDL toma o primeiro valor de cada eixo como o de repouso
    for (; first != last; ++first) {
        const std::string item = *first;
        const size_t eq = item.find('=');
        if (item[0] == 'b') SDL_SetJoystickVirtualButton(stick, std::atoi(item.c_str() + 1), true);
        else SDL_SetJoystickVirtualAxis(stick, std::atoi(item.c_str() + 1), Sint16(std::atoi(item.c_str() + eq + 1)));
    }
    SDL_PumpEvents(), SDL_UpdateGamepads();
    for (const Controller& one : poll_controllers())
        if (one.id == int(id)) std::printf("%s ", one.kind == Device::xbox ? "xbox" : "playstation"), print_pad(one.pad);
    vibrate(int(id), true, 90), vibrate(int(id), false, 0);
    SDL_DetachVirtualJoystick(id), SDL_PumpEvents();
    for (const Controller& one : poll_controllers())
        if (one.id == int(id)) std::printf("ainda ligado\n");
    return 0;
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
    if (cmd == "controllers") {
        const int seconds = argc > 2 ? std::atoi(argv[2]) : 5;
        open_devices();
        for (int f = 0; f < seconds * 60; ++f) {
            SDL_PumpEvents();
            const std::vector<Controller> found = poll_controllers();
            if (f % 30 == 0) std::printf("%zu controles\n", found.size());
            for (const Controller& one : found)
                if (f % 30 == 0) std::printf("  %d %s ", one.id, one.kind == Device::xbox ? "xbox" : "playstation"), print_pad(one.pad);
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }
        return 0;
    }
    if (cmd == "virtual" && argc >= 3) return play_virtual(argv[2], argv + 3, argv + argc);
    if (cmd == "players") {
        Players players;
        for (int i = 2; i < argc; ++i) play(players, argv[i]), print_players(players);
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
        open_devices();
        if (SDL_InitSubSystem(SDL_INIT_VIDEO)) SDL_CreateWindow("pad_tool", 320, 120, 0);  // sem janela, o SDL não vê o teclado
        for (int f = 0; f < frames; ++f) {
            SDL_PumpEvents();
            poll_keyboard(keys);
            const std::vector<Controller> found = poll_controllers();
            print_buffer(map_inputs(config, keys, found.empty() ? nullptr : &found[0].pad), mode);
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }
        return 0;
    }
    std::fprintf(stderr, "uso: pad_tool check-config|encode|live|controllers|virtual|players ... (ver o cabeçalho de pad_tool.cpp)\n");
    return 2;
}
