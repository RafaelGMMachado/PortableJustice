/* FUN_00184180: junta em out os objetos cuja classe se chama name (ate max - 1), em todas as listas.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7D88, 8");

typedef struct Info { const char *name; } Info;
typedef struct Cls { void *p0; Info *(*get)(void); } Cls;
typedef struct Elem { Cls *cls; } Elem;
typedef struct Node { char p0[0xC]; Elem *elem; } Node;
typedef struct Iter { s32 w0; Node *node; s32 pad[6]; } Iter;
typedef struct List { void *head; } List;
typedef struct Root { List list[1]; } Root;
asm(".extern D_003FAF40, 16");
asm(".extern D_003FAF48, 16");

extern s64 D_003F7D88;
extern Root D_003FAF40;
extern Root D_003FAF48;
extern List D_005CE840[];
extern List D_005CE880[];

extern void FUN_00174ce0(Iter *, List *, s64);
extern void FUN_00174dc8(Iter *);
extern void FUN_00174d78(Iter *, s32);
extern s32 lib_strcmp(const char *, const char *);

void FUN_00184180(const char *name, Elem **out, s32 max)
{
    s32 n = 0;
    s32 i;
    s32 j;
    Node *node;
    Iter first;
    Iter it;

    FUN_00174ce0(&first, D_003FAF40.list, D_003F7D88);
    for (node = first.node; node; FUN_00174dc8(&first), node = first.node) {
        if (lib_strcmp(node->elem->cls->get()->name, name) == 0) {
            out[n++] = node->elem;
            if (n == max - 1) {
                FUN_00174d78(&first, 2);
                goto done;
            }
        }
    }
    FUN_00174d78(&first, 2);
    for (i = 0; i < 15; i++) {
        FUN_00174ce0(&it, &D_005CE840[i], D_003F7D88);
        for (node = it.node; node; FUN_00174dc8(&it), node = it.node) {
            if (lib_strcmp(node->elem->cls->get()->name, name) == 0) {
                out[n++] = node->elem;
                if (n == max - 1) {
                    FUN_00174d78(&it, 2);
                    goto done;
                }
            }
        }
        FUN_00174d78(&it, 2);
    }
    for (j = 0; j < 60; j++) {
        FUN_00174ce0(&it, &D_005CE880[j], D_003F7D88);
        for (node = it.node; node; FUN_00174dc8(&it), node = it.node) {
            if (lib_strcmp(node->elem->cls->get()->name, name) == 0) {
                out[n++] = node->elem;
                if (n == max - 1) {
                    FUN_00174d78(&it, 2);
                    goto done;
                }
            }
        }
        FUN_00174d78(&it, 2);
    }
    FUN_00174ce0(&it, D_003FAF48.list, D_003F7D88);
    for (node = it.node; node; FUN_00174dc8(&it), node = it.node) {
        if (lib_strcmp(node->elem->cls->get()->name, name) == 0) {
            out[n++] = node->elem;
            if (n == max - 1) {
                FUN_00174d78(&it, 2);
                goto done;
            }
        }
    }
    FUN_00174d78(&it, 2);
done:
    out[n] = 0;
}
