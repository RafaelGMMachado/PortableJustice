#include "../include/function_names.h"
#include "../include/common.h"

/* Texto lido dos argumentos do script. */
typedef struct { char s[0x104]; } Str;

extern Str *FUN_0019d198(Str *, void *, s32);
extern char *FUN_0019d248(Str *);
extern s32 lib_strcasecmp(const char *, const char *);

typedef struct {
    /* 0x00 */ u8 pad00[0x58];
    /* 0x58 */ char name[0x7C - 0x58];
    /* 0x7C */ s32 on;
} Item;

typedef struct Node {
    /* 0x00 */ struct Node *next;
    /* 0x04 */ u8 pad04[0xC - 0x04];
    /* 0x0C */ Item *item;
} Node;

extern Node *D_003FBFA8;

/* Comando de script: liga o item da lista com o nome dado; devolve 1 se achou. */
s32 FUN_00260360(void *amx, s32 *args)
{
    Str s;
    Node *n;

    FUN_0019d198(&s, amx, args[1]);
    for (n = D_003FBFA8; n->next != 0; n = n->next) {
        Item *it = n->item;

        if (lib_strcasecmp(FUN_0019d248(&s), it->name) == 0) {
            it->on = 1;
            return 1;
        }
    }
    return 0;
}
