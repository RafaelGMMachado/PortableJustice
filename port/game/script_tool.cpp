// script_tool: exercita o agendador de scripts (tarefa "Script", FUN_00171f18) fora do jogo.
//   script_tool selftest      registro da tarefa, pausa, espera, término, compactação e destruição
//   script_tool run < caso    quadros do agendador com scripts falsos, um estado por linha
//   script_tool free < caso   sequência de free nos heaps do jogo
// O formato dos casos está em tests/test_port_script.py. Todo o código do jogo vem de decomp/src.
#include "../../decomp/include/function_names.h"
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

#include "fake_scripts.hpp"
#include "script_types.hpp"

using namespace jlh::game;

extern "C" const char D_003F7CA8[];  // rótulo dos blocos livres

namespace {

bool read(int32_t& value) { return std::scanf("%d", &value) == 1; }

int run() {
    D_003F786C = next();
    read_script_slots();
    const int32_t frames = next();
    read_script_results();
    if (!g_ok) return 1;
    for (int frame = 0; frame < frames; ++frame) {
        g_log.clear();
        D_00561580[0].function();
        print_script();
        std::printf("%s\n", g_log.c_str());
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

bool inside(int32_t address) { return address >= 0 && address <= static_cast<int32_t>(sizeof g_arena - sizeof(HeapBlock)); }

bool read_list(HeapBlock*& head) {
    int32_t count;
    if (!read(count)) return false;
    HeapBlock* previous = nullptr;
    for (; count > 0; --count) {
        int32_t address, type, size, freed;
        if (!read(address) || !read(type) || !read(size) || !read(freed) || !inside(address)) return false;
        HeapBlock* node = at<HeapBlock>(address);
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

void print_list(const HeapBlock* node) {
    const HeapBlock* previous = nullptr;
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
        heap_release(at<void>(address));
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

int g_released;

int selftest() {
    auto before = [] {};
    auto after = [] {};
    task_add(after, 200, "depois", 0);
    task_add(before, 100, "antes", 0);
    Threads& threads = *level_script_threads_get();
    level_script_threads_get();
    check(D_003F7338 == 3 && D_00561580[1].function == task_Script && D_00561580[1].priority == 125 &&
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
        g_log.clear();
        D_00561580[1].function();
    };
    start(0, &g_scripts[0], 7, 0);
    start(1, &g_scripts[1], 8, 3);
    start(2, nullptr, 9, 1);
    D_003F786C = 1;
    frame();
    check(g_log.empty() && threads.wait[1] == 3, "jogo pausado: nada anda");
    D_003F786C = 0;
    g_results = {-1, 2, 5, -1, -1};
    frame();
    check(g_log == " t1:0 r1:7 t0:0 r0:9", "só roda quem não está esperando; vaga sem script usa o nulo");
    check(threads.wait[0] == 2 && threads.wait[1] == 2 && threads.wait[2] == -1 &&
              threads.functions[0].function == 8 && threads.functions[1].function == 9,
          "quem termina sai e os outros descem de vaga");
    frame();
    check(g_log.empty() && threads.wait[0] == 1 && threads.functions[0].time == 2, "a espera conta o tempo");
    frame();
    check(g_log == " t2:2 r2:8 t0:2 r0:9", "o script recebe o tempo em quadros");
    for (int i = 0; i < 5; ++i) frame();
    check(threads.wait[0] == -1 && threads.wait[1] == -1, "todos terminam");

    check(!std::strcmp(LevelScriptThreads_type()->type.name, D_003D01B0) && LevelScriptThreads_type()->base == &D_003FC130 &&
              !std::strcmp(ThreadSystem_LevelScriptFunction_22_type()->name, D_003D0180) && !std::strcmp(ScriptFunction_type()->name, D_003D2B18) &&
              !std::strcmp(LevelScriptFunction_type()->name, D_003C9750),
          "RTTI montado no primeiro uso");
    static FreeHooks hooks = {nullptr, nullptr, [](void*) { ++g_released; }};
    D_003FAEEC = &hooks;
    level_script_threads_exit();
    check(g_released == 0 && threads.vtable == D_003B66E0, "destruir o agendador global não libera memória");
    LevelScriptThreads_destroy(&threads, 3);
    check(g_released == 1, "o destrutor com a opção de liberar chama o free uma vez");
    LevelScriptFunction_destroy(&threads.functions[0], 3);
    LevelScriptFunction_destroy(&threads.functions[1], 2);
    check(g_released == 2 && threads.functions[0].vtable == D_003B1948 && threads.functions[0].base_vtable == D_003B7050,
          "o mesmo vale para uma vaga avulsa");
    D_003FAEEC = nullptr;
    return finish();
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
