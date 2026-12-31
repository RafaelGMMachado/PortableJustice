#include "window.hpp"
#include "pace.hpp"

#include <algorithm>
#include <atomic>
#include <cstring>
#include <fstream>
#include <map>
#include <semaphore>
#include <sstream>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include <SDL3/SDL.h>

#include "../input/controllers.hpp"
#include "../input/pad.hpp"
#include "../input/players.hpp"
#include "console.hpp"
#include "disc.hpp"
#include "launch.hpp"
#include "options.hpp"
#include "sound.hpp"
#include "video.hpp"

extern "C" bool port_menu_open();  // menus.cpp
extern "C" int port_menu_player();

namespace jlh::app {
namespace {

SDL_Window* g_window;
void* g_native;  // a mesma, como o Direct3D a quer (HWND)
bool g_closed;
input::PadConfig g_configs[2];  // dos menus e do personagem
input::PadState g_pads[2][2];     // de cada jogador, nos menus e no personagem
bool g_present[2] = {true};
input::Players g_players;
std::map<int, ButtonStyle> g_buttons[2];
struct Scripted { input::PadState pads[2]; std::vector<int> keys; input::XInputPad raw; bool present = true; };
std::map<int, Scripted> g_script[2];
// O lugar da janela com a moldura e o tamanho da imagem dentro dela, fora da tela cheia e sem maximizar.
struct Place {
    int left, top, width, height;
    bool maximized;
    bool operator==(const Place&) const = default;
};
Place g_place, g_opened;                      // o de agora e o de quando abriu
bool g_escapeUsed;                            // o arquivo de controles deu outra função ao Esc
Settings g_settings;
std::vector<int> g_keys;                      // as teclas e o controle como estão, para escolher um botão nas opções
input::XInputPad g_rawPad;                    // o que está apertado em qualquer um deles
std::filesystem::path g_picked;               // o disco de PSP ou de Xbox escolhido; vazio: desistiu
bool g_pickXbox;                              // qual dos dois se pede
enum class Picker { closed, open, done };
std::atomic<Picker> g_picker;                 // a janela de escolher; quem responde é outra thread
bool g_pickedGood;
std::string g_optionsPrefix;                  // nos testes: onde gravar
bool g_full, g_enterHeld;                     // o Enter do Alt+Enter não vale como START

input::PadState padFrom(const std::string& text) {
    input::PadState pad;
    std::istringstream names(text);
    for (std::string name; std::getline(names, name, ',');) {
        using input::Target;
        const Target target = input::target_from_name(name);
        if (target == Target::None) fail("controller: unknown: %s", name.c_str());
        if (target >= Target::LStickUp) {
            const int which = static_cast<int>(target) - static_cast<int>(Target::LStickUp);
            uint8_t* const axis[] = {&pad.ly, &pad.ly, &pad.lx, &pad.lx, &pad.ry, &pad.ry, &pad.rx, &pad.rx};
            *axis[which] = which & 1 ? 255 : 0;
        } else {
            static const uint16_t kBits[] = {input::kSelect, input::kL3, input::kR3, input::kStart, input::kUp, input::kRight, input::kDown, input::kLeft,
                                             input::kL2, input::kR2, input::kL1, input::kR1, input::kTriangle, input::kCircle, input::kCross, input::kSquare};
            pad.buttons |= kBits[static_cast<int>(target) - 1];
        }
    }
    return pad;
}

void merge(input::XInputPad& into, const input::XInputPad& pad) {
    into.connected |= pad.connected, into.buttons |= pad.buttons, into.lt = std::max(into.lt, pad.lt), into.rt = std::max(into.rt, pad.rt);
}

ButtonStyle styleOf(input::Device device) {
    return device == input::Device::xbox ? ButtonStyle::xbox : device == input::Device::playstation ? ButtonStyle::playstation : ButtonStyle::keys;
}

void setFullScreen(bool full) {
    if (full == g_full || !SDL_SetWindowFullscreen(g_window, full)) return;
    SDL_SyncWindow(g_window);
    if (full) SDL_HideCursor();
    else SDL_ShowCursor();
    g_full = full;
}

void handle(const SDL_Event& event) {
    if (event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) g_closed = true;
    if (event.type != SDL_EVENT_KEY_DOWN) return;
    const SDL_Scancode key = event.key.scancode;
    const bool enter = (key == SDL_SCANCODE_RETURN || key == SDL_SCANCODE_KP_ENTER) && event.key.mod & SDL_KMOD_ALT && !(event.key.mod & SDL_KMOD_CTRL);
    if (!enter && key != SDL_SCANCODE_F11) return;
    g_enterHeld |= enter;
    if (!event.key.repeat) setFullScreen(!g_full);
}

void readControls(const std::filesystem::path& controls, input::PadConfig (&configs)[2]) {
    std::ifstream file(controls);
    std::stringstream text;
    text << file.rdbuf();
    if (!file) fail("controls: could not open %s", controls.string().c_str());
    // Uma cópia do texto para cada lado, com as linhas do outro em branco: o número da linha nos erros continua certo.
    std::string sides[2], line;
    for (int only = -1; std::getline(text, line);) {
        const std::string name = line.substr(0, line.find_last_not_of(" \t\r") + 1);
        const bool title = !name.empty() && name[0] == '[';
        if (title) only = name == "[menus]" ? 0 : name == "[heroes]" || name == "[personagens]" ? 1 : (fail("controls: unknown: %s", name.c_str()), -1);
        for (int side = 0; side < 2; ++side) sides[side] += (title || (only >= 0 && only != side) ? "" : line) + "\n";
    }
    for (int side = 0; side < 2; ++side) {
        std::vector<std::string> errors;
        if (!configs[side].parse(sides[side], errors)) fail("controls: %s", errors[0].c_str());
    }
}

bool checkPicked() { return (g_pickXbox ? checkMovies : checkExtras)(g_picked).empty(); }

// Em outra thread, com o jogo andando atrás: conferir o disco demora.
void SDLCALL pickedDisc(void*, const char* const* files, int) {
    if (files && *files) g_picked = std::u8string(reinterpret_cast<const char8_t*>(*files)), g_pickedGood = checkPicked();
    g_picker = Picker::done;
}

void pickDisc() {
    static constexpr SDL_DialogFileFilter kXbox = {"Xbox disc image (*.iso)", "iso"}, kPsp = {"PSP disc image (*.iso)", "iso"};  // o SDL os lê depois daqui
    g_picked.clear(), g_pickedGood = false, g_picker = Picker::open;
    const SDL_PropertiesID ask = SDL_CreateProperties();
    SDL_SetPointerProperty(ask, SDL_PROP_FILE_DIALOG_FILTERS_POINTER, const_cast<SDL_DialogFileFilter*>(g_pickXbox ? &kXbox : &kPsp));
    SDL_SetNumberProperty(ask, SDL_PROP_FILE_DIALOG_NFILTERS_NUMBER, 1);
    SDL_SetPointerProperty(ask, SDL_PROP_FILE_DIALOG_WINDOW_POINTER, g_window);
    SDL_SetStringProperty(ask, SDL_PROP_FILE_DIALOG_TITLE_STRING, g_pickXbox ? "Justice League Heroes (Xbox)" : "Justice League Heroes (PSP)");
    SDL_ShowFileDialogWithProperties(SDL_FILEDIALOG_OPENFILE, pickedDisc, nullptr, ask);
    SDL_DestroyProperties(ask);
}

std::string utf8(const std::filesystem::path& path) {
    const std::u8string text = path.u8string();
    return {text.begin(), text.end()};
}

void escapeUsed() {
    g_escapeUsed = false;
    for (const auto& config : g_configs)
        for (const auto& key : config.keys) g_escapeUsed |= key.vk == input::kKeyEscape;
}

}  // namespace

// Sozinha a imagem vai até 21:9, com os lados desfocados numa tela ainda mais larga; 32:9 é para quem escolhe.
double Video::wanted() const { return widest ? std::clamp(widest, 4.0 / 3, 32.0 / 9) : std::clamp(windowAspect(), 4.0 / 3, 64.0 / 27); }

// O que não espera a página fechar. A janela e os quadros por segundo seguem g_settings (chooseRate).
static void show(const Settings& now) {
    if (now.sharpness != g_video.sharpness) g_video.gs->run([sharpness = now.sharpness](gs::Gs&) { g_video.backend->setSharpness(sharpness); });
    g_video.sharpness = now.sharpness, g_video.trail = now.trail, port_heat = now.heat, g_video.lighting = now.lighting;
    setVoiceVolume(now.voice);
}

void useSettings(const Settings& settings) {
    g_settings = settings;
    g_video.widest = settings.widest;
    show(settings);
}

Options openOptions(Options::Page page) {
    input::PadConfig usual[2] = {g_configs[0], g_configs[1]};
    const std::filesystem::path file = g_optionsPrefix.empty() ? usualControls() : "port/input/controls_default.cfg";
    if (!file.empty()) readControls(file, usual);
    if (g_window) g_settings.fullScreen = g_full;
    Options options(page, g_settings, g_configs[1], g_configs[0], usual[1], usual[0]);
    options.extras = hasExtras(), options.movies = hasMovies();
    const ButtonStyle style = g_settings.buttons == ButtonStyle::automatic ? styleOf(g_players.used(port_menu_player())) : g_settings.buttons;
    options.sony = style == ButtonStyle::playstation || style == ButtonStyle::ps2;
    if (g_video.packs) options.packs = textures::Packs::arrange(g_video.packs->found(), g_settings.packs);
    return options;
}

void updateOptions(Options& options, uint32_t menu, uint32_t held) {
    const bool full = options.settings.fullScreen;
    const std::string packs = options.settings.packs;
    options.update(g_keys, g_rawPad, menu, held);
    if (options.picking) {
        if (!g_window) g_pickXbox = options.xbox, options.picked(utf8(g_picked), !g_picked.empty() && checkPicked());
        else if (g_picker == Picker::closed) g_pickXbox = options.xbox, pickDisc();
        else if (g_picker == Picker::done) g_picker = Picker::closed, options.picked(utf8(g_picked), g_pickedGood);
    }
    show(options.settings);
    if (options.settings.packs != packs) g_video.gs->run([chosen = options.settings.packs](gs::Gs&) { g_video.packs->choose(chosen); });
    if (!g_window) return;
    if (options.settings.fullScreen != full) setFullScreen(options.settings.fullScreen);
    options.settings.fullScreen = g_full;  // Alt+Enter também vale com a página aberta
}

void keepOptions(const Options& options) {
    g_closed |= options.leave;
    useSettings(options.settings);
    if (g_optionsPrefix.empty()) g_buttons[0] = {{0, g_settings.buttons}};
    const std::string before = controlsText(g_configs[1], g_configs[0]), now = controlsText(options.configs[1], options.configs[0]);
    if (now != before) g_configs[0] = options.configs[0], g_configs[1] = options.configs[1], escapeUsed(), buttonsChanged();
    if (!g_optionsPrefix.empty()) {
        std::ofstream(g_optionsPrefix + "controls.cfg", std::ios::binary) << now;
        std::ofstream(g_optionsPrefix + "settings.txt", std::ios::binary) << settingsText(kSettingsText, g_settings);
        input::PadConfig again[2];
        readControls(g_optionsPrefix + "controls.cfg", again);
        if (controlsText(again[1], again[0]) != now) fail("the controls do not read back the same");
    } else if (!saveOptions(g_settings, now != before ? &g_configs[1] : nullptr, &g_configs[0])) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_WARNING, "Portable Justice", "Could not write the options. They only last until the game is closed.", g_window);
    }
}

