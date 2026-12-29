#pragma once
// O que a tarefa "HUD Run" (func_001694A0) usa: a lista de janelas, as barras de vida do chefe e dos inimigos e as referências a eles.

namespace jlh::game {

void read_hud();
void print_hud();
void end_hud_frame();  // os inimigos perdem vida

}  // namespace jlh::game
