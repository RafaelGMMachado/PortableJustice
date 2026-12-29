/* FUN_001cd560: altura do objeto a partir do chao sob ele (com minimo). Nomes sao hipoteses. */
typedef short s16; typedef int s32; typedef float f32;

typedef struct VGet { s16 delta; s16 index; void *(*fn)(void *); } VGet;
typedef struct VF { s16 delta; s16 index; f32 (*fn)(void *); } VF;
typedef struct Any { char *vt; } Any;
typedef struct Self { char *vt; char pad4[0x774]; f32 height; } Self;

extern f32 D_003FAC58;
extern f32 D_003FAC5C;

static inline f32 fmax_(f32 a, f32 b) {
    f32 r;
#if defined(__mips__)
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
#else
    r = a > b ? a : b;
#endif
    return r;
}

static inline Any *get_body(Self *o) {
    VGet *e = (VGet *)(o->vt + 0x138);
    return (Any *)e->fn((char *)o + e->delta);
}

static inline f32 get_ground(Any *o) {
    VF *e = (VF *)(o->vt + 0x80);
    return e->fn((char *)o + e->delta);
}

void FUN_001cd560(Self *self) {
    f32 y = get_ground(get_body(self));

    if (y == -1000000.0f) {
        y = D_003FAC5C;
    }
    self->height = D_003FAC58 + fmax_(y, D_003FAC5C);
}
