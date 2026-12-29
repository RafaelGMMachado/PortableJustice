#include "launch.hpp"
#include "../saves/old_saves.hpp"
#include "options.hpp"
#include "translation.hpp"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <shellapi.h>

#include <filesystem>
#include <fstream>
#include <iterator>

namespace fs = std::filesystem;

namespace jlh::app {

bool g_launched = false;

namespace {

constexpr const char* kUsualControls[] = {"controles_padrao.cfg", "port/input/controls_default.cfg"};  // no pacote (tools/package.py) e no repositório

std::string g_problem;
int g_code = kBadSettings;
fs::path g_game, g_extras, g_movies, g_data, g_extract;  // --game, --psp, --xbox, --data e --extract; vazios se não vieram
fs::path g_controls;      // onde gravar os controles escolhidos no jogo

std::wstring wide(const std::string& text) {
    std::wstring result(MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0), 0);
    MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), result.data(), static_cast<int>(result.size()));
    return result;
}

std::string utf8(const fs::path& path) {
    const std::u8string text = path.u8string();
    return {text.begin(), text.end()};
}

fs::path folderOfProgram() {
    std::wstring name(32768, 0);
    name.resize(GetModuleFileNameW(nullptr, name.data(), static_cast<DWORD>(name.size())));
    return fs::path(name).parent_path();
}

std::wstring variable(const wchar_t* name) {
    std::wstring value(32768, 0);
    value.resize(GetEnvironmentVariableW(name, value.data(), static_cast<DWORD>(value.size())));
    return value;
}

// O jogo foi aberto por um programa que mostra os erros e pode estar sendo usado só com o controle.
bool underLauncher() { return variable(L"RECOMPLAUNCHER") == L"1"; }

fs::path folderOfData() { return g_data.empty() ? folderOfProgram() : g_data; }

// O primeiro que existir, na pasta do programa e nas de cima.
fs::path findAbove(fs::path folder, std::initializer_list<const char*> names) {
    std::error_code error;
    for (;; folder = folder.parent_path()) {
        for (const char* name : names)
            if (fs::exists(folder / name, error)) return folder / name;
        if (folder == folder.parent_path()) return {};
    }
}

DWORD WINAPI showBox(void* text) {
    MessageBoxW(nullptr, static_cast<const wchar_t*>(text), L"Portable Justice", MB_OK | MB_ICONERROR | MB_TOPMOST | MB_SETFOREGROUND);
    return 0;
}

}  // namespace

bool wantsLaunch() {
    int count = 0;
    wchar_t** const words = CommandLineToArgvW(GetCommandLineW(), &count);  // os de main() perdem as letras que não são do idioma do Windows
    fs::path game, extras, movies, data, extract;
    bool good = words;
    for (int i = 1; good && i < count; ++i) {
        const std::wstring name = words[i];
        if (name.starts_with(L"--psp=")) extras = name.substr(6);
        else if (name.starts_with(L"--xbox=")) movies = name.substr(7);
        else if (name == L"--game" && i + 1 < count) game = words[++i];
        else if (name == L"--data" && i + 1 < count) data = words[++i];
        else if (name == L"--extract" && i + 1 < count) extract = words[++i];
        else good = false;
    }
    LocalFree(words);
    if (!good) return false;
    if (data.empty()) data = variable(L"RECOMPLAUNCHER_DATA");
    std::error_code error;
    if (!game.empty()) g_game = fs::absolute(game, error);
    if (!extras.empty()) g_extras = fs::absolute(extras, error);
    if (!movies.empty()) g_movies = fs::absolute(movies, error);
    if (!data.empty()) g_data = fs::absolute(data, error);
    if (!extract.empty()) g_extract = fs::absolute(extract, error);
    return true;
}

