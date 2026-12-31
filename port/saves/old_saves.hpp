// Onde o jogo grava, e o que as versões anteriores deixaram em outros lugares: antes os saves podiam ficar em Jogos Salvos, e tudo ficava ao lado do
// programa.
#pragma once

#include <filesystem>
#include <system_error>

#include <windows.h>
#include <initguid.h>
#include <knownfolders.h>
#include <objbase.h>
#include <shlobj.h>

namespace jlh {

// Copia para `now`, se ainda não há nada nela, o que houver em `old`, que fica como está. Falso: não conseguiu, e `now` continua sem nada.
inline bool bringSaves(const std::filesystem::path& old, const std::filesystem::path& now) {
    namespace fs = std::filesystem;
    std::error_code error;
    if (!fs::is_directory(old / "BASLUS-21304", error) || (fs::exists(now, error) && !fs::is_empty(now, error))) return true;
    const fs::path part = fs::path(now) += ".parte";  // a pasta certa só aparece completa
    fs::remove_all(part, error);
    fs::copy(old, part, fs::copy_options::recursive, error);
    if (!error) fs::remove(now, error);
    if (!error) fs::rename(part, now, error);
    const bool good = !error;
    if (!good) fs::remove_all(part, error);
    return good;
}

// Onde tudo o que o jogo grava fica quando ninguém diz outro lugar: o mesmo de quando o RecompLauncher o abre.
inline std::filesystem::path dataFolder(const std::filesystem::path& program) { return program / "recompdata"; }

// Copia para `data` o que uma versão anterior deixou ao lado do programa; os originais ficam, e o que já há em `data` não muda. Falso: não conseguiu.
inline bool bringData(const std::filesystem::path& program, const std::filesystem::path& data) {
    namespace fs = std::filesystem;
    std::error_code error;
    fs::create_directories(data, error);
    bool good = !error;
    for (const char* name : {"settings.txt", "configuracao.txt", "controls.cfg", "controles.cfg", "achievements.json", "conquistas.json"}) {
        if (!good || !fs::is_regular_file(program / name, error) || fs::exists(data / name, error)) continue;
        const fs::path part = fs::path(data / name) += ".parte";
        fs::copy_file(program / name, part, fs::copy_options::overwrite_existing, error);
        if (!error) fs::rename(part, data / name, error);
        good = !error;
    }
    return good && bringSaves(program / "saves", data / "saves");
}

inline std::filesystem::path oldSaves() {
    PWSTR games = nullptr;
    std::filesystem::path result;
    if (SHGetKnownFolderPath(FOLDERID_SavedGames, KF_FLAG_DEFAULT, nullptr, &games) == S_OK) result = std::filesystem::path(games) / "Justice League Heroes";
    CoTaskMemFree(games);
    return result;
}

}  // namespace jlh
