// Os botões que o jogo mostra: nos textos (14 desenhos no fim da fonte), na roda dos poderes e nos menus. Aqui eles viram as teclas ou os botões de Xbox ou de PlayStation.
#pragma once

#include "../input/pad.hpp"

namespace jlh::app {

enum class ButtonStyle { automatic, ps2, keys, xbox, playstation };  // automático: conforme o que a pessoa usou por último

// Deixa as imagens que o jogo carregou com os desenhos do estilo pedido. Chamar entre dois quadros.
// Os textos e a roda dos poderes mostram as teclas do personagem; os menus, e os textos dentro deles, as dos menus.
void showButtons(ButtonStyle style, const input::PadConfig& hero, const input::PadConfig& menus);
void buttonsChanged();  // as teclas mudaram: desenhar de novo

}  // namespace jlh::app
