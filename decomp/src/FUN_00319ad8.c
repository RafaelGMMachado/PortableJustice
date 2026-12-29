#include "../include/function_names.h"
extern void BinkSetVolume(int, int, int);
extern int D_003FBF18;
void FUN_00319ad8(float x) { BinkSetVolume(D_003FBF18, 0, (int)(x * 32768.0f)); }
