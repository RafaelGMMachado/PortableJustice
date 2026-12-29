/* Duracao da sequencia em segundos: o maior fim entre as chaves (inicio em quadros de 60 Hz mais o
   tamanho do som). Nomes sao hipoteses. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { u8 pad00[0x10]; s32 format; u8 pad14[0x18]; s32 bytes; } Sound;
typedef struct { s32 pad0; Sound *sound; } Slot;
typedef struct { s32 frame; s16 slot; u8 pad06[0x16]; } Key;
typedef struct { u8 pad00[0x34]; Slot *slots; Key *keys; } Self;

extern s32 FUN_001a43a8(s32 format);

static inline Key *key_at(Self *self, s32 i)
{
    return (Key *)(i * sizeof(Key) + (__SIZE_TYPE__)self->keys);
}

f32 FUN_001a3598(Self *self)
{
    f32 longest = 0.0f;
    s32 i;

    if (self->keys != 0) {
        for (i = 0; key_at(self, i)->frame < 0x7FFFFFFF; i++) {
            u32 base = (u32)(__SIZE_TYPE__)self->keys;
            Key *k = (Key *)(__SIZE_TYPE__)((u32)i * sizeof(Key) + base);
            f32 end = (f32)k->frame * (1.0f / 60.0f);

            if (k->slot >= 0) {
                Sound *s = self->slots[k->slot].sound;

                if (s != 0) {
                    s32 samples = (s->bytes >> 4) * 28;

                    end += (f32)samples / (f32)FUN_001a43a8(s->format);
                }
            }
            if (longest < end)
                longest = end;
        }
    }
    return longest;
}
