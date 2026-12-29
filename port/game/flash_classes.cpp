// As classes do que um filme Flash põe na tela, com todos os métodos: são os de decomp/src, na ordem do console.
// Posições: 1 destrói; 2 a 16 recebem uma forma do leitor; 20 e 21 dão o nome de um texto e de um sprite; 23 recebe uma tecla;
// 24 desenha; 25 avança; 26 volta ao começo; 27 triangula; 28 prepara a forma em transição; 31 solta.
#include "../../decomp/include/function_names.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>

#include "console_memory.hpp"
#include "cxx_runtime.hpp"
#include "flash_load.hpp"

extern "C" {
void FBitmap_destroy(), FBitmap_v28(), FBitmap_v31(), FButton_destroy(), FButton_v24(),
FButton_v26(), FButton_v31(), FCharacter_v17(), FMorph_destroy(), FMorph_v2(), FMorph_v3(), FMorph_v4(),
FMorph_v5(), FMorph_v6(), FMorph_v28(), FMorph_v16(), FMorph_v31(), FShape_destroy(),
FShape_v8(), FShape_v9(), FShape_v7(), FShape_v10(), FShape_v11(), FShape_v12(), FShape_v13(),
FShape_v14(), FShape_v2(), FShape_v3(), FShape_v4(), FShape_v15(), FShape_v5(), FShape_v6(),
FShape_v28(), FShape_v17(), FShape_v27(), FShape_v24(), FShape_v31(), FSprite_destroy(), FSprite_v26(),
FSprite_v28(), FSprite_v24(), FSprite_v29(), FSprite_v30(), FSprite_v31(),
FButton_v23(), FButton_v25(), FSprite_v23(), FSprite_v25(), FText_destroy(), FText_v31(), FTextField_destroy(), FTextField_v24(), FTextField_v26(), FTextField_v28(),
FTextField_v31(), FButton_v22(), FCharacter_destroy(), FCharacter_v3(), FCharacter_v4(), FCharacter_v5(), FCharacter_v6(),
FCharacter_v7(), FCharacter_v8(), FCharacter_v9(), FCharacter_v10(), FCharacter_v11(), FCharacter_v12(), FCharacter_v13(),
FCharacter_v14(), FCharacter_v15(), FCharacter_v16(), FCharacter_v18(), FCharacter_v19(), FCharacter_v20(), FCharacter_v21(),
FCharacter_v22(), FCharacter_v23(), FCharacter_v24(), FCharacter_v25(), FCharacter_v26(), FCharacter_v27(), FCharacter_v28(),
FCharacter_v29(), FCharacter_v30(), FCharacter_v31(), FMorph_v8(), FMorph_v9(), FSprite_v21();
}

namespace {

void no_method() {}  // 0x0039FC48

// - desenhar uma forma em transição (FUN_0032a398) ou um texto fixo (FUN_0033d888): nenhum filme do jogo tem um;
void not_ported() {
    std::fprintf(stderr, "filme Flash: método sem versão no port\n");
    std::abort();
}

// O nome de um campo de texto (0x0039FFC8, que não está em decomp/src).
const char* text_name(const uint8_t* text) { return *reinterpret_cast<const char* const*>(text + 0x90); }

}  // namespace