void keepOptionsIn(const char* prefix) { g_optionsPrefix = prefix; }
void pickIn(const std::filesystem::path& disc) { g_picked = disc; }
bool leaving() { return g_closed; }

void loadControls(const std::filesystem::path& controls) {
    readControls(controls, g_configs);
    escapeUsed();
}

void chooseButtons(ButtonStyle style, int frame, int player) { g_buttons[player][frame] = style; }

// A espessura da moldura em cima e à esquerda: o arquivo guarda o canto dela, e o SDL dá o da imagem.
static std::pair<int, int> windowEdge() {
    int top = 0, left = 0;
    SDL_GetWindowBordersSize(g_window, &top, &left, nullptr, nullptr);
    return {left, top};
}

// O SDL só diz o lugar de agora: o de antes de maximizar, de minimizar ou da tela cheia é o último visto fora delas.
static void watchPlace() {
    const SDL_WindowFlags state = SDL_GetWindowFlags(g_window);
    if (g_full || state & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MINIMIZED)) return;
    g_place.maximized = state & SDL_WINDOW_MAXIMIZED;
    if (g_place.maximized) return;
    const auto [left, top] = windowEdge();
    SDL_GetWindowPosition(g_window, &g_place.left, &g_place.top);
    SDL_GetWindowSize(g_window, &g_place.width, &g_place.height);
    g_place.left -= left, g_place.top -= top;
}

