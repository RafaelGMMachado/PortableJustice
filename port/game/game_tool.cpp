// game_tool: o quadro do jogo, com a lista de tarefas real e as tarefas já portadas no mesmo programa.
//   game_tool selftest     ordem das tarefas, passos de lógica, pausa e mudança da lista no meio do laço
//   game_tool run < caso   quadros com objetos e scripts falsos
// O formato dos casos está em tests/test_port_game.py. Provisório: as tarefas que ainda não existem no port, a
// cena, o memory card, o retângulo de escurecimento e o motor do controle só registram a chamada.
#include "../../decomp/include/function_names.h"
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

#include "camera.hpp"
#include "character_select.hpp"
#include "controls.hpp"
#include "ee_float.hpp"
#include "fake_objects.hpp"
#include "fake_scripts.hpp"
#include "game_loop.hpp"
#include "ground.hpp"
#include "hud.hpp"
#include "libc.hpp"
#include "hud_draw.hpp"
#include "automap.hpp"
#include "misc_sync.hpp"
#include "flash_draw.hpp"
#include "flash_frame.hpp"
#include "flash_run.hpp"
#include "floor.hpp"
#include "particle_draw.hpp"
#include "pathfinding.hpp"
#include "pose.hpp"
#include "triangulate.hpp"
#include "world.hpp"

using namespace jlh::game;

namespace {

constexpr int kPorted = 21, kMarkers = 24, kTasks = kPorted + kMarkers;
using TaskFunction = void (*)();

// O que uma tarefa falsa faz na enésima chamada, para mexer na lista ou na pausa no meio do laço.
struct Action {
    int32_t marker, call, kind;  // 0 = tira a tarefa, 1 = registra, 2 = pausa, 3 = cena
    int32_t value, priority, flags;
};
std::vector<Action> g_actions;
int32_t g_card_done;  // resposta do memory card falso
int32_t g_marker_calls[kMarkers];

void marker(int number);
template <int N>
void marker_task() {
    marker(N);
}
template <int... N>
constexpr std::array<TaskFunction, kTasks> all_tasks(std::integer_sequence<int, N...>) {
    return {task_runwater, task_gameSetObjectVis, task_runObjects, task_drawObjects, task_Script, task_deathTask, task_camera, task_gameDrawWorld,
            task_updateParticles, task_transformSceneLight, task_HUD_Run, task_HUD_Draw, task_drawParticles, task_drawFloorSprites, task_gameDrawAutoMap, task_gameMiscSync, task_pathFinding, task_plotroute, task_characterSelectRunTask, task_flashPlayerDraw, task_flashPlayerRun,
            marker_task<N>...};
}
const auto g_tasks = all_tasks(std::make_integer_sequence<int, kMarkers>());

// Os nomes são só para a lista de depuração, menos o desta, que o mapa procura.
void add_task(int32_t task, int32_t priority, int32_t flags) {
    task_add(g_tasks[task], priority, g_tasks[task] == task_deathTask ? D_003CDC78 : "", flags);
}

void marker(int number) {
    // Os botões entram no registro porque só o primeiro passo de lógica e o desenho podem vê-los.
    g_log += " m" + std::to_string(number) + ":" + std::to_string(D_003F7294) + "," +
             std::to_string(D_005ECA50[0].pressed) + "," + std::to_string(D_005CE798[1].repeat);
    const int32_t call = g_marker_calls[number]++;
    for (const Action& action : g_actions) {
        if (action.marker != number || action.call != call) continue;
        if (action.kind == 0) task_remove(g_tasks[action.value]);
        if (action.kind == 1) add_task(action.value, action.priority, action.flags);
        if (action.kind == 2) D_003F786C = action.value;
        if (action.kind == 3) D_003F7D52 = static_cast<int8_t>(action.value);
    }
}

}  // namespace

