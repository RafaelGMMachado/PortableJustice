struct Arg { int a0; int a4; int a8; };
extern void FUN_002a1170(int, float);
int FUN_002a1880(void *ctx, struct Arg *arg) { FUN_002a1170(arg->a4, (float)arg->a8 / 30.0f); return 0; }
