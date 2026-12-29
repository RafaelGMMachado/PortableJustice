/* FUN_001bf978: nome do recurso de um personagem (`kind`) para o `slot` pedido, conforme a variante atual; no
 * slot 3 ajusta os multiplicadores de `r`. Nomes e layout são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Rec {
    char _00[0x1C];
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    char _30[8];
    f32 f38;
    f32 f3C;
} Rec;

extern char D_00575A22[];
extern char D_003D6168[], D_003D6178[], D_003D6188[];
extern char D_003D6198[];
extern char D_003D61A8[];
extern char D_003D61B8[];
extern char D_003D61C8[];
extern char D_003D61D8[];
extern char D_003D61E8[];
extern char D_003D61F8[];
extern char D_003D6208[];
extern char D_003D6218[];
extern char D_003D6228[];
extern char D_003D6238[];
extern char D_003D6248[];
extern char D_003D6258[];
extern char D_003D6268[];
extern char D_003D6278[];
extern char D_003D6288[];
extern char D_003D6298[];
extern char D_003D62A8[];
extern char D_003D62B8[];
extern char D_003D62C8[];
extern char D_003D62D8[];
extern char D_003D62E8[];
extern char D_003D62F8[];
extern char D_003D6308[];
extern char D_003D6318[];
extern char D_003D6328[];
extern char D_003D6338[];
extern char D_003D6348[];
extern char D_003D6358[];
extern char D_003D6368[];
extern char D_003D6378[];
extern char D_003D6388[];
extern char D_003D6398[];
extern char D_003D63A8[];
extern char D_003D63B8[];
extern char D_003D63C8[];
extern char D_003D63D8[];
extern char D_003D63E8[];
extern char D_003D63F8[];
extern char D_003D6408[];
extern char D_003D6418[];
extern char D_003D6428[];
extern char D_003D6438[];
extern char D_003D6448[];
extern char D_003D6458[];

extern s32 lib_atoi(const char *);
extern s32 FUN_00176b68(const char *);
extern void FUN_001c04b8(char *, s32);
extern char *FUN_001c0478(s32);
extern s32 FUN_001c0210(s32);

char *FUN_001bf978(char *name, s32 kind, s32 slot, Rec *r)
{
    s32 n;

    if (kind == 3 && (lib_atoi(D_00575A22) == 11 || FUN_00176b68(D_003D6168))) {
        switch (slot) {
        case 0:
            FUN_001c04b8(D_003D6168, 3);
            return D_003D6168;
        case 1:
            return D_003D6178;
        case 2:
            return D_003D6188;
        case 3:
            return 0;
        }
    }
    if (!name && !slot)
        name = FUN_001c0478(kind);
    n = FUN_001c0210(kind);
    if (n > 0) {
        switch (kind) {
        case 0:
            if (slot == 0) {
                if (n == 1) {
                    name = D_003D6198;
                } else if (n == 2) {
                    name = D_003D61A8;
                } else {
                    name = D_003D61B8;
                }
            } else if (slot == 1) {
                if (n == 1) {
                    name = D_003D61C8;
                } else if (n == 2) {
                    name = D_003D61D8;
                } else {
                    name = D_003D61E8;
                }
            } else if (slot == 2) {
                if (n == 1) {
                    name = D_003D61F8;
                } else if (n == 2) {
                    name = D_003D6208;
                } else {
                    name = D_003D6218;
                }
            } else if (slot == 3) {
                if (n == 1) {
                    r->f38 = 0.1f; r->f28 = 0.95f;
                } else if (n == 2) {
                    r->f28 = 1.13f; r->f20 = 0.92f;
                } else {
                    r->f24 = 1.25f; r->f38 = -0.1f;
                }
            }
            break;
        case 1:
            if (slot == 0) {
                if (n == 1) {
                    name = D_003D6228;
                } else {
                    name = D_003D6238;
                }
            } else if (slot == 1) {
                if (n == 1) {
                    name = D_003D6248;
                } else {
                    name = D_003D6258;
                }
            } else if (slot == 2) {
                if (n == 1) {
                    name = D_003D6268;
                } else {
                    name = D_003D6278;
                }
            } else if (slot == 3) {
                if (n == 1) {
                    r->f38 = 0.08f; r->f3C = -0.05f;
                } else {
                    r->f28 = 1.06f; r->f3C = -0.05f;
                }
            }
            break;
        case 2:
            if (slot == 0) {
                if (n == 1) {
                    name = D_003D6288;
                } else {
                    name = D_003D6298;
                }
            } else if (slot == 1) {
                if (n == 1) {
                    name = D_003D62A8;
                } else {
                    name = D_003D62B8;
                }
            } else if (slot == 2) {
                if (n == 1) {
                    name = D_003D62C8;
                } else {
                    name = D_003D62D8;
                }
            } else if (slot == 3) {
                if (n == 1) {
                    r->f3C = 0.2f; r->f28 = 0.95f;
                } else {
                    r->f2C = 1.3f; r->f1C = 0.97f;
                }
            }
            break;
        case 3:
            if (slot == 0) {
                if (n == 1) {
                    name = D_003D62E8;
                } else {
                    name = D_003D62F8;
                }
            } else if (slot == 1) {
                if (n == 1) {
                    name = D_003D6308;
                } else {
                    name = D_003D6318;
                }
            } else if (slot == 2) {
                if (n == 1) {
                    name = D_003D6328;
                } else {
                    name = D_003D6338;
                }
            } else if (slot == 3) {
                if (n == 1) {
                    r->f24 = 1.1f; r->f28 = 0.95f;
                } else {
                    r->f1C = 1.06f; r->f24 = 0.9f;
                }
            }
            break;
        case 4:
            if (slot == 0) {
                if (n == 1) {
                    name = D_003D6348;
                } else {
                    name = D_003D6358;
                }
            } else if (slot == 1) {
                if (n == 1) {
                    name = D_003D6368;
                } else {
                    name = D_003D6378;
                }
            } else if (slot == 2) {
                if (n == 1) {
                    name = D_003D6388;
                } else {
                    name = D_003D6398;
                }
            } else if (slot == 3) {
                if (n == 1) {
                    r->f1C = 1.03f; r->f28 = 0.95f;
                } else {
                    r->f2C = 1.2f; r->f1C = 0.98f;
                }
            }
            break;
        case 5:
            if (slot == 0) {
                if (n == 2) {
                    name = D_003D63A8;
                } else {
                    name = D_003D63B8;
                }
            } else if (slot == 1) {
                if (n == 2) {
                    name = D_003D63C8;
                } else {
                    name = D_003D63D8;
                }
            } else if (slot == 2) {
                if (n == 2) {
                    name = D_003D63E8;
                } else {
                    name = D_003D63F8;
                }
            } else if (slot == 3) {
                if (n == 2) {
                    r->f20 = 1.1f; r->f24 = 0.95f;
                } else {
                    r->f3C = 0.08f; r->f20 = 0.95f;
                }
            }
            break;
        case 6:
            if (slot == 0) {
                if (n == 1) {
                    name = D_003D6408;
                } else {
                    name = D_003D6418;
                }
            } else if (slot == 1) {
                if (n == 1) {
                    name = D_003D6428;
                } else if (n == 2) {
                    name = D_003D6438;
                }
            } else if (slot == 2) {
                if (n == 1) {
                    name = D_003D6448;
                } else {
                    name = D_003D6458;
                }
            } else if (slot == 3) {
                if (n == 1) {
                    r->f24 = 1.08f; r->f28 = 0.95f;
                } else {
                    r->f3C = 0.15f; r->f20 = 0.95f;
                }
            }
            break;
        }
    }
    if (!slot)
        FUN_001c04b8(name, kind);
    return name;
}
