/* FUN_00333fb0: define uma variavel do filme e, com update, o texto do item de mesmo nome. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad0[0x80];
    char vars[4];   /* 0x80 */
} Movie;

extern const char D_003FA2A8[];
extern void FUN_0033ff40(void *vars, const char *name, const char *value);
extern void FUN_00331e50(Movie *self, const char *name, const char *text);

void flash_set_variable(Movie *self, const char *name, const char *value, s32 update)
{
    if (value) {
        FUN_0033ff40(self->vars, name, value);
        if (update) {
            FUN_00331e50(self, name, value);
        }
    } else {
        FUN_0033ff40(self->vars, name, D_003FA2A8);
        if (update) {
            FUN_00331e50(self, name, D_003FA2A8);
        }
    }
}