void keepWindow() {
    if (!g_window || g_place == g_opened) return;
    g_settings.left = g_place.left, g_settings.top = g_place.top, g_settings.placed = true, g_settings.maximized = g_place.maximized;
    // Uma janela menor que isto o arquivo recusaria na volta.
    g_settings.width = std::max(g_place.width, 320), g_settings.height = std::max(g_place.height, 240);
    saveWindow(g_settings);
}

// Se dá para ver, em alguma tela, um pedaço da barra do título de uma janela neste lugar.
static bool onScreen(const SDL_Rect& title) {
    int count = 0;
    SDL_DisplayID* const screens = SDL_GetDisplays(&count);
    bool seen = false;
    for (int i = 0; i < count; ++i) {
        SDL_Rect area;
        seen |= SDL_GetDisplayBounds(screens[i], &area) && SDL_HasRectIntersection(&area, &title);
    }
    SDL_free(screens);
    return seen;
}

void openWindow(const std::filesystem::path& controls, const Settings& settings) {
    loadControls(controls);
    SDL_SetHint(SDL_HINT_WINDOWS_INTRESOURCE_ICON, "1");  // port/app/icon.rc
    input::open_devices();
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) fail("the window did not open: %s", SDL_GetError());
    g_window = SDL_CreateWindow("Portable Justice", settings.width, settings.height, SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN);
    if (!g_window) fail("the window did not open: %s", SDL_GetError());
    g_native = SDL_GetPointerProperty(SDL_GetWindowProperties(g_window), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
    if (!g_native) fail("the window has no HWND");
    const auto [left, top] = windowEdge();
    if (settings.placed && onScreen({settings.left, settings.top, settings.width + 2 * left, std::max(top, 1)}))  // aquela tela pode não estar mais ligada
        SDL_SetWindowPosition(g_window, settings.left + left, settings.top + top);
    watchPlace();  // o lugar para onde uma janela maximizada volta
    if (settings.maximized) SDL_MaximizeWindow(g_window);  // antes de aparecer: depois, o Linux pode desfazer
    SDL_ShowWindow(g_window);
    SDL_SyncWindow(g_window);
    watchPlace();
    g_opened = g_place;
    SDL_DisableScreenSaver();  // quem joga no controle não mexe no mouse
    setFullScreen(settings.fullScreen);
}

