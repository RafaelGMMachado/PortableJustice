#include "../include/function_names.h"
#include "../include/common.h"

/* Gera a tabela de tremor da câmera: ruído suave em quatro oitavas, zerado no fim. */
extern f32 lib_powf(f32, f32); /* powf */

asm(".extern D_003F7278, 4");
extern u32 D_003F7278;
extern s16 D_004D5848[];

void camera_shake_table_init(void) {
    f32 cur[4], step[4], amp[4];
    s32 i, j, k, n, t;
    f32 sum;

    for (i = 0; i < 4; i++) {
        amp[i] = lib_powf((f32)(1 << (3 - i)), -1.0f);
        cur[0] = 0.0f;  /* o jogo zera sempre o primeiro elemento */
        step[0] = 0.0f;
    }
    t = 0;
    for (n = 0; n < 256; n++) {
        for (j = 0; j < 4; j++) {
            s32 len = 1 << j;
            if (((len - 1) & t) == 0) {
                f32 inv;
                f32 v;
                D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
                v = (f32)(s32)(D_003F7278 >> 16) * 1.52587890625e-05f - 0.5f;
                if (n > 240) {
                    v = 0.0f;
                }
                inv = 1.0f / (f32)len;
                step[j] = (v - cur[j]) * inv;
            }
            cur[j] += step[j];
        }
        t++;
        sum = 0.0f;
        for (k = 0; k < 4; k++) {
            sum += cur[k] * amp[k];
        }
        D_004D5848[n] = (s32)(sum * 40000.0f);
    }
}
