#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef long long s64;
typedef struct { f32 x, y, z; } V3;
typedef struct { char p0[0x6C]; s32 a; s32 b; char p1[0x84-0x74]; f32 g; char p2[0xB8-0x88]; } Player;
typedef struct { char b[0xD000]; } Save __attribute__((aligned(16)));
extern Save D_00667940;
extern Save D_00674940;
extern Player D_006C2D60[];
extern V3 D_00575158[];
extern u16 D_003FABB8[];
extern s32 D_003F75AC, D_003F7604, D_003FABA8, D_003FABF8;
extern s8 D_003F758C;
extern char D_00674AF8[];
extern char D_003F7F00[], D_003F7F08[], D_003D24A0[], D_003D24B0[], D_003D24C0[];
s32 lib_sprintf(char *, char *, void *, ...);
void *lump_get(char *);
char *FUN_0019d8e0(void);
s32 FUN_0019d9b0(char *, char *, char *);
void *level_script_get(void);
char **FUN_00380ef8(void *);
void *lump_get_entry(char *, char *, s32);
void FUN_00184930(void *, s32);
s32 FUN_00171bc0(char *);
s32 FUN_001ad4c0(char *);
s32 FUN_00119968(char *);
s32 FUN_0010a780(s32, char *);
s32 FUN_00177420(char *);
s32 FUN_001cd318(char *);
s32 FUN_00110a88(char *);
s32 FUN_0019d620(char *);
s32 FUN_0019bcc8(char *);
s32 FUN_001ccca8(s32);
f32 lib_sqrtf(f32);
void FUN_00182c38(V3 *, V3 *, s32, s32, s8 *, s32);
typedef struct { s16 pad[0x10]; s16 off; s16 pad2; void (*fn)(void *, void *); } VT;
static inline Player *PL(s32 i) { return D_006C2D60 + i; }
static inline V3 *TQ(s32 i) { return D_00575158 + i; }
static inline u16 *HQ(s32 i) { u16 *p = D_003FABB8; return p + i; }
static inline void VSub(V3 *o, V3 *a, V3 *b) { f32 x = a->x - b->x; f32 y = a->y - b->y; f32 z = a->z - b->z; o->x = x; o->y = y; o->z = z; }
static inline void VMA(V3 *o, V3 *a, V3 *d) { o->x = a->x + d->x; o->y = a->y + d->y; o->z = a->z + d->z; }
#define ALIGN4(p) while ((u32)(s64)(p) & 3) (p)++

