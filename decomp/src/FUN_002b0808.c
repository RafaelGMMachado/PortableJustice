#include "../include/function_names.h"
typedef int s64 __attribute__((mode(DI)));
typedef struct Self { char pad[0x98]; int f98; } Self;
s64 actor_get_flags(void *);
void FUN_00163408(float, float, void *, void *, unsigned, int, float *, int *, void *);

void LaserTrap_v26(Self *self, int unused, void *alvo) {
    if (self->f98 && alvo && (actor_get_flags(alvo) & 0x100000)) {
        FUN_00163408(10.0f, 10.0f, alvo, self, 0x80, 0, 0, 0, 0);
    }
}