Launch launch() {
    g_launched = true;
    std::error_code error;
    if (!g_data.empty()) fs::create_directories(g_data, error);
    const fs::path here = folderOfData();
    DWORD other;
    if (GetConsoleProcessList(&other, 1) == 1) FreeConsole();  // o terminal que o Windows abriu só para o jogo
    _wfreopen((here / "jogo.log").c_str(), L"w", stdout);
    _wfreopen((here / "jogo.log").c_str(), L"a", stderr);
    std::setvbuf(stderr, nullptr, _IONBF, 0);

    Launch out;
    out.achievements = here / "conquistas.json", out.textures = here / "textures", out.extract = g_extract;
    Settings& settings = out.settings;
    const fs::path file = here / "configuracao.txt";
    if (!fs::exists(file, error)) std::ofstream(file, std::ios::binary) << kSettingsText;
    addLanguages(findAbove(folderOfProgram(), {"languages", "port/languages"}));  // no pacote e no repositório
    std::ifstream in(file, std::ios::binary);
    const std::string text{std::istreambuf_iterator<char>(in), {}};
    if (const std::string wrong = parseSettings(text, settings); !wrong.empty()) return g_problem = "Há um erro em " + utf8(file) + ", " + wrong + ".", out;

    const auto resolve = [&](fs::path& path, const std::string& name, std::initializer_list<const char*> usual) {
        path = name.empty() ? findAbove(folderOfProgram(), usual) : here / fs::path(wide(name));
        return !path.empty() && fs::exists(path, error);
    };
    if (!g_game.empty() ? !fs::exists(out.disc = g_game, error) : !resolve(out.disc, settings.disc, {"disco/GAME", "local-data/extracted-run1/GAME"}))
        g_code = kNoGame, g_problem = !g_game.empty() ? "Não achei " + utf8(g_game) + "." :
            "Não achei os arquivos do jogo. Escreva em " + utf8(file) + ", na linha \"jogo =\", onde está a imagem do disco (.iso) ou a pasta dele (a que tem GAME dentro).";
    else if (out.disc.filename() == "GAME") out.disc = out.disc.parent_path();
    // Os discos opcionais: um que falta não passa em silêncio.
    const auto optional = [&](fs::path& path, const fs::path& given, const std::string& name, const char* console, const char* line, const char* folder) {
        if (!g_problem.empty() || (given.empty() && name.empty())) return;
        if (!given.empty() ? !fs::exists(path = given, error) : !resolve(path, name, {}))
            g_problem = !given.empty() ? "Não achei " + utf8(given) + "." : std::string("Não achei o disco de ") + console + ". Corrija a linha \"" + line + " =\" em " + utf8(file) + ", ou deixe vazia para jogar sem ele.";
        else if (path.filename() == folder) path = path.parent_path();
    };
    optional(out.extras, g_extras, settings.extras, "PSP", "psp", "PSP_GAME");
    optional(out.movies, g_movies, settings.movies, "Xbox", "xbox", "res");
    const bool own = settings.controls.empty() && fs::exists(out.controls = here / "controles.cfg", error);
    if (g_problem.empty() && !own && !resolve(out.controls, settings.controls, {kUsualControls[0], kUsualControls[1]}))
        g_problem = "Não achei o arquivo dos controles. Escreva em " + utf8(file) + ", na linha \"controles =\", onde ele está.";
    // O que vem com o port fica como está: os escolhidos vão para um arquivo ao lado do programa.
    const fs::path chosen = out.controls.filename();
    g_controls = chosen == "controls_default.cfg" || chosen == kUsualControls[0] ? here / "controles.cfg" : out.controls;
    out.saves = settings.saves.empty() ? here / "saves" : here / fs::path(wide(settings.saves));  // port/saves faz igual
    if (g_problem.empty() && settings.saves.empty() && g_data.empty() && !bringSaves(oldSaves(), out.saves))
        g_problem = "Não consegui copiar os seus saves de " + utf8(oldSaves()) + " para " + utf8(out.saves) + ".";
    return out;
}

fs::path usualControls() { return findAbove(folderOfProgram(), {kUsualControls[0], kUsualControls[1]}); }

// Grava ao lado e troca: uma falha no meio não estraga o que havia.
static bool write(const fs::path& file, const std::string& text) {
    const fs::path part = fs::path(file) += ".novo";
    std::ofstream out(part, std::ios::binary);
    out << text;
    out.close();
    std::error_code error;
    if (out) fs::rename(part, file, error);
    return out && !error;
}
static bool saveSettings(const Settings& settings, std::string (*change)(std::string, const Settings&)) {
    const fs::path file = folderOfData() / "configuracao.txt";
    std::ifstream in(file, std::ios::binary);
    const std::string text{std::istreambuf_iterator<char>(in), {}};
    in.close();
    return write(file, change(text.empty() ? kSettingsText : text, settings));
}

bool saveOptions(const Settings& settings, const input::PadConfig* hero, const input::PadConfig* menus) {
    return !g_launched || (saveSettings(settings, settingsText) && (!hero || write(g_controls, controlsText(*hero, *menus))));
}
bool saveWindow(const Settings& settings) { return !g_launched || saveSettings(settings, placeText); }

std::string launchProblem() { return g_problem; }
int problemCode() { return g_code; }

void tell(const char* message) {
    if (!g_launched || underLauncher()) return;
    const std::wstring text = wide(message);
    // Outra thread: a que falhou pode estar sem pilha ou com o jogo parado no meio.
    const HANDLE thread = CreateThread(nullptr, 0, showBox, const_cast<wchar_t*>(text.c_str()), 0, nullptr);
    if (thread) WaitForSingleObject(thread, INFINITE);
}

}  // namespace jlh::app