bool windowOpen() {
    for (SDL_Event event; SDL_PollEvent(&event);) handle(event);
    watchPlace();
    return !g_closed;
}

double windowAspect() {
    int width = 0, height = 0;
    return g_window && SDL_GetWindowSizeInPixels(g_window, &width, &height) && height > 0 ? static_cast<double>(width) / height : 0;
}

// Quantas imagens por segundo a tela em que a janela está mostra.
double screenRate() {
    const SDL_DisplayMode* const mode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(g_window));
    return mode && mode->refresh_rate > 1 ? mode->refresh_rate : 60;
}

// Liga ou desliga os quadros entre os passos, conforme as opções e a tela. Até 60 não há o que pôr entre eles, e quem dá o ritmo é o jogo.
void chooseRate() {
    static int frame = 0;
    static double screen = 60;
    static gs::Sync sync = gs::Sync::none;
    if (frame++ % 30 == 0) screen = screenRate();  // a janela pode ir para outra tela
    double rate = !g_settings.rate ? screen : g_settings.rate < 0 ? 0 : g_settings.rate;  // 0: sem limite
    if (SDL_GetWindowFlags(g_window) & SDL_WINDOW_MINIMIZED) rate = 60;  // minimizada, a placa não trabalha à toa
    const bool byScreen = g_settings.vsync && (!rate || rate >= screen);                  // é a tela que segura cada imagem
    if (byScreen) rate = screen;
    const bool wanted = !rate || rate > 62;
    const gs::Sync now = !g_settings.vsync ? gs::Sync::tear : wanted ? gs::Sync::wait : gs::Sync::none;
    if (now != std::exchange(sync, now)) g_video.gs->run([now](gs::Gs&) { g_video.backend->setSync(now); });
    if (wanted == g_video.gs->smooth()) return g_video.gs->setRate(rate, byScreen);
    if (wanted) g_video.gs->startSmooth({rate, [](gs::Gs& gs, const gs::Region& shown, gs::Fit fit) { gs.present(g_native, shown, fit); }, {}, byScreen});
    else g_video.gs->stopSmooth();
}

