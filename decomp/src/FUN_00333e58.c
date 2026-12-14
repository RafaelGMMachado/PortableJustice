/* Relê o nome (+0xB8), resolve o alvo e grava o nome formatado de volta. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct {
    char *str;
    void *next;
} Name333E58;

typedef struct {
    /* 0x00 */ u8 pad0[0xB8];
    /* 0xB8 */ Name333E58 name;
} Obj333E58;

char *FUN_0033f840(Name333E58 *name, char *buf);        /* extern */
s32 FUN_0033f7b0(Name333E58 *name, char *str);          /* extern */
s32 FUN_00376cc0(const char *s);                        /* extern */
void *FUN_00334590(Obj333E58 *self, const char *s);     /* extern */
char *FUN_00332e40(void *obj, s32 len);                 /* extern */

void FUN_00333e58(Obj333E58 *self) {
    char first[0x80];
    char second[0x80];
    s32 len;
    void *target;

    len = FUN_00376cc0(FUN_0033f840(&self->name, first));
    target = FUN_00334590(self, FUN_0033f840(&self->name, second));
    FUN_0033f7b0(&self->name, FUN_00332e40(target ? target : (void *)self, len));
}
