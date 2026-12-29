// Classes do agendador de scripts: RTTI, destrutores e vtables.
#include "../../decomp/include/function_names.h"
#pragma once
#include "globals.hpp"

namespace jlh::game {
extern "C" {

// Código de decomp/src.
TypeInfo* ScriptFunction_type();
TypeInfo* LevelScriptFunction_type();
TypeInfo* ThreadSystem_LevelScriptFunction_22_type();
DerivedTypeInfo* LevelScriptThreads_type();
void ScriptFunction_destroy(ScriptFunction*, int32_t);
void LevelScriptFunction_destroy(ScriptFunction*, int32_t);
void ThreadSystem_LevelScriptFunction_22_destroy(Threads*, int32_t);
void LevelScriptThreads_destroy(Threads*, int32_t);
int32_t LevelScriptThreads_v2(Threads*, ScriptFunction*, int32_t);
void level_script_threads_exit();

extern TypeInfo D_003FC130;
extern const char D_003D2B18[], D_003C9750[], D_003D0180[], D_003D01B0[];
extern const VtableEntry D_003B7050[], D_003B1948[], D_003B66E0[], D_003B66C0[];
}
}  // namespace jlh::game
