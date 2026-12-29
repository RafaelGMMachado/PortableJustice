#include "../include/function_names.h"
#include "../include/common.h"

/* No arquivo, deslocamento a partir do início do pacote; depois de relocado, ponteiro. */
typedef union Ref175520 {
    s32 off;
    char *ptr;
} Ref175520;

typedef struct Entry175520 {
    Ref175520 name;
    Ref175520 data;
    s32 size;
} Entry175520;

typedef struct Pack175520 {
    u16 count;
    u16 pad2;
    Entry175520 entries[1];
} Pack175520;

extern char D_003D02D8[];
extern char D_003D02F8[];
extern const char D_003F7B30[];
extern const char D_003F7B88[];
extern const char D_003F7B90[];
extern const char D_003F7B98[];
extern const char D_003F7BA0[];
extern const char D_003F7BA8[];

extern void FUN_0017b438(const char *, s32);
extern s32 FUN_00175228(const char *, const char *);
extern void FUN_00350a48(const char *, ...);
extern void lib_memcpy(void *, const void *, s32);
extern s32 FUN_001752c0(const char *, void *, s32);
extern char *lib_strrchr(const char *, s32);
extern s32 lib_strcmp(const char *, const char *);
extern void FUN_00106648(void *);

static inline char *reloc(char *p, const char *base) {
    return p + (base - (char *) 0);
}

s32 FUN_00175520(Pack175520 *pack) {
    s32 n = pack->count;
    char *last = 0;
    s32 i = 0;
    s32 freed = 0;
    Entry175520 *entries = pack->entries;

    FUN_0017b438(D_003D02D8, 0x196);
    for (; i < n; i++) {
        Entry175520 *e = &entries[i];
        s32 skip;

        e->data.ptr = reloc(e->data.ptr, (char *) pack);
        e->name.ptr = reloc(e->name.ptr, (char *) pack);
        FUN_00175228(e->name.ptr, D_003F7B88);
        skip = FUN_00175228(e->name.ptr, D_003F7B90);
        skip |= FUN_00175228(e->name.ptr, D_003F7B98);
        skip |= FUN_00175228(e->name.ptr, D_003F7BA0);
        skip |= FUN_00175228(e->name.ptr, D_003F7BA8);
        if (last < e->data.ptr) {
            s32 j;
            s32 same;

            if (e->size == 0) {
                FUN_00350a48(D_003D02F8, e->name.ptr);
                *(s32 *) 0 = 0;
            }
            last = e->data.ptr;
            if (freed > 0) {
                s32 j;

                for (j = i + 1; j < n; j++) {
                    if (reloc(entries[j].data.ptr, (char *) pack) == entries[i].data.ptr) {
                        entries[j].data.off = entries[j].data.off - freed;
                    }
                }
                entries[i].data.ptr -= freed;
                lib_memcpy(entries[i].data.ptr, last, entries[i].size);
            }
            same = 0;
            for (j = 0; j < i; j++) {
                if (entries[i].data.ptr == entries[j].data.ptr) {
                    same++;
                }
            }
            for (j = i + 1; j < n; j++) {
                if (entries[i].data.ptr == reloc(entries[j].data.ptr, (char *) pack)) {
                    same++;
                }
            }
            if (same > 0) {
                skip = 0;
            }
            if (skip != 0) {
                s32 k;

                freed += entries[i].size;
                freed &= ~0x7F;
                for (k = i; k < n; k++) {
                    entries[k] = entries[k + 1];
                }
                n--;
                i--;
                pack->count--;
            } else {
                freed += FUN_001752c0(entries[i].name.ptr, entries[i].data.ptr, entries[i].size);
                freed &= ~0x7F;
            }
        }
    }
    for (i = 0; i < n; i++) {
        Entry175520 *e = &entries[i];
        char *ext = lib_strrchr(e->name.ptr, '.');

        if (ext != 0 && lib_strcmp(ext + 1, D_003F7B30) == 0) {
            FUN_00106648(e->data.ptr);
        }
    }
    FUN_0017b438(D_003D02D8, 0x223);
    return freed;
}