extern "C" {
void FUN_001816e0(int32_t, int32_t) { g_log += " cena"; }
int32_t card_is_busy() {  // memory card: a operação terminou
    g_log += " cartao?";
    return g_card_done;
}
float lib_sinf(float);     // sinf
float lib_cosf(float);     // cosf
void FUN_00179dc0() { g_log += " cartao!"; }  // memory card: fecha o que estava aberto
}

namespace {

// Os valores da tarefa "runwater". As superfícies e os objetos delas são do mapa (read_world).
void read_water() {
    D_003F7368 = next();
    D_003F8548 = next_float();
    D_003F854C = next_float();
    D_003F8550 = next();
    D_003FB178 = next();
    D_003F7278 = static_cast<uint32_t>(next());
    D_003F853C = next(0, 64);
}

void print_water() {
    std::printf("agua %u %d %d", D_003F7278, D_003FB178, D_003F8550);
    for (int i = 0; i < D_003F853C; ++i) {
        const Water& water = D_003F8544[i];
        if (!water.object) {
            std::printf(" -");
            continue;
        }
        uint32_t hash = 0x811C9DC5;  // FNV-1a das duas grades
        const auto* bytes = reinterpret_cast<const uint8_t*>(&water.grid);
        for (size_t i = 0; i < sizeof water.grid; ++i) hash = (hash ^ bytes[i]) * 0x01000193;
        std::printf(" %d,%08x", water.time, hash);
    }
    std::printf("\n");
}

void read_loop() {
    D_003F7288 = next();
    D_003F729C = static_cast<int8_t>(next());
    D_003FAA88 = next();
    D_003F7874 = next();
    D_003F7878 = next();
    for (Pad* pads : {D_005ECA50, D_005CE798})
        for (int i = 0; i < 2; ++i) {
            pads[i].held = next();
            pads[i].pressed = next();
            pads[i].repeat = next();
        }
    task_remove(task_Script);  // quem monta o agendador já a registra; aqui a ordem é a do caso
    for (int32_t count = next(0, kMaxTasks); g_ok && count > 0; --count) {
        const int32_t task = next(0, kTasks - 1), priority = next();
        add_task(task, priority, next());
    }
    for (int32_t count = next(0, 1000); g_ok && count > 0; --count) {
        Action action;
        action.marker = next(0, kMarkers - 1);
        action.call = next();
        action.kind = next(0, 3);
        action.value = next(action.kind < 2 ? 0 : -128, action.kind < 2 ? kTasks - 1 : 127);
        action.priority = next();
        action.flags = next();
        g_actions.push_back(action);
    }
}

// O estado que as três funções do fim de cada passo leem e escrevem.
void read_step_end() {
    D_003FAC34 = next();
    D_003F75AC = next();
    D_003FAACC = next();
    D_003F75F4 = static_cast<int16_t>(next());
    for (int16_t& wait : D_003FAC30) wait = static_cast<int16_t>(next());
    D_003FABC8 = next();
    D_003FABCC = next(0, 2);
    D_003FABD0 = next(0, 2);
    D_003FABD4 = next();
    for (int32_t* list : {D_003FABD8, D_003FABE0})
        for (int i = 0; i < 2; ++i) list[i] = next();
    D_003FAF8C = next();
    for (int i = 0; i < 2; ++i) D_005ECA50[i].small_frames = next();
    for (Rumble& sent : D_006D1140) {
        sent.big = next();
        sent.small = next();
    }
    for (int8_t& count : D_003F9EB0) count = static_cast<int8_t>(next());
    D_003FBF60[0] = static_cast<uint8_t>(next());
    D_003FBF60[1] = static_cast<uint8_t>(next());
    D_003FAC68 = static_cast<char>(next());
    D_003FAC69 = static_cast<char>(next());
    D_003F78C0 = next();
    D_003F78BF = static_cast<int8_t>(next());
    D_003F72B4 = next();
    auto* level = reinterpret_cast<char*>(&D_00575A18);
    for (size_t i = 0; i < sizeof D_00575A18; ++i) level[i] = static_cast<char>(next());
    D_003FAE2D = static_cast<char>(next());
    for (int32_t* value : {&D_003FAE40, &D_003FAE44, &D_003FAE48, &D_003FAE60, &D_003FAE64, &D_003FAE68, &D_003FAE6C})
        *value = next();
    g_card_done = next(0, 1);
}

void print_step_end() {
    std::printf("fim %d %d %d %d %d %d,%d %d,%d %d,%d", D_003FABC8, D_003FABCC, D_003FABD0, D_003FABD4, D_003FABF4,
                D_003FABD8[0], D_003FABD8[1], D_003FABE0[0], D_003FABE0[1], D_003FABE8[0], D_003FABE8[1]);
    std::printf(" %d %d,%d %d", D_003F75F4, D_003FAC30[0], D_003FAC30[1], D_003FAF8C);
    for (int i = 0; i < 2; ++i)
        std::printf(" %d,%d,%d", D_005ECA50[i].small_frames, D_006D1140[i].big, D_006D1140[i].small);
    std::printf(" %d,%d %d %d %d %d %d ", D_003FBF60[0], D_003FBF60[1], D_003FAC68, D_003FAC69, D_003F78C0,
                D_003F78BF, D_003F72B4);
    for (size_t i = 0; i < sizeof D_00575A18; ++i)
        std::printf("%02x", reinterpret_cast<const uint8_t*>(&D_00575A18)[i]);
    std::printf(" %d %d %d %d %d %d %d\n", D_003FAE40, D_003FAE44, D_003FAE48, D_003FAE60, D_003FAE64, D_003FAE68,
                D_003FAE6C);
}

// Controles: o que a leitura consulta e os buffers do scePad de cada controle lógico.
void read_controls() {
    for (int8_t& pad : D_003FAF90) pad = static_cast<int8_t>(next(0, 1));
    D_003F7E00 = next();
    D_003F7E04 = next();
    D_003F7E0C = next();
    D_003F7E10 = static_cast<uint8_t>(next());
    for (int i = 0; i < 2; ++i) {
        for (char& letter : D_005ECA50[i].name) letter = static_cast<char>(next());
        D_005ECA50[i].connected = next();
        D_005ECA50[i].active = next();
        D_005ECAC0[i].buttons = next();
        D_005ECAC0[i].count = next();
        g_pad_data[i].present = next(0, 1) != 0;
        for (uint8_t& byte : g_pad_data[i].bytes) byte = static_cast<uint8_t>(next(0, 255));
    }
}

void print_hex(const void* data, size_t size) {
    std::printf(" ");
    for (size_t i = 0; i < size; ++i) std::printf("%02x", static_cast<const uint8_t*>(data)[i]);
}

void print_controls() {
    std::printf("controles %d %d", D_003F7E10, D_003F7E0C);
    for (const Pad* pads : {D_005ECA50, D_005CE798})
        for (int i = 0; i < 2; ++i) print_hex(&pads[i], sizeof(Pad));
    print_hex(D_005ECA28, sizeof D_005ECA28);
    print_hex(D_005ECAC0, sizeof D_005ECAC0);
    std::printf("\n");
}

// Nos casos, um ator vai como o número do objeto (0 = nulo).
void to_pointer(void* field) {
    uint32_t number;
    std::memcpy(&number, field, 4);
    Object* actor = number >= 1 && number <= g_objects.size() ? &g_objects[number - 1] : nullptr;
    std::memcpy(field, &actor, 4);
}
void to_number(void* field) {
    Object* actor;
    std::memcpy(&actor, field, 4);
    const uint32_t number = actor ? static_cast<uint32_t>(actor - g_objects.data()) + 1 : 0;
    std::memcpy(field, &number, 4);
}

// A câmera: os blocos dela (os que os outros subsistemas também usam repetem o mesmo valor), os caminhos e o que
// falta dos heróis.
void read_camera_case() {
    read_camera();
    read_paths();
    for (int32_t count = next(0, 1000); g_ok && count > 0; --count) {
        const int32_t number = next(1, static_cast<int32_t>(g_objects.size()));
        if (!g_ok) return;
        g_objects[number - 1].angle = static_cast<int16_t>(next());
        g_objects[number - 1].tall = next_float();
    }
    convert_actors(to_pointer);
}

void print_loop() {
    std::printf("laco %d %d %d %d %d %d", D_003F736C, D_003F7294, D_003F786C, D_003F7D52, D_003F7874, D_003F733C);
    for (const Pad* pads : {D_005ECA50, D_005CE798})
        for (int i = 0; i < 2; ++i) std::printf(" %d,%d", pads[i].pressed, pads[i].repeat);
    std::printf("\ntarefas");
    for (int i = 0; i < D_003F7338; ++i) {
        int task = 0;
        while (task < kTasks && g_tasks[task] != D_00561580[i].function) ++task;
        std::printf(" %d,%d,%d", task, D_00561580[i].priority, D_00561580[i].flags);
    }
    std::printf("\nscript ");
    print_script();
    std::printf("\n");
}

int run() {
    start_draw_buffer();
    read_objects();
    read_script_slots();
    read_script_results();
    read_water();
    read_loop();
    read_step_end();
    read_controls();
    read_camera_case();
    read_world();
    read_hud();
    read_hud_draw();
    read_particle_draw();
    read_floor();
    read_automap();
    read_misc_sync();
    read_paths_state();
    read_character_select();
    read_flash_draw();
    read_flash_run();
    const int32_t frames = next(0, 100000);
    if (!g_ok) {
        std::fprintf(stderr, "caso inválido\n");
        return 1;
    }
    for (int i = 0; i < frames; ++i) {
        g_log.clear();
        run_frame();
        partners_to_original();
        print_objects();
        print_water();
        print_loop();
        print_step_end();
        print_controls();
        convert_actors(to_number);
        with_original_map(print_camera);
        convert_actors(to_pointer);
        print_world();
        print_hud();
        print_hud_draw();
        print_particle_draw();
        print_floor();
        print_automap();
        print_misc_sync();
        print_paths_state();
        print_character_select();
        print_flash_draw();
        print_flash_run();
        end_hud_frame();
        partners_to_native();
        ++D_004D5B78[2];  // o campo da imagem alterna
        ++D_003F7370;  // o vblank, que no console é uma interrupção
    }
    print_object_lists();
    return 0;
}

// Seno e cosseno de cada ângulo da entrada (em bits de float).
int run_sines() {
    for (int32_t count = next(0, 1 << 20); g_ok && count > 0; --count) {
        const float angle = next_float();
        std::printf("%u %u\n", bits(lib_sinf(angle)), bits(lib_cosf(angle)));
    }
    return g_ok ? 0 : 1;
}

int selftest() {
    start_objects(1);
    append(&D_003FAF40, g_objects[0]);
    level_script_threads_get();
    D_00575E50.wait[0] = 0;
    g_results = {1, 1, 1, 1};
    add_task(2, 10, 0);                // runObjects
    add_task(kPorted + 0, 30, 1);      // desenho
    add_task(kPorted + 1, 20, 0);      // lógica
    add_task(kPorted + 2, 20, 0);      // mesma prioridade: entra depois
    D_003F7288 = 1;
    D_003FAF90[1] = 1;
    auto pad = [](int which, uint16_t held) {  // bits do scePad, 1 = apertado
        g_pad_data[which] = {true, {0, 0x79, static_cast<uint8_t>(~(held >> 8)), static_cast<uint8_t>(~held),
                                    128, 128, 128, 128}};
    };
    pad(0, 0);
    auto frame = [] {
        g_log.clear();
        run_frame();
    };
    frame();
    check(g_log == " u1 m1:0,0,0 m2:0,0,0 t0:0 r0:2147483647 m0:0,0,0",
          "a lógica roda em ordem de prioridade, e o desenho no fim");
    check(D_003F736C == 1, "um passo conta um quadro");
    D_003F729C = 1;
    pad(0, 0x0005);
    frame();
    check(D_003F736C == 3 && g_log.find(" m1:0,5,0") != std::string::npos && g_log.find(" m1:1,0,0") != std::string::npos &&
              g_log.find(" m0:1,5,0") != std::string::npos,
          "com dois passos, o botão vale no primeiro e no desenho");
    check(D_005ECA50[0].held == 5 && D_005ECA50[0].connected == 15 && D_005ECA50[0].active == 300 &&
              D_005CE798[0].held == 5 && D_005ECA28[0].buttons == 5,
          "a leitura dos controles preenche o estado filtrado, o bruto e o resumo");
    D_003F786C = 1;
    frame();
    check(D_003F736C == 3 && g_log.find(" u1") == std::string::npos && g_log.find(" r0") == std::string::npos,
          "jogo pausado: objetos, script e contador param");
    D_003F786C = 0;
    D_003F729C = 0;
    g_actions = {{1, g_marker_calls[1], 0, kPorted + 1, 0, 0}};
    frame();
    check(g_log.find(" m2") != std::string::npos, "quem se tira da lista não faz a seguinte ser pulada");
    D_003F7D52 = 1;
    frame();
    check(g_log == " cena m0:0,0,0", "na cena, a lista só desenha");
    D_003F7D52 = 0;
    D_005ECA50[1].small_frames = 1;
    D_003F729C = 0;
    frame();
    check(g_log.find(" motor1:0,1,0") != std::string::npos && D_006D1140[1].small == 1,
          "o motor do controle só é chamado quando a vibração muda");
    D_003FAC34 = 1;
    D_003F75F4 = 1;
    frame();
    check(D_003F75F4 == 0 && D_003FAC68 == 0,
          "sem jogador ativo, a contagem chega ao fim e a tarefa de morte é registrada");
    D_003FAC34 = 0;
    frame();
    check(g_log.find(" escuro0,0,640,448,7,67108864") != std::string::npos && D_003F78C0 == 4,
          "a tarefa de morte escurece a tela aos poucos");
    return finish();
}

}  // namespace

