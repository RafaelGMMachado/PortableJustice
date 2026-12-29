// Depois de <windows.h>.
#pragma once

#include <cstdlib>
#include <cstring>

namespace jlh {

inline bool windowsInPortuguese() {
    if (const char* const forced = std::getenv("JLH_TOOL_LANGUAGE")) return !std::strcmp(forced, "pt");  // nos testes
    return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_PORTUGUESE;
}

}  // namespace jlh
