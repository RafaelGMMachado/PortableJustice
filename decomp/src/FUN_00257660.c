typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

void FUN_002576d8(void *, s32, s32, s32, s32);
void FUN_00257858(void *, s32, s32, s32, s32);

static inline void *vcall_138(void *obj) {
    void *vp = *(void **)obj;
    void *adj = (char *)obj + *(s16 *)((char *)vp + 0x138);
    return ((void *(*)(void *))(*(void **)((char *)vp + 0x13C)))(adj);
}

void FUN_00257660(void *arg0) {
    u32 pad[4];
    asm("" : "=m"(pad));
    FUN_002576d8(vcall_138(arg0), -1, -1, -1, -1);
    FUN_00257858(vcall_138(arg0), -1, -1, -1, -1);
}