void presentFrame() {
    // No máximo dois quadros na fila, para o controle não ficar para trás.
    static std::counting_semaphore<2> waiting(2);
    const bool smooth = g_video.gs->smooth();
    if (!smooth) {
        waiting.acquire();
        g_video.gs->run([region = g_video.shownRegion(), fit = g_video.fit()](gs::Gs& gs) {
            gs.present(g_native, region, fit);
            waiting.release();
        });
    }

    static const int64_t rate = static_cast<int64_t>(SDL_GetPerformanceFrequency());
    const auto clock = [] { return static_cast<int64_t>(SDL_GetPerformanceCounter()); };
    int64_t now = clock();
    static Pace pace(rate, now);
    g_video.steps = pace.next(now);
    if (smooth) g_video.gs->endFrame(g_video.drawn.x1 ? g_video.drawn : g_video.shownRegion(), g_video.fit(), pace.due());
    g_video.drawn = {};
    chooseRate();
    while (now = clock(), now < pace.due()) {
        if ((pace.due() - now) * 1000 / rate > 2) SDL_Delay(1);
        else std::this_thread::yield();
    }
}

void scriptPad(const char* script, int player) {
    std::istringstream in(script);
    for (std::string step; in >> step;) {
        const size_t colon = step.find(':');
        const std::string both = colon == std::string::npos ? "" : step.substr(colon + 1);
        Scripted& now = g_script[player][std::stoi(step)];
        now.raw.connected = true;
        if (both == "-") {  // o controle caiu
            now.present = now.raw.connected = false;
            continue;
        }
        if (both[0] == '@') {  // uma tecla (@P) ou os botões do XInput (@#1000) como estão no PC, só para as opções
            if (both[1] == '#') now.raw.buttons = static_cast<uint16_t>(std::strtoul(both.c_str() + 2, nullptr, 16));
            else if (both == "@LT") now.raw.lt = 255;
            else if (both == "@RT") now.raw.rt = 255;
            else now.keys = {input::vk_from_name(both.substr(1))};
            continue;
        }
        const size_t bar = both.find('|');
        now.pads[0] = padFrom(both.substr(0, bar)), now.pads[1] = padFrom(bar == std::string::npos ? both : both.substr(bar + 1));
    }
}

