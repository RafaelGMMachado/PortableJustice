#include "../../decomp/include/function_names.h"
#include "fake_scripts.hpp"

#include "script_types.hpp"

namespace jlh::game {
namespace {

int32_t script_run(Script*, int32_t function);
void script_set_time(Script*, int32_t time);

// Só os dois métodos que o agendador chama: informar o tempo (+0x10) e rodar uma função (+0x28).
const VtableEntry kScriptVtable[] = {{}, {}, {0, 0, reinterpret_cast<void*>(script_set_time)}, {}, {},
                                     {0, 0, reinterpret_cast<void*>(script_run)}, {}};

}  // namespace

Script::Script() : vtable(kScriptVtable) {}
Script g_scripts[2];
std::vector<int32_t> g_results;
size_t g_next_result;

extern "C" {
Script D_003FB030;  // o script nulo
}

namespace {

int script_id(const Script* script) {  // 0 = nulo
    if (script == nullptr || script == &D_003FB030) return 0;
    return static_cast<int>(script - g_scripts) + 1;
}

void script_set_time(Script* script, int32_t time) {
    g_log += " t" + std::to_string(script_id(script)) + ":" + std::to_string(time);
}

int32_t script_run(Script* script, int32_t function) {
    g_log += " r" + std::to_string(script_id(script)) + ":" + std::to_string(function);
    return g_next_result < g_results.size() ? g_results[g_next_result++] : -1;
}

}  // namespace

void read_script_slots() {
    Threads& threads = *level_script_threads_get();
    for (int i = 0; i < kSlots; ++i) {
        threads.wait[i] = next();
        const int32_t script = next(0, 2);
        threads.functions[i].script = script ? &g_scripts[script - 1] : nullptr;
        threads.functions[i].function = next();
        threads.functions[i].time = static_cast<uint16_t>(next());
    }
}

void read_script_results() {
    for (int32_t count = next(0, 1 << 20); g_ok && count > 0; --count) g_results.push_back(next());
}

void print_script() {
    const Threads& threads = D_00575E50;
    std::printf("%d", threads.current);
    for (int i = 0; i < kSlots; ++i) {
        const ScriptFunction& f = threads.functions[i];
        std::printf(" %d,%d,%d,%d", threads.wait[i], script_id(f.script), f.function, f.time);
        if (f.vtable != D_003B1948 || f.base_vtable != D_003B7050) std::printf("!");
    }
}

}  // namespace jlh::game
