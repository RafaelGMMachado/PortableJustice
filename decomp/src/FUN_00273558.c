typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Marker {
    char p000[0x52C];
    s32 id;                 /* 0x52C */
} Marker;

typedef struct Self {
    char p000[0x7C];
    Marker *marker[2];      /* 0x7C */
    s32 id[2];              /* 0x84 */
    char p08C[0x14];
    char *name;             /* 0xA0 */
} Self;

extern s32 D_003FACF8[2];
extern void *D_003F7AE0;
extern Marker *FUN_00171380(void *, s32);
extern Marker *FUN_0016ec38(char *, s32);
extern void FUN_0016b9f0(Marker *, s32);
extern void FUN_0016ba78(Marker *, f32);
extern void FUN_0016ba80(Marker *, s32);
extern void FUN_0016ec30(Marker *, s32);

void FUN_00273558(Self *self, s32 i)
{
    if (self->name != 0 && self->marker[i] == 0) {
        self->marker[i] = FUN_00171380(D_003F7AE0, self->id[i]);
        if (self->marker[i] == 0) {
            self->marker[i] = FUN_0016ec38(self->name, i == 1);
            FUN_0016b9f0(self->marker[i], 0xF);
            FUN_0016ba78(self->marker[i], -1.0f);
            FUN_0016ec30(self->marker[i], D_003FACF8[i]);
            self->id[i] = self->marker[i]->id;
        } else {
            FUN_0016ba78(self->marker[i], -1.0f);
            FUN_0016ba80(self->marker[i], 1);
        }
    }
}
