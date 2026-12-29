#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
struct Object { char pad[0x140]; long flags; };
int FUN_002a4648(struct Object *arg) { if (arg->flags & 0x04800000) return 1; return 0; }
