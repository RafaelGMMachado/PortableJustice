// script_tool: exercita o agendador de scripts (tarefa "Script", FUN_00171f18) fora do jogo.
//   script_tool selftest      registro da tarefa, pausa, espera, término, compactação e destruição
//   script_tool run < caso    quadros do agendador com scripts falsos, um estado por linha
//   script_tool free < caso   sequência de free nos heaps do jogo
// O formato dos casos está em tests/test_port_script.py. Todo o código do jogo vem de decomp/src.
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "cxx_runtime.hpp"

namespace {

constexpr int kSlots = 22;

struct Script;

// ScriptFunction: um script e o número da função dele. LevelScriptFunction acrescenta o tempo em quadros.
struct ScriptFunction {
    Script* script;  // nulo = o script nulo, D_003FB030
    int32_t function;
    const VtableEntry* base_vtable;
    uint16_t time, pad;
    const VtableEntry* vtable;
};

// LevelScriptThreads, um ThreadSystem<LevelScriptFunction, 22>.
struct Threads {
    int8_t current;
    int32_t wait[kSlots];  // -1 = vaga livre; >= 2 espera; 0 ou 1 roda neste quadro
    ScriptFunction functions[kSlots];
    const VtableEntry* vtable;
};
static_assert(sizeof(void*) == 4 && sizeof(ScriptFunction) == 20);
static_assert(offsetof(Threads, functions) == 0x5C && offsetof(Threads, vtable) == 0x214);

struct Task {
    void (*function)();
    int32_t priority;
    const char* name;
    int32_t value;
};

struct Node {
    int32_t type;
    uint32_t address;
    int32_t size;
    Node *next, *previous;
    const char* name;
    uint32_t magic;
};
struct Heap {
    Node *free_list, *used_list;
    int32_t free_count, used_count;
    uint8_t pad10[8];
    int32_t free_bytes;
    uint8_t pad1C[8];
    int32_t header_size, max_free;
    uint8_t pad2C[0x1C];
};
struct Chunk {
    Chunk* next;
    uint8_t* base;
};
struct FixedHeap {
    Chunk* chunks;
    void* free_block;
    int32_t count, size;
    uint8_t pad10[0xC];
    int32_t used;
    uint8_t pad20[0x28];
};
static_assert(sizeof(Heap) == 0x48 && sizeof(FixedHeap) == 0x48 && sizeof(Node) == 0x1C);

struct FreeHooks {
    void *a, *b;
    void (*release)(void*);
};

constexpr int kFixedHeaps = 11;

}  // namespace

