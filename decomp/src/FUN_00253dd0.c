#include "../include/function_names.h"
#include "../include/common.h"

extern u64 actor_get_flags(void *);

void FUN_00253dd0(void *self, u8 mode, u16 flags, u64 *a, u64 *b)
{
    u64 kind;

    *a = 0;
    *b = 0x2040800200ULL;
    if (mode == 0)
        *b = 0x40000000;
    kind = actor_get_flags(self) & 0x1E00000000ULL;
    if (kind == 0x400000000ULL) {
        if (mode == 1) {
            *b |= 0xE00000000ULL;
        } else if (mode == 2) {
            *b |= 0x1600000000ULL;
        } else if (mode == 3) {
            *b |= 0x1A00000000ULL;
        } else if (mode == 4) {
            *b |= 0x1C00000000ULL;
        }
    } else if (kind == 0x200000000ULL) {
        if (mode == 1) {
            *b |= kind;
        } else if (mode == 2) {
            *b |= 0x1C00000000ULL;
        } else if (mode == 4) {
            *b |= 0x1C00000000ULL;
        }
    } else {
        if (mode == 1) {
            *b = *b | 0x600000000ULL | kind;
        } else if (mode == 2) {
            *b |= ~kind & 0x1E00000000ULL;
        } else if (mode == 3) {
            *b |= 0x1A00000000ULL;
        } else if (mode == 4) {
            *b |= 0x1C00000000ULL;
        }
    }
    if (flags & 4)
        *a |= 0x80000000;
}
