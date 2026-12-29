/* Coloca um som (VAG) na memoria do SPU e registra o bloco na tabela D_00697D38. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7F98, 4");
asm(".extern D_003F7F9C, 4");
asm(".extern D_003F7FA0, 4");
asm(".extern D_003F7FA4, 4");
asm(".extern D_003F7FC4, 4");

typedef struct {
    s32 index;
    s32 pad04[2];
    u32 sizeBig;
    s32 pad10[4];
    s32 pitch;
    s32 address;
    u16 loop;
    u16 pad2A;
    s32 size;
    u16 data[1];
} Vag;

typedef struct {
    const char *name;
    Vag *vag;
    s32 end;
    s32 bytes;
    s8 f10;
    s8 looped;
    s8 top;
    s8 f13;
} Block;

extern Block D_00697D38[];
extern s32 D_003F7F98;
extern s32 D_003F7F9C;
extern s32 D_003F7FA0;
extern s32 D_003F7FA4;
extern s32 D_003F7FC4;
extern s32 D_003FB07C;
extern char D_003F7FC8[];
extern char D_003F7FD0[];
extern char D_003D3410[];
extern char D_003D3458[];

extern s32 FUN_001a43a8(u32 value);
extern s32 FUN_001a42e8(Vag *vag);
extern Vag *FUN_001a3000(const char *name, s32 quiet);
extern char *lib_strstr(const char *a, const char *b);
extern void FUN_001a4180(Vag *vag, s32 address);
extern void debug_print(s32 type, const char *message, ...);

s32 FUN_001a31b8(const char *name, Vag *vag, s32 reuseOnly, s32 bytes)
{
    Vag *old;
    s32 address;
    s32 i;
    s32 j;

    vag->size = FUN_001a43a8(vag->sizeBig);
    vag->pitch = FUN_001a42e8(vag);
    old = FUN_001a3000(name, 1);
    if (old != 0 && D_003F7FA0 != 0) {
        vag->address = old->address;
        vag->loop = old->loop;
        goto fail;
    }
    if (reuseOnly) {
        return -1;
    }
    if (D_003F7F98 != 0) {
        address = D_003F7F9C - vag->size;
        address = (address - 0x3F) & ~0x3F;
        D_00697D38[D_003F7FA4].top = 1;
        D_003F7F9C = address;
    } else {
        address = 0x8010;
        if (D_003F7FA4 != 0) {
            for (j = D_003F7FA4 - 1; j >= 0; j--) {
                if (!D_00697D38[j].top) {
                    address = D_00697D38[j].end;
                    break;
                }
            }
        }
        address = (address + 0x3F) & ~0x3F;
        D_00697D38[D_003F7FA4].top = 0;
    }
    if (address + vag->size + 0x400 < 0x200000 - D_003F7FC4) {
        vag->address = address;
        if (lib_strstr(name, D_003F7FC8) != 0) {
            u16 *data = vag->data;

            vag->loop = 1;
            for (i = 0; i < vag->size; i += 16) {
                *(u16 *)((u8 *)data + i) |= 0x200;
                if (i == 0) {
                    data[0] |= 0x400;
                } else if (i / 16 >= vag->size / 16 - 1) {
                    *(u16 *)((u8 *)data + i) |= 0x100;
                }
            }
        }
        FUN_001a4180(vag, address);
    } else {
        vag->address = 0;
        vag->loop = 0;
        debug_print(8, D_003D3410, name);
    }
    D_00697D38[D_003F7FA4].end = address + vag->size;
    *&vag->index = D_003F7FA4;
    D_00697D38[D_003F7FA4].name = name;
    D_00697D38[D_003F7FA4].vag = vag;
    D_00697D38[D_003F7FA4].looped = lib_strstr(name, D_003F7FD0) != 0;
    D_00697D38[D_003F7FA4].f10 = 0;
    D_00697D38[D_003F7FA4].bytes = bytes;
    D_003FB07C += bytes;
    D_003F7FA4++;
    debug_print(8, D_003D3458, D_003F7FA4, name);
    return 0;
fail:
    return -1;
}