void FUN_0019aac0(s32 arg0) {
    struct { char name[0x20]; u8 a, b; } L;
#define sp L.name
#define sp20 L.a
#define sp21 L.b
    V3 sp30, sp40;
    struct { s8 f; char pad[15]; V3 v; } S5;
    char *p;
    s32 i;
    char *base;
    register char *th asm("$18");

    D_00674940 = D_00667940;
    base = (char *)&D_00674940;
    if (arg0 == 0) {
        lib_sprintf(sp, D_003F7F00, &D_00674940);
        lump_get(sp);
        FUN_0019d9b0(FUN_0019d8e0(), D_003D24A0, sp);
        {
            char **o = FUN_00380ef8(level_script_get());
            VT *vt = (VT *)*o;
            vt->fn((char *)o + vt->off, D_003D24B0);
        }
        FUN_00184930(lump_get_entry(sp, D_003D24C0, 1), 1);
    }
#if defined(__mips__)
    {
        register char *r16 asm("$16") = base;
        __asm__(".set noreorder\n.set noat\nlui $2, %%hi(D_006C2D60)\nlb $4, 0xC($16)\naddiu $3, $2, %%lo(D_006C2D60)\nlbu $5, %%lo(D_006C2D60)($2)\nlbu $3, 0xB8($3)\naddiu $6, $0, 0x3\nlb $2, 0xB($16)\ndaddu $10, $0, $0\nlui $1, %%hi(D_003F7604)\nsw $4, %%lo(D_003F7604)($1)\nlui $1, %%hi(D_003FABA8)\nsw $2, %%lo(D_003FABA8)($1)\nsb $5, 0x20($29)\nsb $3, 0x21($29)\nlui $1, %%hi(D_003F758C)\nsb $6, %%lo(D_003F758C)($1)\nL_0019ABE0:\naddiu $2, $0, 0xC8\naddiu $3, $0, 0xB8\nmult $4, $10, $2\nmult $3, $10, $3\nlui $11, %%hi(D_006C2D60)\nlui $18, %%hi(D_00575158)\naddiu $2, $11, %%lo(D_006C2D60)\naddiu $6, $18, %%lo(D_00575158)\naddu $9, $4, $16\naddu $8, $3, $2\naddiu $4, $0, 0xC\nlui $2, %%hi(D_003FABB8)\naddiu $2, $2, %%lo(D_003FABB8)\nmult $4, $10, $4\nlhu $5, 0x34($9)\nsll $3, $10, 1\naddiu $7, $9, 0x38\naddu $3, $3, $2\nor $2, $7, $8\nsh $5, 0x0($3)\naddu $4, $4, $6\nandi $2, $2, 0x7\nldl $5, 0x2F($9)\nldr $5, 0x28($9)\nlw $6, 0x30($9)\nsdl $5, 0x7($4)\nsdr $5, 0x0($4)\nsw $6, 0x8($4)\nbeqz $2, L_0019ACAC\naddiu $2, $9, 0xD8\nL_0019AC58:\nldl $4, 0x7($7)\nldr $4, 0x0($7)\nldl $5, 0xF($7)\nldr $5, 0x8($7)\nldl $6, 0x17($7)\nldr $6, 0x10($7)\nldl $9, 0x1F($7)\nldr $9, 0x18($7)\nsdl $4, 0x7($8)\nsdr $4, 0x0($8)\nsdl $5, 0xF($8)\nsdr $5, 0x8($8)\nsdl $6, 0x17($8)\nsdr $6, 0x10($8)\nsdl $9, 0x1F($8)\nsdr $9, 0x18($8)\naddiu $7, $7, 0x20\nbne $7, $2, L_0019AC58\naddiu $8, $8, 0x20\nb L_0019ACDC\naddiu $2, $0, 0xB8\nL_0019ACAC:\nld $12, 0x0($7)\nld $3, 0x8($7)\nld $4, 0x10($7)\nld $5, 0x18($7)\nsd $12, 0x0($8)\nsd $3, 0x8($8)\nsd $4, 0x10($8)\nsd $5, 0x18($8)\naddiu $7, $7, 0x20\nbne $7, $2, L_0019ACAC\naddiu $8, $8, 0x20\naddiu $2, $0, 0xB8\nL_0019ACDC:\nldl $9, 0x7($7)\nldr $9, 0x0($7)\nldl $12, 0xF($7)\nldr $12, 0x8($7)\nldl $3, 0x17($7)\nldr $3, 0x10($7)\nsdl $9, 0x7($8)\nsdr $9, 0x0($8)\nsdl $12, 0xF($8)\nsdr $12, 0x8($8)\nsdl $3, 0x17($8)\nmult $2, $10, $2\nsdr $3, 0x10($8)\naddiu $6, $11, %%lo(D_006C2D60)\nlui $1, (0x3F800000 >> 16)\nmtc1 $1, $f0\naddiu $10, $10, 0x1\nslti $5, $10, 0x2\naddu $3, $6, $2\nswc1 $f0, 0x84($3)\ndaddu $4, $3, $0\ndaddu $2, $3, $0\nsw $0, 0x6C($4)\nbnez $5, L_0019ABE0\nsw $0, 0x70($2)\nbnez $17, L_0019AD68\nlui $2, %%hi(D_00674AF8)\nlui $2, %%hi(D_003F75AC)\nlw $2, %%lo(D_003F75AC)($2)\nbeqz $2, L_0019AD64\nlb $2, 0x20($29)\nlb $3, 0x21($29)\nsw $2, %%lo(D_006C2D60)($11)\nsw $3, 0xB8($6)\nL_0019AD64:\nlui $2, %%hi(D_00674AF8)\nL_0019AD68:\naddiu $16, $2, %%lo(D_00674AF8)\n.set at\n.set reorder" : "+r"(r16), "=r"(th) : "r"(arg0) : "$2","$3","$4","$5","$6","$7","$8","$9","$10","$11","$12","$f0","hi","lo","memory");
        p = r16;
    }
#else
    D_003F7604 = *(s8 *)(base + 0xC);
    D_003FABA8 = *(s8 *)(base + 0xB);
    sp20 = *(u8 *)PL(0);
    sp21 = *(u8 *)PL(1);
    D_003F758C = 3;
    i = 0;
    do {
        Player *np = PL(i);
        char *rec = base + i * 0xC8;
        *HQ(i) = *(u16 *)(rec + 0x34);
        *TQ(i) = *(V3 *)(rec + 0x28);
        *np = *(Player *)(rec + 0x38);
        D_006C2D60[i].g = 1.0f;
        D_006C2D60[i].a = 0;
        D_006C2D60[i].b = 0;
        i++;
    } while (i < 2);
    if (arg0 == 0) {
        if (D_003F75AC != 0) {
            *(s32 *)PL(0) = (s8)sp20;
            *(s32 *)PL(1) = (s8)sp21;
        }
    }
    p = D_00674AF8;
#endif
    ALIGN4(p);
    p += FUN_00171bc0(p);
    ALIGN4(p);
    p += FUN_001ad4c0(p);
    ALIGN4(p);
    p += FUN_00119968(p);
    ALIGN4(p);
    p += FUN_0010a780(D_003FABF8, p);
    ALIGN4(p);
    p += FUN_00177420(p);
    ALIGN4(p);
    p += FUN_001cd318(p);
    ALIGN4(p);
    p += FUN_00110a88(p);
    ALIGN4(p);
    p += FUN_0019d620(p);
    ALIGN4(p);
    p += FUN_0019bcc8(p);
    ALIGN4(p);
    if (arg0 == 0) {
#if defined(__mips__)
        { register char *p16 asm("$16") = p;
        __asm__(".set noreorder\n.set noat\njal FUN_001ccca8\ndaddu $4, $0, $0\nbnez $2, L_0019AFC0\ndaddu $4, $0, $0\njal FUN_001ccca8\naddiu $4, $0, 0x1\nbeqz $2, L_0019B170\ndaddu $4, $0, $0\nL_0019AFC0:\nsw $0, 0x30($29)\nsw $0, 0x34($29)\naddiu $19, $0, 0xC\nsw $0, 0x38($29)\njal FUN_001ccca8\naddiu $18, $18, %%lo(D_00575158)\nsltiu $16, $2, 0x1\nxori $17, $16, 0x1\nmult $2, $16, $19\nmult $4, $17, $19\naddu $2, $2, $18\naddu $3, $4, $18\nlwc1 $f0, 0x8($2)\nlwc1 $f3, 0x8($3)\nlwc1 $f1, 0x0($2)\nsub.s $f0, $f0, $f3\nlwc1 $f2, 0x4($2)\nlwc1 $f3, 0x0($3)\nlwc1 $f4, 0x4($3)\nsub.s $f1, $f1, $f3\nswc1 $f0, 0x48($29)\nsub.s $f2, $f2, $f4\nswc1 $f1, 0x40($29)\nswc1 $f2, 0x44($29)\nldl $5, 0x47($29)\nldr $5, 0x40($29)\nlw $6, 0x48($29)\nsdl $5, 0x37($29)\nsdr $5, 0x30($29)\nsw $6, 0x38($29)\nlwc1 $f1, 0x30($29)\nlwc1 $f2, 0x34($29)\nmul.s $f1, $f1, $f1\nlwc1 $f0, 0x38($29)\nmul.s $f2, $f2, $f2\nmul.s $f0, $f0, $f0\nadd.s $f1, $f1, $f2\nadd.s $f12, $f1, $f0\n.word 0x460C0184\nc.eq.s $f6, $f6\nnop\nbc1t L_0019B078\naddiu $20, $29, 0x40\njal FUN_0036e610\nnop\nmov.s $f6, $f0\nL_0019B078:\nlui $1, (0x3F800000 >> 16)\nmtc1 $1, $f1\nlui $1, (0x43B40000 >> 16)\nmtc1 $1, $f0\ndiv.s $f1, $f1, $f6\nlwc1 $f3, 0x30($29)\nlwc1 $f4, 0x34($29)\nc.lt.s $f0, $f6\nlwc1 $f2, 0x38($29)\nmul.s $f3, $f3, $f1\nmul.s $f2, $f2, $f1\nmul.s $f6, $f4, $f1\nswc1 $f3, 0x30($29)\nswc1 $f2, 0x38($29)\nbc1f L_0019B170\nswc1 $f6, 0x34($29)\nmult $3, $17, $19\nlui $1, (0x42400000 >> 16)\nmtc1 $1, $f0\nsb $0, 0x50($29)\ndaddu $4, $20, $0\nmul.s $f5, $f2, $f0\naddiu $5, $29, 0x60\nmul.s $f4, $f3, $f0\naddiu $6, $0, 0xC8\naddu $2, $3, $18\nmul.s $f0, $f6, $f0\nlwc1 $f1, 0x8($2)\nmult $3, $16, $19\nlwc1 $f2, 0x0($2)\naddiu $7, $0, 0x18\nlwc1 $f3, 0x4($2)\nadd.s $f1, $f1, $f5\nadd.s $f2, $f2, $f4\nswc1 $f4, 0x30($29)\nadd.s $f3, $f3, $f0\naddu $16, $3, $18\nswc1 $f0, 0x34($29)\naddiu $8, $29, 0x50\nswc1 $f1, 0x68($29)\ndaddu $9, $0, $0\nswc1 $f2, 0x60($29)\nswc1 $f3, 0x64($29)\njal FUN_00182c38\nswc1 $f5, 0x38($29)\nlb $2, 0x50($29)\nldl $4, 0x47($29)\nldr $4, 0x40($29)\nlw $5, 0x48($29)\nsdl $4, 0x7($16)\nsdr $4, 0x0($16)\nsw $5, 0x8($16)\nbnez $2, L_0019B178\ndaddu $3, $0, $0\nmult $3, $17, $19\naddu $2, $3, $18\nldl $4, 0x7($2)\nldr $4, 0x0($2)\nlw $5, 0x8($2)\nsdl $4, 0x7($16)\nsdr $4, 0x0($16)\nsw $5, 0x8($16)\nL_0019B170:\ndaddu $3, $0, $0\nnop\nL_0019B178:\naddiu $3, $3, 0x1\nL_0019B17C:\nsltiu $2, $3, 0x7EE\nnop\nnop\nnop\nbnez $2, L_0019B17C\naddiu $3, $3, 0x1\n.set at\n.set reorder" : : "m"(sp30), "m"(sp40), "m"(S5), "r"(th), "r"(p16) : "$2","$3","$4","$5","$6","$7","$8","$9","$10","$11","$12","$13","$14","$15","$17","$19","$20","$24","$25","$31","hi","lo","$f0","$f1","$f2","$f3","$f4","$f5","$f6","$f7","$f8","$f9","$f10","$f11","$f12","$f13","$f14","$f15","$f16","$f17","$f18","$f19","memory"); }
#else
        if (FUN_001ccca8(0) != 0 || FUN_001ccca8(1) != 0) {
            s32 a, b;
            f32 len, inv;
            V3 *pa;
            sp30.x = 0.0f; sp30.y = 0.0f; sp30.z = 0.0f;
            { s32 r = FUN_001ccca8(0); a = r == 0; b = a ^ 1; }
            VSub(&sp40, &D_00575158[a], &D_00575158[b]);
            sp30 = sp40;
            len = __builtin_sqrtf(sp30.x * sp30.x + sp30.y * sp30.y + sp30.z * sp30.z);
            inv = 1.0f / len;
            sp30.x = sp30.x * inv;
            sp30.y = sp30.y * inv;
            sp30.z = sp30.z * inv;
            if (len > 360.0f) {
                S5.f = 0;
                sp30.x = sp30.x * 48.0f;
                sp30.y = sp30.y * 48.0f;
                sp30.z = sp30.z * 48.0f;
                VMA(&S5.v, &D_00575158[b], &sp30);
                pa = &D_00575158[a];
                FUN_00182c38(&sp40, &S5.v, 0xC8, 0x18, &S5.f, 0);
                *pa = sp40;
                if (S5.f == 0) {
                    *pa = D_00575158[b];
                }
            }
        }
        {
            u32 k;
            for (k = 0; k < 0x7EE; k++) {}
        }
#endif
#if defined(__mips__)
        { char *h, *q; __asm__("lui %0,%%hi(D_00674940)" : "=r"(h)); __asm__("addiu %0,%1,%%lo(D_00674940)" : "=r"(q) : "r"(h)); FUN_00184930(q + 0x3F70, 0); }
#else
        FUN_00184930((char *)&D_00674940 + 0x3F70, 0);
#endif

        {
            char **o = FUN_00380ef8(level_script_get());
            VT *vt = (VT *)*o;
            vt->fn((char *)o + vt->off, D_003F7F08);
        }
    }
}
