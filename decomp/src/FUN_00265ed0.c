/* FUN_00265ed0: para cada um dos 4 slots, consulta dois estados e dispara a ação de cada um. */
typedef int s32;

extern s32 FUN_00265e08(void *self, s32 slot);
extern void FUN_00264aa0(void *self, s32 slot);
extern s32 FUN_00265e50(void *self, s32 slot);
extern void FUN_002654a0(void *self, s32 slot);

void FUN_00265ed0(void *self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (FUN_00265e08(self, i)) {
            FUN_00264aa0(self, i);
        }
        if (FUN_00265e50(self, i)) {
            FUN_002654a0(self, i);
        }
    }
}
