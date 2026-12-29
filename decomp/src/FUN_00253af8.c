/* FUN_00253af8: comando de script "tipo/valor": cria um objeto temporario na posicao e
 * aplica o item pedido. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Node {
    void *vt;
    char pad4[0x5C];
} Node;

extern char D_003F9150[];
extern char D_003F9158[];
extern char D_003F9160[];
extern char D_003F9168[];
extern char D_003F9170[];
extern char D_003E13F8[];
extern char D_003E1408[];
extern char D_003E1418[];
extern char D_003E1440[];
extern char D_003E1450[];
extern char D_003E1460[];
extern char D_003E1470[];
extern char D_003E1488[];
extern char D_003E1498[];
extern char D_003E14A8[];
extern char D_003BBE38[];

extern char *FUN_00185588(void *, char *, s32);
extern Node *GameObject_construct_00188550(Node *, char *, BYREF(V3), s32);
extern void FUN_00258c58(Node *);
extern s32 lib_strcasecmp(char *, char *);
extern void FUN_002a3b68(Node *);
extern void FUN_002539c8(s32, Node *);
extern void FUN_0026b5b0(s32, Node *);
extern void PositionActor_v21(Node *, s32);

static inline void node_init(Node *n, V3 pos) {
    GameObject_construct_00188550(n, D_003F9160, BYREF_ARG(pos), 0);
    n->vt = D_003BBE38;
    FUN_00258c58(n);
}

void FUN_00253af8(void *self, V3 *pos) {
    char *type = FUN_00185588(self, D_003F9150, 0);
    char *value = FUN_00185588(self, D_003F9158, 0);
    Node n;

    node_init(&n, *pos);
    if (!lib_strcasecmp(type, D_003E1440)) {
        FUN_002a3b68(&n);
    } else if (!lib_strcasecmp(type, D_003F9168)) {
        if (!lib_strcasecmp(value, D_003E13F8))
            FUN_002539c8(0, &n);
        else if (!lib_strcasecmp(value, D_003E1408))
            FUN_002539c8(1, &n);
        else if (!lib_strcasecmp(value, D_003E1418))
            FUN_002539c8(2, &n);
    } else if (!lib_strcasecmp(type, D_003F9170)) {
        if (!lib_strcasecmp(value, D_003E1450))
            FUN_0026b5b0(0, &n);
        else if (!lib_strcasecmp(value, D_003E1460))
            FUN_0026b5b0(1, &n);
        else if (!lib_strcasecmp(value, D_003E1470))
            FUN_0026b5b0(2, &n);
        else if (!lib_strcasecmp(value, D_003E1488))
            FUN_0026b5b0(3, &n);
        else if (!lib_strcasecmp(value, D_003E1498))
            FUN_0026b5b0(4, &n);
        else if (!lib_strcasecmp(value, D_003E14A8))
            FUN_0026b5b0(5, &n);
    }
    PositionActor_v21(&n, 2);
}
