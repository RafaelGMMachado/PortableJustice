// O recorte dos textos (a biografia que rola), como o das listas: ver flash_clip.c.
#include "../../decomp/include/function_names.h"
#define FUN_0014d8b0 port_text_clip
#include "../../decomp/src/FUN_0014d8b0.c"
#undef FUN_0014d8b0

extern float port_across;

static s32 narrowed(s32 x)
{
    const s32 width = screen_width();
    return x <= 0 || x >= width ? x : (s32)(width * 0.5f + (x - width * 0.5f) * port_across + 0.5f);
}

void text_set_clip(s32 x0, s32 y0, s32 x1, s32 y1)
{
    if (port_across == 1.0f)
        port_text_clip(x0, y0, x1, y1);
    else
        port_text_clip(narrowed(x0), y0, narrowed(x1), y1);
}