extern "C" {
// Código de decomp/src.
TypeInfo* FUN_0038ab80();
TypeInfo* FUN_00380dd0();
TypeInfo* FUN_00386cf8();
DerivedTypeInfo* FUN_00386d38();
void FUN_0019d090(ScriptFunction*, int32_t);
void FUN_00380f18(ScriptFunction*, int32_t);
void FUN_00386c58(Threads*, int32_t);
void FUN_00171e50(Threads*, int32_t);
int32_t FUN_00171f48(Threads*, ScriptFunction*, int32_t);
void FUN_00171e78();
Threads* FUN_00171ea0();
void FUN_00171f18();
void FUN_00148240(void (*)(), int32_t, const char*, int32_t);
void FUN_0017c548(void*);

// Globais do jogo que o subsistema usa.
Threads D_00575E50;      // o agendador
int32_t D_003FADA0;      // agendador construído
int32_t D_003F7AE8;      // tarefa "Script" registrada
int32_t D_003F786C;      // jogo pausado
int32_t D_003F7338;      // quantidade de tarefas por quadro
int32_t D_003F733C;      // posição do laço de tarefas
Task D_00561580[32];     // tarefas por quadro, em ordem de prioridade
int32_t D_003F7CB0;      // quantidade de heaps de bloco fixo
FixedHeap D_005CE3C0[kFixedHeaps];
Heap D_005CE6D8;         // heap geral
FreeHooks* D_003FAEEC;   // free externo
TypeInfo D_003FC0D8, D_003FC0B0, D_003FC130;
DerivedTypeInfo D_006EA390;

// Textos: o nome da tarefa, os tipos do RTTI, os rótulos do heap e as mensagens de depuração (descartadas).
extern const char D_003F7AF0[] = "Script";
extern const char D_003D2B18[] = "14ScriptFunction";
extern const char D_003C9750[] = "19LevelScriptFunction";
extern const char D_003D0180[] = "t12ThreadSystem2Z19LevelScriptFunctioni22";
extern const char D_003D01B0[] = "18LevelScriptThreads";
extern const char D_003F7CA0[] = "";
extern const char D_003F7CA8[] = "";
extern const char D_003D1560[] = "";
extern const char D_003CBB08[] = "";
extern const char D_003F7340[] = "";

// Vtables: RTTI, destrutor e, no agendador, o passo de uma vaga.
#define ENTRY(f) {0, 0, reinterpret_cast<void*>(f)}
extern const VtableEntry D_003B7050[] = {ENTRY(FUN_0038ab80), ENTRY(FUN_0019d090), {}};
extern const VtableEntry D_003B1948[] = {ENTRY(FUN_00380dd0), ENTRY(FUN_00380f18), {}};
extern const VtableEntry D_003B66E0[] = {ENTRY(FUN_00386cf8), ENTRY(FUN_00386c58), ENTRY(func_00344B28), {}};
extern const VtableEntry D_003B66C0[] = {ENTRY(FUN_00386d38), ENTRY(FUN_00171e50), ENTRY(FUN_00171f48), {}};
#undef ENTRY
}

namespace {

int32_t script_run(Script*, int32_t function);
void script_set_time(Script*, int32_t time);

// Script falso no lugar do interpretador do jogo, que ainda não foi portado. Só os dois métodos que o
// agendador chama: informar o tempo (+0x10) e rodar uma função (+0x28).
const VtableEntry kScriptVtable[] = {{}, {}, {0, 0, reinterpret_cast<void*>(script_set_time)}, {}, {},
                                     {0, 0, reinterpret_cast<void*>(script_run)}, {}};
struct Script {
    const VtableEntry* vtable = kScriptVtable;
};
Script g_scripts[2];

std::vector<int32_t> g_results;  // retornos dos scripts, em ordem; depois do último, -1
size_t g_next;
std::string g_calls;

}  // namespace

extern "C" {
Script D_003FB030;  // o script nulo
}

namespace {

int script_id(const Script* script) {  // 0 = nulo
    if (script == nullptr || script == &D_003FB030) return 0;
    return static_cast<int>(script - g_scripts) + 1;
}

void script_set_time(Script* script, int32_t time) {
    g_calls += " t" + std::to_string(script_id(script)) + ":" + std::to_string(time);
}

int32_t script_run(Script* script, int32_t function) {
    g_calls += " r" + std::to_string(script_id(script)) + ":" + std::to_string(function);
    return g_next < g_results.size() ? g_results[g_next++] : -1;
}

bool read(int32_t& value) { return std::scanf("%d", &value) == 1; }

int run() {
    int32_t paused, frames, results;
    Threads& threads = *FUN_00171ea0();
    if (!read(paused)) return 1;
    for (int i = 0; i < kSlots; ++i) {
        int32_t wait, script, function, time;
        if (!read(wait) || !read(script) || !read(function) || !read(time) || script < 0 || script > 2) return 1;
        threads.wait[i] = wait;
        threads.functions[i].script = script ? &g_scripts[script - 1] : nullptr;
        threads.functions[i].function = function;
        threads.functions[i].time = static_cast<uint16_t>(time);
    }
    if (!read(frames) || !read(results)) return 1;
    for (int32_t value; results > 0 && read(value); --results) g_results.push_back(value);
    if (results) return 1;
    D_003F786C = paused;
    for (int frame = 0; frame < frames; ++frame) {
        g_calls.clear();
        D_00561580[0].function();
        std::printf("%d", threads.current);
        for (int i = 0; i < kSlots; ++i) {
            const ScriptFunction& f = threads.functions[i];
            std::printf(" %d,%d,%d,%d", threads.wait[i], script_id(f.script), f.function, f.time);
            if (f.vtable != D_003B1948 || f.base_vtable != D_003B7050) return 1;
        }
        std::printf("%s\n", g_calls.c_str());
    }
    return 0;
}

// Os endereços do caso são os do EE; aqui viram posições desta arena, que mantêm a ordem e as distâncias.
alignas(64) uint8_t g_arena[32 << 20];

template <typename T>
T* at(int32_t address) {
    return address ? reinterpret_cast<T*>(g_arena + address) : nullptr;
}
int32_t address_of(const void* pointer) {
    return pointer ? static_cast<int32_t>(static_cast<const uint8_t*>(pointer) - g_arena) : 0;
}

bool inside(int32_t address) { return address >= 0 && address <= static_cast<int32_t>(sizeof g_arena - sizeof(Node)); }

bool read_list(Node*& head) {
    int32_t count;
    if (!read(count)) return false;
    Node* previous = nullptr;
    for (; count > 0; --count) {
        int32_t address, type, size, freed;
        if (!read(address) || !read(type) || !read(size) || !read(freed) || !inside(address)) return false;
        Node* node = at<Node>(address);
        node->type = type;
        node->address = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node)) + D_005CE6D8.header_size;
        node->size = size;
        node->name = freed ? D_003F7CA8 : nullptr;
        node->previous = previous;
        (previous ? previous->next : head) = node;
        previous = node;
    }
    return true;
}

