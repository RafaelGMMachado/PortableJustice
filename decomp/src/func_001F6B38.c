/* Codigo associado ao tipo dado; alguns tipos tem uma variante quando o bit 1 das flags esta ligado.
   Nomes sao hipoteses. */
#include "../include/common.h"

s32 func_001F6B38(void *self, s32 kind, s32 flags)
{
    switch (kind) {
    case 0: return 5;
    case 1: if (flags & 2) return 10; return 15;
    case 2: return 20;
    case 3: return 25;
    case 4: if (flags & 2) return 30; return 35;
    case 5: if (flags & 2) return 40; return 45;
    case 6: if (flags & 2) return 50; return 55;
    case 7: if (flags & 2) return 60; return 65;
    case 8: if (flags & 2) return 70; return 75;
    case 9: if (flags & 2) return 80; return 85;
    case 10: if (flags & 2) return 90; return 95;
    case 11: return 100;
    case 12: return 105;
    case 13: if (flags & 2) return 110; return 115;
    case 14: if (flags & 2) return 120; return 125;
    case 15: if (flags & 2) return 130; return 135;
    case 16: if (flags & 2) return 140; return 145;
    case 17: if (flags & 2) return 150; return 155;
    case 18: if (flags & 2) return 160; return 165;
    }
    return 0;
}
