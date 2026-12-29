// Dados do g++ para as classes do agendador de scripts: nós de RTTI, nomes e vtables.
#include "../../decomp/include/function_names.h"
#include "globals.hpp"
#include "script_types.hpp"

namespace jlh::game {
extern "C" {

TypeInfo D_003FC0D8, D_003FC0B0, D_003FC130;
DerivedTypeInfo D_006EA390;

extern const char D_003D2B18[] = "14ScriptFunction";
extern const char D_003C9750[] = "19LevelScriptFunction";
extern const char D_003D0180[] = "t12ThreadSystem2Z19LevelScriptFunctioni22";
extern const char D_003D01B0[] = "18LevelScriptThreads";

// Vtables: RTTI, destrutor e, no agendador, o passo de uma vaga.
#define ENTRY(f) {0, 0, reinterpret_cast<void*>(f)}
extern const VtableEntry D_003B7050[] = {ENTRY(ScriptFunction_type), ENTRY(ScriptFunction_destroy), {}};
extern const VtableEntry D_003B1948[] = {ENTRY(LevelScriptFunction_type), ENTRY(LevelScriptFunction_destroy), {}};
extern const VtableEntry D_003B66E0[] = {ENTRY(ThreadSystem_LevelScriptFunction_22_type), ENTRY(ThreadSystem_LevelScriptFunction_22_destroy), ENTRY(func_00344B28), {}};
extern const VtableEntry D_003B66C0[] = {ENTRY(LevelScriptThreads_type), ENTRY(LevelScriptThreads_destroy), ENTRY(LevelScriptThreads_v2), {}};
#undef ENTRY
}
}  // namespace jlh::game
