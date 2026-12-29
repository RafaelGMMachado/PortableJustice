#include "../include/function_names.h"
extern char *FUN_001889d8(void *a, char *name, int i);
extern int lib_strcasecmp(const char *a, const char *b);

extern char D_003E3BC8[];
extern char D_003E3BE8[];
extern char D_003E3BF8[];
extern char D_003E3C08[];
extern char D_003E3C18[];
extern char D_003E3C28[];
extern char D_003E3C48[];
extern char D_003E3C60[];
extern char D_003E3C78[];
extern char D_003E3C90[];
extern char D_003E3CA8[];
extern char D_003E3CB8[];
extern char D_003E3CD0[];
extern char D_003E3CE0[];
extern char D_003E3D00[];
extern char D_003E3D10[];
extern char D_003E3D30[];
extern char D_003E3D48[];
extern char D_003E3D58[];
extern char D_003E3D70[];
extern char D_003F9740[];
extern char D_003F9748[];
extern char D_003F9750[];
extern char D_003F9758[];
extern char D_003F9760[];

typedef struct {
    char pad[0x2C];
    char *name;
} Obj;

char *FUN_00277e00(Obj *o) {
    char *r;

    if (o == 0 || o->name == 0) {
        return 0;
    }
    r = 0;
    if (lib_strcasecmp(o->name, D_003E3BE8) == 0) {
        r = D_003E3C28;
    } else if (lib_strcasecmp(o->name, D_003E3BF8) == 0
               && lib_strcasecmp(FUN_001889d8(o, D_003F9740, 0), D_003F9748) == 0) {
        r = D_003E3C48;
    } else if (lib_strcasecmp(o->name, D_003E3BF8) == 0
               && lib_strcasecmp(FUN_001889d8(o, D_003F9740, 0), D_003F9750) == 0) {
        r = D_003E3C60;
    } else if (lib_strcasecmp(o->name, D_003F9758) == 0
               && lib_strcasecmp(FUN_001889d8(o, D_003F9740, 0), D_003F9760) == 0) {
        r = D_003E3C78;
    } else if (lib_strcasecmp(o->name, D_003E3C08) == 0) {
        r = D_003E3C90;
    } else if (lib_strcasecmp(o->name, D_003E3CA8) == 0) {
        r = D_003E3CB8;
    } else if (lib_strcasecmp(o->name, D_003E3CD0) == 0) {
        r = D_003E3CE0;
    } else if (lib_strcasecmp(o->name, D_003E3D00) == 0) {
        r = D_003E3D10;
    } else if (lib_strcasecmp(o->name, D_003E3BC8) == 0) {
        r = D_003E3D30;
    } else if (lib_strcasecmp(o->name, D_003E3D48) == 0) {
        r = D_003E3D58;
    } else if (lib_strcasecmp(o->name, D_003E3C18) == 0) {
        r = D_003E3D70;
    }
    return r;
}
