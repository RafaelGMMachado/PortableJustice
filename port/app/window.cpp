#include "window.hpp"
#include "pace.hpp"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <map>
#include <semaphore>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include <windows.h>
#include <commdlg.h>
#include <objbase.h>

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

HWND g_window;
bool g_closed;
input::PadConfig g_configs[2];  // dos menus e do personagem
input::PadState g_pads[2][2];     // de cada jogador, nos menus e no personagem
bool g_present[2] = {true};
input::Players g_players;
std::map<int, ButtonStyle> g_buttons[2];
struct Scripted { input::PadState pads[2]; std::vector<int> keys; input::XInputPad raw; bool present = true; };
std::map<int, Scripted> g_script[2];
WINDOWPLACEMENT g_place = {sizeof g_place};  // da janela, para voltar da tela cheia
bool g_escapeUsed;                            // o arquivo de controles deu outra função ao Esc
Settings g_settings;
std::vector<int> g_keys;                      // as teclas e o controle como estão, para escolher um botão nas opções
input::XInputPad g_rawPad;                    // o que está apertado em qualquer um deles
std::filesystem::path g_picked;               // o disco de PSP ou de Xbox escolhido; vazio: desistiu
bool g_pickXbox;                              // qual dos dois se pede
HANDLE g_picker;                              // a thread da janela de escolher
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
    if (full == g_full) return;
    if (full) {
        MONITORINFO monitor = {sizeof monitor};
        if (!GetWindowPlacement(g_window, &g_place) || !GetMonitorInfoA(MonitorFromWindow(g_window, MONITOR_DEFAULTTONEAREST), &monitor)) return;
        const RECT& area = monitor.rcMonitor;
        SetWindowLongA(g_window, GWL_STYLE, WS_POPUP | WS_VISIBLE);
        SetWindowPos(g_window, HWND_TOP, area.left, area.top, area.right - area.left, area.bottom - area.top, SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
    } else {
        SetWindowLongA(g_window, GWL_STYLE, WS_OVERLAPPEDWINDOW | WS_VISIBLE);
        SetWindowPlacement(g_window, &g_place);
        SetWindowPos(g_window, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
    }
    g_full = full;
}

LRESULT CALLBACK handle(HWND window, UINT message, WPARAM first, LPARAM second) {
    if (message == WM_CLOSE) return g_closed = true, 0;
    if (message == WM_ERASEBKGND) return 1;
    if (message == WM_DEVICECHANGE) input::controllers_changed();
    const bool pressed = !(second & 1 << 30);
    if ((message == WM_SYSKEYDOWN && first == VK_RETURN) || (message == WM_KEYDOWN && first == VK_F11)) {
        g_enterHeld |= first == VK_RETURN;
        if (pressed) setFullScreen(!g_full);
        return 0;
    }
    if (message == WM_KEYDOWN && first == VK_ESCAPE) {
        return 0;
    }
    if (message == WM_SYSCHAR && first == VK_RETURN) return 0;                 // senão o Windows apita
    if (message == WM_SYSCOMMAND && (first & 0xFFF0) == SC_KEYMENU) return 0;  // Alt sozinho pararia o jogo no menu da janela
    if (message == WM_SETCURSOR && LOWORD(second) == HTCLIENT && g_full) return SetCursor(nullptr), 1;
    return DefWindowProcA(window, message, first, second);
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

// Em outra thread, com o jogo andando atrás: a janela do Windows precisa de pilha e de contas que a do jogo não tem.
DWORD WINAPI pickDisc(void* good) {
    wchar_t name[4096] = {};
    OPENFILENAMEW ask = {sizeof ask};
    ask.hwndOwner = g_window, ask.lpstrFile = name, ask.nMaxFile = static_cast<DWORD>(std::size(name));
    ask.lpstrFilter = g_pickXbox ? L"Xbox disc image (*.iso)\0*.iso\0" : L"PSP disc image (*.iso)\0*.iso\0";
    ask.lpstrTitle = g_pickXbox ? L"Justice League Heroes (Xbox)" : L"Justice League Heroes (PSP)";
    ask.Flags = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR | OFN_DONTADDTORECENT;
    const HRESULT ready = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (GetOpenFileNameW(&ask)) g_picked = name, *static_cast<bool*>(good) = checkPicked();
    if (SUCCEEDED(ready)) CoUninitialize();
    return 0;
}

std::string utf8(const std::filesystem::path& path) {
    const std::u8string text = path.u8string();
    return {text.begin(), text.end()};
}

void escapeUsed() {
    g_escapeUsed = false;
    for (const auto& config : g_configs)
        for (const auto& key : config.keys) g_escapeUsed |= key.vk == VK_ESCAPE;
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
        static bool good;
        if (!g_picker) g_pickXbox = options.xbox;
        if (!g_window) good = !g_picked.empty() && checkPicked();
        else if (!g_picker) g_picked.clear(), good = false, g_picker = CreateThread(nullptr, 0, pickDisc, &good, 0, nullptr);
        if (!g_picker || WaitForSingleObject(g_picker, 0) == WAIT_OBJECT_0) {
            if (g_picker) CloseHandle(std::exchange(g_picker, nullptr));
            options.picked(utf8(g_picked), good);
        }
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
        MessageBoxW(g_window, L"Could not write the options. They only last until the game is closed.", L"Portable Justice", MB_OK | MB_ICONWARNING);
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

constexpr DWORD kFrame = WS_OVERLAPPEDWINDOW;
// O lugar da janela, fora da tela cheia, como o Windows o guarda (sem a barra de tarefas): quem lê e quem grava usam o mesmo.
struct Place { RECT area; bool maximized; };
static Place windowPlace() {
    WINDOWPLACEMENT place = g_place;
    if (!g_full) GetWindowPlacement(g_window, &place);
    return {place.rcNormalPosition, place.showCmd == SW_SHOWMAXIMIZED || (place.showCmd == SW_SHOWMINIMIZED && (place.flags & WPF_RESTORETOMAXIMIZED))};
}
static Place g_opened;
void keepWindow() {
    if (!g_window) return;
    const auto [now, maximized] = windowPlace();
    if (EqualRect(&now, &g_opened.area) && maximized == g_opened.maximized) return;
    RECT edge = {};
    AdjustWindowRect(&edge, kFrame, FALSE);
    g_settings.left = now.left, g_settings.top = now.top, g_settings.placed = true, g_settings.maximized = maximized;
    // Uma janela menor que isto o arquivo recusaria na volta.
    g_settings.width = std::max<int>(now.right - now.left - (edge.right - edge.left), 320), g_settings.height = std::max<int>(now.bottom - now.top - (edge.bottom - edge.top), 240);
    saveWindow(g_settings);
}

void openWindow(const std::filesystem::path& controls, const Settings& settings) {
    SetProcessDPIAware();  // senão o Windows amplia a imagem pronta
    loadControls(controls);
    WNDCLASSA kind = {};
    kind.lpfnWndProc = handle;
    kind.hInstance = GetModuleHandleA(nullptr);
    kind.hCursor = LoadCursorA(nullptr, reinterpret_cast<LPCSTR>(IDC_ARROW));
    kind.hIcon = LoadIconA(kind.hInstance, MAKEINTRESOURCEA(1));  // port/app/icon.rc
    kind.lpszClassName = "JLH";
    RegisterClassA(&kind);
    RECT area = {0, 0, settings.width, settings.height};
    AdjustWindowRect(&area, kFrame, FALSE);
    g_window = CreateWindowA("JLH", "Portable Justice", kFrame | (settings.placed || settings.maximized ? 0 : WS_VISIBLE), CW_USEDEFAULT, CW_USEDEFAULT, area.right - area.left,
                             area.bottom - area.top, nullptr, nullptr, kind.hInstance, nullptr);
    if (!g_window) fail("the window did not open");
    if (settings.placed || settings.maximized) {
        WINDOWPLACEMENT place = {sizeof place};
        GetWindowPlacement(g_window, &place);
        const RECT wanted = {settings.left, settings.top, settings.left + area.right - area.left, settings.top + area.bottom - area.top};
        const RECT title = {wanted.left, wanted.top, wanted.right, wanted.top + GetSystemMetrics(SM_CYCAPTION)};
        if (settings.placed && MonitorFromRect(&title, MONITOR_DEFAULTTONULL)) place.rcNormalPosition = wanted;  // aquela tela pode não estar mais ligada
        place.showCmd = settings.maximized ? SW_SHOWMAXIMIZED : SW_SHOWNORMAL;
        SetWindowPlacement(g_window, &place);
    }
    g_opened = windowPlace();
    timeBeginPeriod(1);
    SetThreadExecutionState(ES_CONTINUOUS | ES_DISPLAY_REQUIRED);  // quem joga no controle não mexe no mouse
    setFullScreen(settings.fullScreen);
}

bool windowOpen() {
    for (MSG message; PeekMessageA(&message, nullptr, 0, 0, PM_REMOVE);) TranslateMessage(&message), DispatchMessageA(&message);
    return !g_closed;
}

double windowAspect() {
    RECT area;
    return g_window && GetClientRect(g_window, &area) && area.bottom > 0 ? static_cast<double>(area.right) / area.bottom : 0;
}

// Quantas imagens por segundo a tela em que a janela está mostra.
double screenRate() {
    MONITORINFOEXA monitor{};
    monitor.cbSize = sizeof monitor;
    DEVMODEA mode{};
    mode.dmSize = sizeof mode;
    if (!GetMonitorInfoA(MonitorFromWindow(g_window, MONITOR_DEFAULTTONEAREST), &monitor) || !EnumDisplaySettingsA(monitor.szDevice, ENUM_CURRENT_SETTINGS, &mode)) return 60;
    return mode.dmDisplayFrequency > 1 ? mode.dmDisplayFrequency : 60;
}

// Liga ou desliga os quadros entre os passos, conforme as opções e a tela. Até 60 não há o que pôr entre eles, e quem dá o ritmo é o jogo.
void chooseRate() {
    static int frame = 0;
    static double screen = 60;
    static gs::Sync sync = gs::Sync::none;
    if (frame++ % 30 == 0) screen = screenRate();  // a janela pode ir para outra tela
    double rate = !g_settings.rate ? screen : g_settings.rate < 0 ? 0 : g_settings.rate;  // 0: sem limite
    if (IsIconic(g_window)) rate = 60;  // minimizada, a placa não trabalha à toa
    const bool byScreen = g_settings.vsync && (!rate || rate >= screen);                  // é a tela que segura cada imagem
    if (byScreen) rate = screen;
    const bool wanted = !rate || rate > 62;
    const gs::Sync now = !g_settings.vsync ? gs::Sync::tear : wanted ? gs::Sync::wait : gs::Sync::none;
    if (now != std::exchange(sync, now)) g_video.gs->run([now](gs::Gs&) { g_video.backend->setSync(now); });
    if (wanted == g_video.gs->smooth()) return g_video.gs->setRate(rate, byScreen);
    if (wanted) g_video.gs->startSmooth({rate, [](gs::Gs& gs, const gs::Region& shown, gs::Fit fit) { gs.present(g_window, shown, fit); }, {}, byScreen});
    else g_video.gs->stopSmooth();
}

void presentFrame() {
    // No máximo dois quadros na fila, para o controle não ficar para trás.
    static std::counting_semaphore<2> waiting(2);
    const bool smooth = g_video.gs->smooth();
    if (!smooth) {
        waiting.acquire();
        g_video.gs->run([region = g_video.shownRegion(), fit = g_video.fit()](gs::Gs& gs) {
            gs.present(g_window, region, fit);
            waiting.release();
        });
    }

    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    static const int64_t rate = [] { LARGE_INTEGER r; return QueryPerformanceFrequency(&r), r.QuadPart; }();
    static Pace pace(rate, now.QuadPart);
    g_video.steps = pace.next(now.QuadPart);
    if (smooth) g_video.gs->endFrame(g_video.drawn.x1 ? g_video.drawn : g_video.shownRegion(), g_video.fit(), pace.due());
    g_video.drawn = {};
    chooseRate();
    while (QueryPerformanceCounter(&now), now.QuadPart < pace.due()) Sleep((pace.due() - now.QuadPart) * 1000 / rate > 2 ? 1 : 0);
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
    if (GetForegroundWindow() == g_window) input::poll_keyboard(keys);
    g_enterHeld = g_enterHeld && (GetAsyncKeyState(VK_RETURN) & 0x8000);
    if (g_enterHeld) std::erase(keys, VK_RETURN);
    if (GetAsyncKeyState(VK_MENU) & 0x8000) std::erase(keys, VK_TAB);  // Alt+Tab é do Windows
    const std::vector<input::Controller> found = input::poll_controllers();
    const bool escaping = std::binary_search(keys.begin(), keys.end(), VK_ESCAPE);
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
    Sleep(50);  // os de PlayStation são escritos em outra thread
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
