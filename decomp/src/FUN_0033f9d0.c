#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    /* 0x00 */ u8 *cur;
    /* 0x04 */ u8 *vif;
    /* 0x08 */ u8 *gif;
    /* 0x0C */ u8 *direct;
} Packet;

typedef struct { f32 x0, x1, y0, y1; } Rect;

extern s32 screen_scale_x(f32 x);
extern s32 FUN_0019c088(f32 y);

static inline void add32(Packet *p, u32 value)
{
    u8 *c = p->cur;

    *(u32 *)c = value;
    p->cur = c + 4;
}

static inline void addReg(Packet *p, u64 value, u64 reg)
{
    *(u64 *)p->cur = value;
    *(u64 *)(p->cur + 8) = reg;
    p->cur += 16;
}

void flash_set_scissor(Packet *p, s32 scissor, Rect *r)
{
    u8 *c;

    p->vif = p->cur;
    p->cur += 8;
    add32(p, 0x11000000);
    c = p->cur;
    while (((__SIZE_TYPE__)c & 0xF) != 0xC)
        *c++ = 0;
    p->cur = c;
    p->direct = p->cur;
    add32(p, 0x50000000);
    *(u64 *)p->cur = ((u64)0x8000 << 45) | 0x8000;
    *(u64 *)(p->cur + 8) = 0xE;
    p->gif = p->cur;
    p->cur += 16;
    addReg(p, 0, 0x3F);
    addReg(p, 0, 6);
    addReg(p, 0x61, 0x14);
    addReg(p, 0x44, 0x42);
    addReg(p, 0x3001D, 0x47);
    if (scissor && r) {
        s32 x0, y0, x1, y1;

        x0 = screen_scale_x(r->x0);
        asm("" : "=r"(x0) : "0"(x0));
        x0 <<= 1;
        y0 = FUN_0019c088(r->y0);
        x1 = screen_scale_x(r->x1);
        y1 = FUN_0019c088(r->y1);
        x1 <<= 1;

        addReg(p, (s64)x0 | ((s64)x1 << 16) | ((s64)y0 << 32) | ((s64)y1 << 48), 0x40);
    }
}