#define M(name) {0, 0, reinterpret_cast<void*>(name)},
#define CLASS(name) extern VtableEntry name[33]; VtableEntry name[33]
extern "C" {
CLASS(D_003C7DB0) = {{},  // forma
    M(FShape_destroy) M(FShape_v2) M(FShape_v3) M(FShape_v4) M(FShape_v5) M(FShape_v6) M(FShape_v7)
    M(FShape_v8) M(FShape_v9) M(FShape_v10) M(FShape_v11) M(FShape_v12) M(FShape_v13) M(FShape_v14)
    M(FShape_v15) M(FCharacter_v16) M(FShape_v17) M(FCharacter_v18) M(FCharacter_v19) M(FCharacter_v20) M(FCharacter_v21)
    M(FCharacter_v22) M(FCharacter_v23) M(FShape_v24) M(FCharacter_v25) M(FCharacter_v26) M(FShape_v27) M(FShape_v28)
    M(FCharacter_v29) M(FCharacter_v30) M(FShape_v31)
};
CLASS(D_003C7A98) = {{},  // botão
    M(FButton_destroy) M(no_method) M(FCharacter_v3) M(FCharacter_v4) M(FCharacter_v5) M(FCharacter_v6) M(FCharacter_v7)
    M(FCharacter_v8) M(FCharacter_v9) M(FCharacter_v10) M(FCharacter_v11) M(FCharacter_v12) M(FCharacter_v13) M(FCharacter_v14)
    M(FCharacter_v15) M(FCharacter_v16) M(FCharacter_v17) M(FCharacter_v18) M(FCharacter_v19) M(FCharacter_v20) M(FCharacter_v21)
    M(FButton_v22) M(FButton_v23) M(FButton_v24) M(FButton_v25) M(FButton_v26) M(FCharacter_v27) M(FCharacter_v28)
    M(FCharacter_v29) M(FCharacter_v30) M(FButton_v31)
};
CLASS(D_003C7EB8) = {{},  // sprite
    M(FSprite_destroy) M(no_method) M(FCharacter_v3) M(FCharacter_v4) M(FCharacter_v5) M(FCharacter_v6) M(FCharacter_v7)
    M(FCharacter_v8) M(FCharacter_v9) M(FCharacter_v10) M(FCharacter_v11) M(FCharacter_v12) M(FCharacter_v13) M(FCharacter_v14)
    M(FCharacter_v15) M(FCharacter_v16) M(FCharacter_v17) M(FCharacter_v18) M(FCharacter_v19) M(FCharacter_v20) M(FSprite_v21)
    M(FCharacter_v22) M(FSprite_v23) M(FSprite_v24) M(FSprite_v25) M(FSprite_v26) M(FCharacter_v27) M(FSprite_v28)
    M(FSprite_v29) M(FSprite_v30) M(FSprite_v31)
};
CLASS(D_003C80C8) = {{},  // campo de texto
    M(FTextField_destroy) M(no_method) M(FCharacter_v3) M(FCharacter_v4) M(FCharacter_v5) M(FCharacter_v6) M(FCharacter_v7)
    M(FCharacter_v8) M(FCharacter_v9) M(FCharacter_v10) M(FCharacter_v11) M(FCharacter_v12) M(FCharacter_v13) M(FCharacter_v14)
    M(FCharacter_v15) M(FCharacter_v16) M(FCharacter_v17) M(FCharacter_v18) M(FCharacter_v19) M(text_name) M(FCharacter_v21)
    M(FCharacter_v22) M(FCharacter_v23) M(FTextField_v24) M(FCharacter_v25) M(FTextField_v26) M(FCharacter_v27) M(FTextField_v28)
    M(FCharacter_v29) M(FCharacter_v30) M(FTextField_v31)
};
CLASS(D_003C7990) = {{},  // bitmap
    M(FBitmap_destroy) M(no_method) M(FCharacter_v3) M(FCharacter_v4) M(FCharacter_v5) M(FCharacter_v6) M(FCharacter_v7)
    M(FCharacter_v8) M(FCharacter_v9) M(FCharacter_v10) M(FCharacter_v11) M(FCharacter_v12) M(FCharacter_v13) M(FCharacter_v14)
    M(FCharacter_v15) M(FCharacter_v16) M(FCharacter_v17) M(FCharacter_v18) M(FCharacter_v19) M(FCharacter_v20) M(FCharacter_v21)
    M(FCharacter_v22) M(FCharacter_v23) M(FCharacter_v24) M(FCharacter_v25) M(FCharacter_v26) M(FCharacter_v27) M(FBitmap_v28)
    M(FCharacter_v29) M(FCharacter_v30) M(FBitmap_v31)
};
CLASS(D_003C7BA0) = {{},  // a classe de base
    M(FCharacter_destroy) M(no_method) M(FCharacter_v3) M(FCharacter_v4) M(FCharacter_v5) M(FCharacter_v6) M(FCharacter_v7)
    M(FCharacter_v8) M(FCharacter_v9) M(FCharacter_v10) M(FCharacter_v11) M(FCharacter_v12) M(FCharacter_v13) M(FCharacter_v14)
    M(FCharacter_v15) M(FCharacter_v16) M(FCharacter_v17) M(FCharacter_v18) M(FCharacter_v19) M(FCharacter_v20) M(FCharacter_v21)
    M(FCharacter_v22) M(FCharacter_v23) M(FCharacter_v24) M(FCharacter_v25) M(FCharacter_v26) M(FCharacter_v27) M(FCharacter_v28)
    M(FCharacter_v29) M(FCharacter_v30) M(FCharacter_v31)
};
CLASS(D_003C7CA8) = {{},  // forma em transição
    M(FMorph_destroy) M(FMorph_v2) M(FMorph_v3) M(FMorph_v4) M(FMorph_v5) M(FMorph_v6) M(FCharacter_v7)
    M(FMorph_v8) M(FMorph_v9) M(FCharacter_v10) M(FCharacter_v11) M(FCharacter_v12) M(FCharacter_v13) M(FCharacter_v14)
    M(FCharacter_v15) M(FMorph_v16) M(FCharacter_v17) M(FCharacter_v18) M(FCharacter_v19) M(FCharacter_v20) M(FCharacter_v21)
    M(FCharacter_v22) M(FCharacter_v23) M(not_ported) M(FCharacter_v25) M(FCharacter_v26) M(FCharacter_v27) M(FMorph_v28)
    M(FCharacter_v29) M(FCharacter_v30) M(FMorph_v31)
};
CLASS(D_003C7FC0) = {{},  // texto fixo
    M(FText_destroy) M(no_method) M(FCharacter_v3) M(FCharacter_v4) M(FCharacter_v5) M(FCharacter_v6) M(FCharacter_v7)
    M(FCharacter_v8) M(FCharacter_v9) M(FCharacter_v10) M(FCharacter_v11) M(FCharacter_v12) M(FCharacter_v13) M(FCharacter_v14)
    M(FCharacter_v15) M(FCharacter_v16) M(FCharacter_v17) M(FCharacter_v18) M(FCharacter_v19) M(FCharacter_v20) M(FCharacter_v21)
    M(FCharacter_v22) M(FCharacter_v23) M(not_ported) M(FCharacter_v25) M(FCharacter_v26) M(FCharacter_v27) M(FCharacter_v28)
    M(FCharacter_v29) M(FCharacter_v30) M(FText_v31)
};
}
#undef CLASS
#undef M

namespace jlh::game {

void add_movie_classes() {
    add_console_region(0x003C7DB0, D_003C7DB0, sizeof D_003C7DB0);
    add_console_region(0x003C7A98, D_003C7A98, sizeof D_003C7A98);
    add_console_region(0x003C7EB8, D_003C7EB8, sizeof D_003C7EB8);
    add_console_region(0x003C80C8, D_003C80C8, sizeof D_003C80C8);
    add_console_region(0x003C7990, D_003C7990, sizeof D_003C7990);
    add_console_region(0x003C7BA0, D_003C7BA0, sizeof D_003C7BA0);
    add_console_region(0x003C7CA8, D_003C7CA8, sizeof D_003C7CA8);
    add_console_region(0x003C7FC0, D_003C7FC0, sizeof D_003C7FC0);
}

}  // namespace jlh::game