static void readDevices() {
    std::vector<int> keys;
    input::poll_keyboard(keys);  // nenhuma, se a janela não está em foco
    g_enterHeld = g_enterHeld && std::binary_search(keys.begin(), keys.end(), input::kKeyEnter);
    if (g_enterHeld) std::erase(keys, input::kKeyEnter);
    if (SDL_GetModState() & SDL_KMOD_ALT) std::erase(keys, input::kKeyTab);  // Alt+Tab é do Windows
    const std::vector<input::Controller> found = input::poll_controllers();
    const bool escaping = std::binary_search(keys.begin(), keys.end(), input::kKeyEscape);
    bool byKey = escaping;
    for (const auto& config : g_configs)
        for (const auto& key : config.keys) byKey |= std::binary_search(keys.begin(), keys.end(), key.vk);
    g_players.update(found, !keys.empty(), byKey, g_settings.padSecond);
    g_keys = keys, g_rawPad = {};
    for (const input::Controller& one : found) merge(g_rawPad, one.pad);
    for (int player = 0; player < 2; ++player) {
        g_present[player] = g_players.present(player);
        for (int side = 0; side < 2; ++side) g_pads[player][side] = input::map_inputs(g_configs[side], player ? std::vector<int>() : keys, g_players.pad(player));
    }
    // Esc: volta num menu, e fora dele pausa. O que valia ao apertar vale até soltar.
    static uint16_t escape = 0;
    if (g_escapeUsed || !escaping) escape = 0;
    else if (!escape) escape = port_menu_open() ? input::kTriangle : input::kStart;
    g_pads[0][0].buttons |= escape;
}

void nextPad(int frame) {
    const bool scripted = !g_script[0].empty() || !g_script[1].empty();
    if (g_window && !scripted) readDevices();
    bool changed = false;
    for (int player = 0; player < 2; ++player)
        if (const auto at = g_script[player].find(frame); at != g_script[player].end()) {
            const Scripted& now = at->second;
            g_present[player] = now.present, g_pads[player][0] = now.pads[0], g_pads[player][1] = now.pads[1];
            if (!changed) g_keys.clear(), g_rawPad = {};
            g_keys.insert(g_keys.end(), now.keys.begin(), now.keys.end()), merge(g_rawPad, now.raw), changed = true;
        }
    const auto chosen = [&](int player) {
        const auto& all = g_buttons[player && !g_buttons[1].empty()];
        const auto next = all.upper_bound(frame);
        return next == all.begin() ? ButtonStyle::automatic : std::prev(next)->second;
    };
    const auto last = [&](int player) { return g_window && !scripted ? styleOf(g_players.used(player)) : ButtonStyle::automatic; };
    // Os textos são dos dois jogadores: valem os botões do 1, ou os de quem abriu o menu.
    const ButtonStyle style = chosen(0);
    showButtons(style == ButtonStyle::automatic ? last(port_menu_player()) : style, g_configs[1], g_configs[0]);
    for (int player = 0; player < 2; ++player) {
        ButtonStyle own = chosen(player);
        if (own == ButtonStyle::automatic || (player && own == ButtonStyle::keys)) own = last(player);
        if (player && own == ButtonStyle::keys) own = ButtonStyle::ps2;  // o teclado é só do 1: sem controle nenhum até aqui, fica a palavra
        showWords(player, buttonWord(input::Target::Start, own, g_configs[0]), buttonWord(input::Target::Select, own, g_configs[0]));
    }
}

void vibratePad(int port, bool small, uint8_t big) {
    if (g_window) input::vibrate(g_players.id(port), small, big);
}

void stopPads() {  // o controle não para sozinho
    if (!g_window) return;
    for (int port = 0; port < 2; ++port) vibratePad(port, false, 0);
    SDL_Delay(50);  // alguns são escritos em outra thread
}

// Os botões (1 = apertado), os quatro eixos e a pressão de dois botões.
bool readGamePad(int port, bool hero, uint8_t out[8]) {
    std::memset(out + 2, 0x80, 4);
    if (!g_present[port]) return false;
    uint8_t raw[input::kPadBufferSize];
    input::encode_pad(g_pads[port][hero], input::PadMode::DualShock2, raw);
    const uint16_t buttons = static_cast<uint16_t>(~(raw[2] << 8 | raw[3]));
    std::memcpy(out, &buttons, 2);
    out[4] = raw[4], out[5] = raw[5], out[2] = raw[6], out[3] = raw[7];
    out[6] = raw[16], out[7] = raw[17];
    return true;
}

}  // namespace jlh::app
