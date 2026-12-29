#include "../include/function_names.h"
struct O { char pad[0x58]; int w58; };
void PoisonChamber_v34(struct O *o, int x) { if (x) o->w58 = 1; else o->w58 = 0; }
