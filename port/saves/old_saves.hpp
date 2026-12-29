// Antes os saves podiam ficar em Jogos Salvos; agora ficam sempre na pasta do jogo.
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

inline std::filesystem::path oldSaves() {
    PWSTR games = nullptr;
    std::filesystem::path result;
    if (SHGetKnownFolderPath(FOLDERID_SavedGames, KF_FLAG_DEFAULT, nullptr, &games) == S_OK) result = std::filesystem::path(games) / "Justice League Heroes";
    CoTaskMemFree(games);
    return result;
}

}  // namespace jlh
