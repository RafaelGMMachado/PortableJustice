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

constexpr const char* kUsualControls[] = {"default_controls.cfg", "port/input/controls_default.cfg"};  // no pacote (tools/package.py) e no repositório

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

fs::path folderOfData() { return g_data.empty() ? dataFolder(folderOfProgram()) : g_data; }

// O primeiro que existir, na pasta do programa e nas de cima.
fs::path findAbove(fs::path folder, std::initializer_list<const char*> names) {
    std::error_code error;
    for (;; folder = folder.parent_path()) {
        for (const char* name : names)
            if (fs::exists(folder / name, error)) return folder / name;
        if (folder == folder.parent_path()) return {};
    }
}

// Grava ao lado e troca: uma falha no meio não estraga o que havia.
bool write(const fs::path& file, const std::string& text) {
    const fs::path part = fs::path(file) += ".new";
    std::ofstream out(part, std::ios::binary);
    out << text;
    out.close();
    std::error_code error;
    if (out) fs::rename(part, file, error);
    return out && !error;
}

// Um arquivo que uma versão anterior gravou com outro nome: passa para o de agora, e o antigo fica guardado como .old.
void bringOld(const fs::path& old, const fs::path& now, std::string (*change)(const std::string&) = nullptr) {
    std::error_code error;
    if (fs::exists(now, error) || !fs::exists(old, error)) return;
    std::ifstream in(old, std::ios::binary);
    const std::string text{std::istreambuf_iterator<char>(in), {}};
    if (in.bad()) return;
    in.close();
    if (write(now, change ? change(text) : text)) fs::rename(old, fs::path(old) += ".old", error);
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
    const fs::path here = folderOfData(), usual = dataFolder(folderOfProgram());
    fs::create_directories(here, error);
    // Antes de gravar qualquer coisa: o que está ao lado do programa passa para a pasta dele, também quando o launcher a diz.
    const bool brought = (here != usual && !fs::equivalent(here, usual, error)) || bringData(folderOfProgram(), here);
    DWORD other;
    if (GetConsoleProcessList(&other, 1) == 1) FreeConsole();  // o terminal que o Windows abriu só para o jogo
    _wfreopen((here / "game.log").c_str(), L"w", stdout);
    _wfreopen((here / "game.log").c_str(), L"a", stderr);
    fs::remove(here / "jogo.log", error);  // o nome de antes; cada partida começa um novo
    std::setvbuf(stderr, nullptr, _IONBF, 0);

    Launch out;
    out.achievements = here / "achievements.json", out.textures = here / "textures", out.extract = g_extract;
    Settings& settings = out.settings;
    const fs::path file = here / "settings.txt";
    bringOld(here / "conquistas.json", out.achievements);
    bringOld(here / "configuracao.txt", file, settingsNow);
    if (!brought) return g_problem = "Could not copy your files from " + utf8(folderOfProgram()) + " to " + utf8(here) + ".", out;
    if (!fs::exists(file, error)) std::ofstream(file, std::ios::binary) << kSettingsText;
    addLanguages(findAbove(folderOfProgram(), {"languages", "port/languages"}));  // no pacote e no repositório
    std::ifstream in(file, std::ios::binary);
    const std::string text{std::istreambuf_iterator<char>(in), {}};
    if (const std::string wrong = parseSettings(text, settings); !wrong.empty()) return g_problem = "There is an error in " + utf8(file) + ", " + wrong + ".", out;

    // Um caminho relativo da configuração: na pasta de dados; o que só está ao lado do programa continua valendo.
    const auto beside = [&](const std::string& name) {
        const fs::path in = here / fs::path(wide(name)), by = folderOfProgram() / fs::path(wide(name));
        return !fs::exists(in, error) && fs::exists(by, error) ? by : in;
    };
    if (!fs::exists(out.textures, error) && fs::exists(folderOfProgram() / "textures", error)) out.textures = folderOfProgram() / "textures";
    const auto resolve = [&](fs::path& path, const std::string& name, std::initializer_list<const char*> usual) {
        path = name.empty() ? findAbove(folderOfProgram(), usual) : beside(name);
        return !path.empty() && fs::exists(path, error);
    };
    if (!g_game.empty() ? !fs::exists(out.disc = g_game, error) : !resolve(out.disc, settings.disc, {"disc/GAME", "disco/GAME", "local-data/extracted-run1/GAME"}))
        g_code = kNoGame, g_problem = !g_game.empty() ? "Could not find " + utf8(g_game) + "." :
            "Could not find the files of the game. Write in " + utf8(file) + ", in the \"game =\" line, where your disc image (.iso) of the PlayStation 2 (USA) or of the Xbox is, or the folder with its files.";
    else if (out.disc.filename() == "GAME") out.disc = out.disc.parent_path();
    // Os discos opcionais: um que falta não passa em silêncio.
    const auto optional = [&](fs::path& path, const fs::path& given, const std::string& name, const char* console, const char* line, const char* folder) {
        if (!g_problem.empty() || (given.empty() && name.empty())) return;
        if (!given.empty() ? !fs::exists(path = given, error) : !resolve(path, name, {}))
            g_problem = !given.empty() ? "Could not find " + utf8(given) + "." : std::string("Could not find the ") + console + " disc. Fix the \"" + line + " =\" line in " + utf8(file) + ", or leave it empty to play without it.";
        else if (path.filename() == folder) path = path.parent_path();
    };
    optional(out.extras, g_extras, settings.extras, "PSP", "psp", "PSP_GAME");
    optional(out.movies, g_movies, settings.movies, "Xbox", "xbox", "res");
    if (settings.controls.empty()) bringOld(here / "controles.cfg", here / "controls.cfg");
    const bool own = settings.controls.empty() && fs::exists(out.controls = here / "controls.cfg", error);
    if (g_problem.empty() && !own && !resolve(out.controls, settings.controls, {kUsualControls[0], kUsualControls[1]}))
        g_problem = "Could not find the controls file. Write in " + utf8(file) + ", in the \"controls =\" line, where it is.";
    // O que vem com o port fica como está: os escolhidos vão para um arquivo ao lado do programa.
    const fs::path chosen = out.controls.filename();
    g_controls = chosen == "controls_default.cfg" || chosen == kUsualControls[0] ? here / "controls.cfg" : out.controls;
    out.saves = settings.saves.empty() ? here / "saves" : beside(settings.saves);  // port/saves faz igual
    if (g_problem.empty() && settings.saves.empty() && g_data.empty() && !bringSaves(oldSaves(), out.saves))
        g_problem = "Could not copy your saves from " + utf8(oldSaves()) + " to " + utf8(out.saves) + ".";
    return out;
}

fs::path usualControls() { return findAbove(folderOfProgram(), {kUsualControls[0], kUsualControls[1]}); }

static bool saveSettings(const Settings& settings, std::string (*change)(std::string, const Settings&)) {
    const fs::path file = folderOfData() / "settings.txt";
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