// A biblioteca de texto: atoi e atoff de cada texto (em hexadecimal), e um número nos quatro formatos que os filmes usam.
int run_text_numbers() {
    for (int32_t count = next(0, 1 << 20); g_ok && count > 0; --count) {
        char text[128] = {}, shown[2][128];
        read_bytes(reinterpret_cast<uint8_t*>(text), static_cast<size_t>(next(0, 127)));
        const float number = next_float();
        lib_sprintf(shown[0], "%g", static_cast<double>(number));
        lib_sprintf(shown[1], "%f", static_cast<double>(number));
        std::printf("%d %u %s %s\n", lib_atoi(text), bits(lib_atoff(text)), shown[0], shown[1]);
    }
    return g_ok ? 0 : 1;
}

int main(int argc, char** argv) {
    use_ee_float_rounding();
    const std::string command = argc == 2 ? argv[1] : "";
    if (command == "selftest") return selftest();
    if (command == "run") return run();
    if (command == "ground") return ground_heights();
    if (command == "pose") return run_poses();
    if (command == "caminhos") return run_paths();
    if (command == "doubles") return run_doubles();
    if (command == "conversoes") return run_wide_conversions();
    if (command == "filme") return run_movie_frames();
    if (command == "abre") return run_movie_loads();
    if (command == "triangulos") return run_triangles();
    if (command == "textos") return run_text_numbers();
    if (command == "escolha") return run_character_select();
    if (command == "blocks") {
        print_block_sizes();
        return 0;
    }
    if (command == "hud-globals") {
        print_hud_draw_globals();
        return 0;
    }
    if (command == "sine") return run_sines();
    std::fprintf(stderr, "uso: game_tool selftest | blocks | hud-globals | sine < angulos | run < caso | ground < caso | pose < caso | caminhos < caso | doubles < contas | escolha < casos | conversoes < valores | filme < quadros | abre < filmes | triangulos < contornos | textos < valores\n");
    return 2;
}