void print_list(const Node* node) {
    const Node* previous = nullptr;
    for (; node; previous = node, node = node->next)
        std::printf(" %d,%d,%d,%d,%d", address_of(node), node->type, node->size, node->name == D_003F7CA8,
                    node->previous == previous);
    std::printf("\n");
}

int free_blocks() {
    Heap& heap = D_005CE6D8;
    if (!read(heap.header_size) || !read(heap.max_free) || !read(heap.free_count) || !read(heap.used_count) ||
        !read(heap.free_bytes) || !read_list(heap.free_list) || !read_list(heap.used_list) || !read(D_003F7CB0) ||
        D_003F7CB0 < 0 || D_003F7CB0 > kFixedHeaps)
        return 1;
    for (int i = 0; i < D_003F7CB0; ++i) {
        FixedHeap& fixed = D_005CE3C0[i];
        int32_t blocks, chunks;
        if (!read(fixed.count) || !read(fixed.size) || !read(fixed.used) || !read(blocks)) return 1;
        void** last = &fixed.free_block;
        for (; blocks > 0; --blocks) {
            int32_t address;
            if (!read(address) || !inside(address)) return 1;
            *last = at<void>(address);
            last = at<void*>(address);
        }
        if (!read(chunks)) return 1;
        Chunk** link = &fixed.chunks;
        for (; chunks > 0; --chunks) {
            int32_t address, base;
            if (!read(address) || !read(base) || !inside(address)) return 1;
            *link = at<Chunk>(address);
            (*link)->base = at<uint8_t>(base);
            link = &(*link)->next;
        }
    }
    int32_t operations;
    if (!read(operations)) return 1;
    for (; operations > 0; --operations) {
        int32_t address;
        if (!read(address) || !inside(address)) return 1;
        FUN_0017c548(at<void>(address));
        std::printf("%d %d %d", heap.free_count, heap.used_count, heap.free_bytes);
        for (int i = 0; i < D_003F7CB0; ++i) {
            const FixedHeap& fixed = D_005CE3C0[i];
            const void* second = fixed.free_block ? *static_cast<void**>(fixed.free_block) : nullptr;
            std::printf(" %d,%d,%d", fixed.used, address_of(fixed.free_block), address_of(second));
        }
        std::printf("\n");
    }
    print_list(heap.free_list);
    print_list(heap.used_list);
    return 0;
}

int g_failures = 0;

