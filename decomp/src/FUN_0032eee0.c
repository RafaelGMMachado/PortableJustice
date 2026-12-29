#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003FA1A4, 4");

typedef struct Node32eee0 {
    void *song;
    char name[0x20];
    char group[0x20];
    s32 prio;
    struct Node32eee0 *next;
    struct Node32eee0 *prev;
} Node32eee0;

typedef struct List32eee0 {
    Node32eee0 *head;
} List32eee0;

extern s32 D_003FA1A4;
extern char D_003ED448[];
extern char D_003ED460[];
extern char D_003ED480[];
extern char D_003ED4B0[];
extern char D_003ED4D0[];
extern char D_003ED510[];

extern s32 lib_atoi(const char *);
extern s32 FUN_0032ee78(List32eee0 *, s32);
extern void FUN_0032f160(List32eee0 *, s32);
extern void debug_print(s32, const char *, ...);
extern s32 FUN_0017b418(void);
extern s32 FUN_0017b4e0(void);
/* operator new: o ee-gcc reconhece o nome `__nw` e trata o retorno como ponteiro sem alias. */
#ifdef __mips__
extern void *__nw(s32) asm("FUN_0017c778");
#else
extern void *FUN_0017c778(s32);
#define __nw FUN_0017c778
#endif
extern void *FUN_0032a868(void *);
extern s32 FUN_0032ead8(void *, const char *, void *);
extern void FUN_003283a8(void *);
extern void FUN_00328358(void *);
extern char *lib_strcpy(char *, const char *);
extern void FUN_0032a900(void *, s32);
extern void heap_shutdown_all(void);

s32 lib_operator_new(List32eee0 *list, const char *name, void *data, const char *group) {
    s32 prio = lib_atoi(group + 6);
    void *song;
    Node32eee0 *n;

    if (prio > 0 && FUN_0032ee78(list, prio) != 0) {
        FUN_0032f160(list, prio);
    }
    debug_print(0x40000, D_003ED448, name);
    debug_print(0x40000, D_003ED460, FUN_0017b418(), FUN_0017b4e0());
    song = FUN_0032a868(__nw(0x4D0));
    if (song == 0) {
        debug_print(0x40000, D_003ED480);
        return 0;
    }
    if (FUN_0032ead8(song, name, data) == 0) {
        debug_print(0x40000, D_003ED4B0, name);
        FUN_0032a900(song, 3);
        return 0;
    }
    FUN_003283a8(song);
    FUN_00328358(song);
    n = __nw(0x50);
    if (n != 0) {
        n->song = song;
        lib_strcpy(n->name, name);
        lib_strcpy(n->group, group);
        n->prio = prio;
        n->next = 0;
        n->prev = 0;
    }
    if (n == 0) {
        debug_print(0x40000, D_003ED4D0);
        FUN_0032a900(song, 3);
        return 0;
    }
    if (list->head != 0) {
        Node32eee0 *prev = 0;
        Node32eee0 *cur = list->head;

        while (cur != 0) {
            if (prio < cur->prio) {
                break;
            }
            prev = cur;
            cur = cur->next;
        }
        n->next = cur;
        if (cur != 0) {
            cur->prev = n;
        }
        if (prev != 0) {
            prev->next = n;
            n->prev = prev;
        } else {
            list->head = n;
        }
    } else {
        list->head = n;
    }
    D_003FA1A4 = 1;
    heap_shutdown_all();
    debug_print(0x40000, D_003ED510, name);
    debug_print(0x40000, D_003ED460, FUN_0017b418(), FUN_0017b4e0());
    return 8;
}
