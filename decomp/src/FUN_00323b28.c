/* amx_Register (Small/Pawn, amx.c): liga as funções nativas do script às da lista. */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define PACKED __attribute__((packed))

typedef s32 (*AMX_NATIVE)(void *amx, s32 *params);

typedef struct {
    const char *name PACKED;
    AMX_NATIVE func PACKED;
} PACKED AMX_NATIVE_INFO;

typedef struct {
    u32 address PACKED;
    char name[20] PACKED;
} PACKED AMX_FUNCSTUB;

typedef struct {
    u32 address PACKED;
    u32 nameofs PACKED;
} PACKED AMX_FUNCSTUBNT;

typedef struct {
    s32 size PACKED;
    u16 magic PACKED;
    char file_version PACKED;
    char amx_version PACKED;
    s16 flags PACKED;
    s16 defsize PACKED;
    s32 cod PACKED;
    s32 dat PACKED;
    s32 hea PACKED;
    s32 stp PACKED;
    s32 cip PACKED;
    s32 publics PACKED;
    s32 natives PACKED;
    s32 libraries PACKED;
} PACKED AMX_HEADER;

typedef struct {
    u8 *base PACKED;
} PACKED AMX;

extern AMX_NATIVE FUN_00323a60(char *name, AMX_NATIVE_INFO *list, s32 number); /* findfunction */

#define AMX_ERR_NONE 0
#define AMX_ERR_NOTFOUND 19

#define NUMENTRIES(hdr, field, nextfield) \
    ((s32)((hdr->nextfield - hdr->field) / hdr->defsize))
#define GETENTRY(hdr, table, index) \
    (AMX_FUNCSTUB *)((u8 *)(hdr) + (u32)(hdr)->table + index * (hdr)->defsize)
#define USENAMETABLE(hdr) ((u16)(hdr)->defsize == sizeof(AMX_FUNCSTUBNT))
#define GETENTRYNAME(hdr, entry) \
    (USENAMETABLE(hdr) ? (char *)((u8 *)(hdr) + (u32)((AMX_FUNCSTUBNT *)(entry))->nameofs) : (entry)->name)

s32 FUN_00323b28(AMX *amx, AMX_NATIVE_INFO *list, s32 number)
{
    AMX_FUNCSTUB *func;
    AMX_HEADER *hdr;
    s32 i, numnatives, err;
    AMX_NATIVE funcptr;

    hdr = (AMX_HEADER *)amx->base;
    numnatives = NUMENTRIES(hdr, natives, libraries);

    err = AMX_ERR_NONE;
    func = GETENTRY(hdr, natives, 0);
    for (i = 0; i < numnatives; i++) {
        if (func->address == 0) {
            funcptr = (list != 0) ? FUN_00323a60(GETENTRYNAME(hdr, func), list, number) : 0;
            if (funcptr != 0)
                func->address = (u32)(__PTRDIFF_TYPE__)funcptr; /* o campo do AMX tem 32 bits: num port de 64 bits, trocar por tabela de índices */
            else
                err = AMX_ERR_NOTFOUND;
        }
        func = (AMX_FUNCSTUB *)((u8 *)func + hdr->defsize);
    }
    return err;
}
