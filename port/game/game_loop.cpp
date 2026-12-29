#include "../../decomp/include/function_names.h"
#include "game_loop.hpp"

#include "globals.hpp"

extern "C" {
void pad_read_all();                  // lê os controles
void FUN_001816e0(int32_t, int32_t);  // hipótese: avança a cena, quando é ela que controla o jogo
}

namespace jlh::game {

void run_frame() {
    int32_t steps = frame_steps_due();
    if (steps > 2) steps = 2;
    if (D_003F7D52 != 0) {
        FUN_001816e0(0, 0);
    } else {
        pad_read_all();
        core_run_steps(steps);
    }
    task_run_all(0, kTaskDraw);
}

}  // namespace jlh::game
