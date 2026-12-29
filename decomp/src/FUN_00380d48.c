/* FUN_00380d48 (LevelScriptFunction): copia o argumento para a primeira vaga livre. Nomes sao hipoteses. */
typedef unsigned short u16; typedef int s32;

typedef struct Data { char base[0xC]; u16 c; char padE[6]; } Data;
typedef struct Script { void *vt; s32 used[0x16]; Data arg[0x16]; } Script;

extern void FUN_0019d0c0(Data *, Data *);

static inline void data_assign(Data *d, Data *s) {
    FUN_0019d0c0(d, s);
    d->c = s->c;
}

void FUN_00380d48(Script *self, Data *src) {
    s32 i;

    for (i = 0; i < 0x16; i++) {
        if (self->used[i] < 0) {
            data_assign(&self->arg[i], src);
            self->used[i] = 1;
            break;
        }
    }
}
