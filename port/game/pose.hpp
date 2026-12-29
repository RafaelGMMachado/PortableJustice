#include "../../decomp/include/function_names.h"
#pragma once
// Pose das animações (FUN_00105950): os estados das chaves, os dois microprogramas da VU0 e o comando "pose" do game_tool.
#include <cstddef>
#include <cstdint>
#include <functional>

#include "globals.hpp"

namespace jlh::game {

// Até onde uma animação foi lida: por osso, a posição e o giro com a variação de cada um.
struct PoseState {
    const uint8_t* stream;
    int32_t bit, time;
    PoseState *previous, *next;  // fila de reuso
    AnimationSlot* owner;
    int16_t angle, pad;
    uint8_t tracks[64][60];
};
static_assert(sizeof(PoseState) == 0xF1C && offsetof(PoseState, tracks) == 0x1C);

// Lê a fila inteira de estados. `owner_at` e `stream_at` traduzem os números do caso (nunca negativos).
void read_pose_states(const std::function<AnimationSlot*(int32_t)>& owner_at,
                      const std::function<const uint8_t*(int32_t)>& stream_at);
void print_pose_states(const std::function<int32_t(const AnimationSlot*)>& owner_number);
PoseState* pose_state(int32_t number);  // os do caso, na ordem da fila
uint32_t pose_hash(const void* data, size_t size);
int32_t run_poses();  // comando "pose" do game_tool: só FUN_00105950, sobre animações dadas

}  // namespace jlh::game

extern "C" {
extern jlh::game::PoseState *D_003FA904, *D_003FA908;  // fila dos estados: o último e o usado há mais tempo
void anim_blend_poses(void* blend, int32_t fallback);
// Os microprogramas 0x10 e 0x20 da VU0 (chamados por FUN_00105950).
void pose_start();
void pose_bone(const int16_t* base, const float* pose, int32_t parent, int16_t* matrix);
}
