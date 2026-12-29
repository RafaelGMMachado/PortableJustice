// objects_tool: exercita as tarefas de objetos do jogo fora do jogo.
//   objects_tool selftest     ordem de atualização, remoção no meio da lista, corte pela câmera e ordem de desenho
//   objects_tool run < caso   quadros de "gameSetObjectVis", "runObjects" e "drawObjects" com objetos falsos
//   objects_tool sort < caso  a ordenação da libc do console
// O formato dos casos está em tests/test_port_objects.py. O código das tarefas vem de decomp/src.
#include "../../decomp/include/function_names.h"
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "ee_float.hpp"
#include "fake_objects.hpp"
#include "libc.hpp"

using namespace jlh::game;

namespace {

void frame() {
    g_log.clear();
    task_gameSetObjectVis();
    g_log += " |";
    task_runObjects();
    g_log += " |";
    task_drawObjects();
    ++D_003F736C;
}

int run() {
    read_objects();
    const int frames = next(0, 100000);
    if (!g_ok) {
        std::fprintf(stderr, "caso inválido\n");
        return 1;
    }
    for (int i = 0; i < frames; ++i) {
        frame();
        print_objects();
    }
    print_object_lists();
    return 0;
}

std::vector<uint32_t> g_keys;

int sort() {  // ordena índices de um byte pela chave, como a fila de desenho
    g_keys.resize(next(0, 256));
    std::vector<uint8_t> order;
    for (uint32_t& key : g_keys) {
        key = static_cast<uint32_t>(next());
        order.push_back(static_cast<uint8_t>(order.size()));
    }
    if (!g_ok) return 1;
    lib_qsort(order.data(), static_cast<uint32_t>(order.size()), 1, [](const void* a, const void* b) {
        const uint32_t x = g_keys[*static_cast<const uint8_t*>(a)], y = g_keys[*static_cast<const uint8_t*>(b)];
        return x < y ? -1 : x > y;
    });
    for (uint8_t i : order) std::printf("%d ", i);
    std::printf("\n");
    return 0;
}

int selftest() {
    start_objects(6);
    auto object = [](int number) -> Object& { return g_objects[number - 1]; };
    D_003F7318 = 100000;
    D_003F7D9C = 1000;
    D_003F7D88 = 0x100;
    D_003F736C = 1;
    for (int i = 1; i <= 4; ++i) append(&D_003FAF40, object(i));
    append(&D_005CE840[1], object(5));
    append(&D_005CE880[2], object(6));
    object(2).flags = 0x100;
    object(3).target = 4;
    frame();
    check(g_log == " | u1 u3 u5 |", "atualiza na ordem; pula a flag excluída e quem saiu da lista no meio do laço");
    frame();
    check(g_log == " | u1 u3 u6 |", "os grupos de 15 e de 60 quadros se revezam");
    D_003F786C = 1;
    frame();
    check(g_log == " | |", "jogo pausado: ninguém é atualizado");
    append(&D_003FAF50, object(1));
    frame();
    check(g_log == " | x1 |" && !D_003FAF50 && D_003FAF40->object == &object(2), "a lista de destruição é esvaziada");

    // Planos que aceitam x até 1000; os outros cinco aceitam tudo.
    for (Plane* planes : {D_006BEF60, D_006BF008})
        for (int i = 0; i < 6; ++i) planes[i] = i ? Plane{0, 0, 0, 1} : Plane{-1, 0, 0, 1000};
    D_003F7D90 = 1;
    auto place = [&](int number, float x, uint32_t key, uint32_t colour) {
        object(number).position = {x, 0, 0};
        object(number).radius = 10;
        object(number).key = key;
        object(number).colour = colour;
        append(&D_005CE970[60][(static_cast<int>(x) + 15360) / 256], object(number));
    };
    place(3, 100, 30, 0);
    place(4, 200, 10, 0x80000000);
    place(5, 995, 20, 0);
    place(6, 5000, 5, 0);
    append(&D_003FAF58, object(1));
    frame();
    check(g_log == " | | d5:1 d3:0 d4:0 d1:1", "corta, ordena pela chave, deixa transparentes e fixos para o fim");
    D_003F7318 = 2999;
    frame();
    check(g_log == " | |", "sem espaço no buffer, nada é desenhado");
    return finish();
}

}  // namespace

int main(int argc, char** argv) {
    use_ee_float_rounding();
    const std::string command = argc >= 2 ? argv[1] : "";
    if (command == "selftest") return selftest();
    if (command == "run") return run();
    if (command == "sort") return sort();
    std::fprintf(stderr, "uso: objects_tool selftest | run < caso | sort < caso\n");
    return 2;
}