void check(bool ok, const char* name) {
    std::printf("%s %s\n", ok ? "ok" : "FALHOU", name);
    if (!ok) ++g_failures;
}

int g_released;

int selftest() {
    auto before = [] {};
    auto after = [] {};
    FUN_00148240(after, 200, "depois", 0);
    FUN_00148240(before, 100, "antes", 0);
    Threads& threads = *FUN_00171ea0();
    FUN_00171ea0();
    check(D_003F7338 == 3 && D_00561580[1].function == FUN_00171f18 && D_00561580[1].priority == 125 &&
              !std::strcmp(D_00561580[1].name, "Script"),
          "a tarefa é registrada uma vez, em ordem de prioridade");
    bool empty = threads.vtable == D_003B66C0;
    for (int i = 0; i < kSlots; ++i) empty &= threads.wait[i] == -1 && threads.functions[i].function == 0x7FFFFFFF;
    check(empty, "o agendador começa com as 22 vagas livres");

    auto start = [&](int slot, Script* script, int32_t function, int32_t wait) {
        threads.wait[slot] = wait;
        threads.functions[slot].script = script;
        threads.functions[slot].function = function;
        threads.functions[slot].time = 0;
    };
    auto frame = [&] {
        g_calls.clear();
        D_00561580[1].function();
    };
    start(0, &g_scripts[0], 7, 0);
    start(1, &g_scripts[1], 8, 3);
    start(2, nullptr, 9, 1);
    D_003F786C = 1;
    frame();
    check(g_calls.empty() && threads.wait[1] == 3, "jogo pausado: nada anda");
    D_003F786C = 0;
    g_results = {-1, 2, 5, -1, -1};
    frame();
    check(g_calls == " t1:0 r1:7 t0:0 r0:9", "só roda quem não está esperando; vaga sem script usa o nulo");
    check(threads.wait[0] == 2 && threads.wait[1] == 2 && threads.wait[2] == -1 &&
              threads.functions[0].function == 8 && threads.functions[1].function == 9,
          "quem termina sai e os outros descem de vaga");
    frame();
    check(g_calls.empty() && threads.wait[0] == 1 && threads.functions[0].time == 2, "a espera conta o tempo");
    frame();
    check(g_calls == " t2:2 r2:8 t0:2 r0:9", "o script recebe o tempo em quadros");
    for (int i = 0; i < 5; ++i) frame();
    check(threads.wait[0] == -1 && threads.wait[1] == -1, "todos terminam");

    check(!std::strcmp(FUN_00386d38()->type.name, D_003D01B0) && FUN_00386d38()->base == &D_003FC130 &&
              !std::strcmp(FUN_00386cf8()->name, D_003D0180) && !std::strcmp(FUN_0038ab80()->name, D_003D2B18) &&
              !std::strcmp(FUN_00380dd0()->name, D_003C9750),
          "RTTI montado no primeiro uso");
    static FreeHooks hooks = {nullptr, nullptr, [](void*) { ++g_released; }};
    D_003FAEEC = &hooks;
    FUN_00171e78();
    check(g_released == 0 && threads.vtable == D_003B66E0, "destruir o agendador global não libera memória");
    FUN_00171e50(&threads, 3);
    check(g_released == 1, "o destrutor com a opção de liberar chama o free uma vez");
    FUN_00380f18(&threads.functions[0], 3);
    FUN_00380f18(&threads.functions[1], 2);
    check(g_released == 2 && threads.functions[0].vtable == D_003B1948 && threads.functions[0].base_vtable == D_003B7050,
          "o mesmo vale para uma vaga avulsa");
    D_003FAEEC = nullptr;
    std::printf("%s\n", g_failures ? "resultado: FALHA" : "resultado: ok");
    return g_failures ? 1 : 0;
}

}  // namespace

int main(int argc, char** argv) {
    const std::string command = argc == 2 ? argv[1] : "";
    if (command == "selftest") return selftest();
    if (command == "run") return run();
    if (command == "free") return free_blocks();
    std::fprintf(stderr, "uso: script_tool selftest | run < caso | free < caso\n");
    return 2;
}
