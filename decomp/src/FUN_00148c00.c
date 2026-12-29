typedef int s32; typedef unsigned int u32; typedef float f32; typedef unsigned char u8;
u32 FUN_00148c00(u32 color, f32 scale)
{
    s32 r = (color >> 0) & 0xFF;
    s32 g = (color >> 8) & 0xFF;
    s32 b = (color >> 16) & 0xFF;
    u32 a = color >> 24;
    s32 gi = (s32)((f32)g * scale);
    s32 ri = (s32)((f32)r * scale);
    s32 bi = (s32)((f32)b * scale);
    g = gi > -1 ? gi : 0;
    r = ri > -1 ? ri : 0;
    b = bi > -1 ? bi : 0;
    g = g < 0x100 ? g : 0xFF;
    r = r < 0x100 ? r : 0xFF;
    b = b < 0x100 ? b : 0xFF;
    return r | (g << 8) | (b << 16) | (a << 24);
}
