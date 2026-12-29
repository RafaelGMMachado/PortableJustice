struct Obj {
    char pad0[0x80];
    void *u80;              /* 0x80 */
    char pad84[0x0C];
    void *u90;              /* 0x90 */
    void *anim;             /* 0x94 */
    char pad98[0x20];
    char list[8];           /* 0xB8 */
    char *name;             /* 0xC0 */
};

extern void FUN_0017c7e8(void *p);
extern void FUN_0017c808(void *p);
extern void FUN_003285b0(struct Obj *o);
extern void FUN_0032a900(void *p, int flags);
extern void FUN_003317c8(struct Obj *o);
extern void FUN_00331be8(struct Obj *o);
extern void FUN_0033b238(void *p);
extern void FUN_0033f8d0(void *p);
extern void FUN_00340080(void **head);

void FUN_00331630(struct Obj *o)
{
    FUN_0033f8d0(o->list);
    FUN_003317c8(o);
    FUN_003285b0(o);
    FUN_00340080(&o->u80);
    if (o->anim) {
        FUN_0033b238(o->anim);
        FUN_0017c7e8(o->anim);
        o->anim = 0;
    }
    if (o->name) {
        FUN_0017c808(o->name);
        o->name = 0;
    }
    if (o->u90) {
        FUN_0032a900(o->u90, 3);
        o->u90 = 0;
    }
    FUN_00331be8(o);
}
