/* Resolve os recursos de animacao do objeto conforme o tipo dele. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 i; void *f; } VE;
#define VENT(o, off) ((VE *)((o)->vt + (off)))

typedef struct Res { s32 a; s32 b; } Res;
typedef struct Obj {
    char pad[0x64C];
    char *vt;
    char *table;
    const char *names[9];
    s32 ids[9];
    char pad69C[0x6A8 - 0x69C];
    s32 current;
    s32 val;
    char pad6B0[0x7B4 - 0x6B0];
    s32 anim[3];
} Obj;

extern s32 D_003F78D4[1];
extern char D_003CFD30[];
extern char D_003CFD40[];
extern char D_003CFD50[];
extern char D_003CFCE0[];
extern char D_003CEA18[];
extern const char *D_003A5728[];
extern Res *lump_find_entry(s32 a, const char *name, s32 f);
extern void debug_print(s32 a, const char *b, const char *c);

static inline s32 get_kind(Obj *o)
{
    VE *e = VENT(o, 0x30);
    return ((s32 (*)(void *))e->f)((char *)o + e->d);
}

static inline char *get_name(Obj *o)
{
    VE *e = VENT(o, 0xA0);
    return ((char *(*)(void *))e->f)((char *)o + e->d);
}

void HUDTipMessage_v22(Obj *self)
{
    s32 i;

    if (get_kind(self) == 5) {
        self->anim[0] = lump_find_entry(D_003F78D4[0], D_003CFD30, 1)->b;
        self->anim[1] = lump_find_entry(D_003F78D4[0], D_003CFD40, 1)->b;
        self->anim[2] = lump_find_entry(D_003F78D4[0], D_003CFD50, 1)->b;
    } else {
        self->table = D_003CEA18;
        for (i = 0; i < 9; i++) {
            self->ids[i] = lump_find_entry(D_003F78D4[0], D_003A5728[i], 1)->b;
            self->names[i] = D_003A5728[i];
        }
    }
    if (self->val == 0) {
        if (*get_name(self) != 0) {
            Res *r = lump_find_entry(D_003F78D4[0], get_name(self), 1);
            if (r == 0) {
                debug_print(0x800, D_003CFCE0, get_name(self));
            } else {
                self->val = r->b;
            }
        }
    }
    self->current = -1;
}
