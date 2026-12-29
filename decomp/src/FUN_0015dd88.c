/* Relatório de memória das categorias: uma linha por categoria e os totais. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { u8 pad00[4]; u32 count; u32 capacity; u8 pad0C[8]; } List;
typedef struct { char *str; } Name;
typedef struct {
    u8 pad00[4];
    Name *name;
    u8 pad08[8];
    List items;    /* +0x10 */
    List extras;   /* +0x24 */
    List big;      /* +0x38, elementos de 12 bytes */
} Category;
typedef struct { u8 pad00[4]; u32 count; } Cats;
typedef struct { u8 pad00[4]; Cats cats; u8 pad0C[0xC]; u8 map[4]; } Self;

extern const char D_003CCE88[];
extern const char D_003CCE98[];
extern const char D_003CCEE0[];
extern const char D_003CCF28[];
extern const char D_003CCF38[];
extern const char D_003CCFC0[];
extern const char D_003CD008[];

extern void FUN_0017b350(const char *name);
extern void FUN_00385cc0(void *map);
extern void debug_print(s32 level, const char *fmt, ...);
extern Category **FUN_00384f10(Cats *list, u32 index);
extern f64 lib_fptodp(f32 value);

static inline u32 list_size(Cats *list) { return list->count; }

void GadsManagerImpl_v35(Self *self)
{
    register Self *obj asm("$23") = self;
    s32 used = 0;
    register u32 i asm("$22") = 0;
    register s32 alloc asm("$21") = 0;
    s32 items, extras, big, total, room;

#if defined(__mips__)
    /* Do primeiro jal (0x0015DDD4) até o fim do laço é o asm do original (CODEGEN_MAP C151): nem a ordem das
       zeragens nos slots de atraso nem a alocação de registradores do laço casaram em C. O equivalente, usado no
       port, está no #else.
       Os dois asm não são volatile de propósito: um asm volatile vira barreira e adianta os moves do prólogo.
       O primeiro só sobrevive porque a saída a0_ é entrada do segundo. Os offsets 0x60..0x70($29) são os de
       items, extras, big, total e room; os asm "=g" deixam esses nomes definidos sem gerar código. */
    {
        register const char *a0_ asm("$4") = D_003CCE88;
        Cats *cats; /* slot de pilha que o laço usa para &self->cats */

        /* nunca executa: reserva os 96 bytes dos argumentos do relatório na pilha */
        if (0)
            debug_print(0x800000, D_003CCEE0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        __asm__("" : "=g"(items));
        __asm__("" : "=g"(extras));
        __asm__("" : "=g"(big));
        __asm__("" : "=g"(total));
        __asm__("" : "=g"(room));
        __asm__(
        ".set noreorder\n"
        "jal FUN_0017b350\n"
        "sw $0, 0x60($29)\n"
        "sw $0, 0x64($29)\n"
        "addiu $4, $23, 0x18\n"
        "jal FUN_00385cc0\n"
        "sw $0, 0x68($29)\n"
        "lui $5, %%hi(D_003CCE98)\n"
        "sw $0, 0x6C($29)\n"
        "lui $4, 0x80\n"
        "addiu $5, $5, %%lo(D_003CCE98)\n"
        "jal FUN_00380ec0\n"
        "sw $0, 0x70($29)\n"
        ".set reorder\n"
        : "+r"(a0_)
        : "r"(obj)
        : "$2","$3","$5","$6","$7","$8","$9","$10","$11","$12","$13","$14","$15","$16","$17","$18","$19","$20","$24","$25","$31",
          "hi","lo","$f0","$f1","$f2","$f3","$f4","$f5","$f6","$f7","$f8","$f9","$f10","$f11","$f12","$f13","$f14","$f15","$f16","$f17","$f18","$f19","memory");
        __asm__(
        ".set noreorder\n"
        ".set noat\n"
        "lw $2, 0x8($23)\n"
        "beqz $2, L_0015DFC0\n"
        "addiu $2, $23, 0x4\n"
        "L_0015DE18:\n"
        "daddu $5, $22, $0\n"
        "daddu $4, $2, $0\n"
        "jal FUN_00384f10\n"
        "sw $2, 0x74($29)\n"
        "lw $17, 0x0($2)\n"
        "addiu $8, $0, 0xC\n"
        "addiu $2, $0, 0x19\n"
        "divu $0, $22, $2\n"
        "beql $2, $0, L_0015DE40\n"
        "break 0, 7\n"
        "L_0015DE40:\n"
        "addiu $24, $17, 0x10\n"
        "lw $2, 0x60($29)\n"
        "lw $4, 0x4($24)\n"
        "addiu $13, $17, 0x38\n"
        "lw $9, 0x4($13)\n"
        "addiu $14, $17, 0x24\n"
        "lw $10, 0x8($13)\n"
        "addu $2, $2, $4\n"
        "sw $2, 0x60($29)\n"
        "lw $3, 0x68($29)\n"
        "lw $7, 0x4($14)\n"
        "lw $5, 0x8($24)\n"
        "addu $3, $3, $9\n"
        "sw $3, 0x68($29)\n"
        "addu $3, $7, $4\n"
        "lw $6, 0x8($14)\n"
        "addu $4, $4, $7\n"
        "addu $4, $4, $9\n"
        "sll $3, $3, 2\n"
        "addu $2, $6, $5\n"
        "sll $2, $2, 2\n"
        "addu $5, $5, $6\n"
        "addu $5, $5, $10\n"
        "mfhi $12\n"
        "mult $11, $9, $8\n"
        "mult $8, $10, $8\n"
        "addu $3, $3, $11\n"
        "addu %0, %0, $3\n"
        "addu $20, $2, $8\n"
        "lw $2, 0x64($29)\n"
        "addu $2, $2, $7\n"
        "sw $2, 0x64($29)\n"
        "lw $2, 0x6C($29)\n"
        "addu $2, $2, $4\n"
        "sw $2, 0x6C($29)\n"
        "lw $2, 0x70($29)\n"
        "addu $2, $2, $5\n"
        "sw $2, 0x70($29)\n"
        "addiu $2, $0, 0x18\n"
        "bne $12, $2, L_0015DF08\n"
        "addu $21, $21, $20\n"
        "daddu $4, $0, $0\n"
        "lui $2, (0xF423F >> 16)\n"
        "nop\n"
        "L_0015DEF0:\n"
        "addiu $4, $4, 0x1\n"
        "ori $2, $2, (0xF423F & 0xFFFF)\n"
        "slt $2, $2, $4\n"
        "nop\n"
        "beqz $2, L_0015DEF0\n"
        "lui $2, (0xF423F >> 16)\n"
        "L_0015DF08:\n"
        "lw $16, 0x8($13)\n"
        "addiu $4, $0, 0xC\n"
        "lw $15, 0x4($13)\n"
        "subu $20, $20, $3\n"
        "mult $19, $16, $4\n"
        "lw $3, 0x8($14)\n"
        "mult $4, $15, $4\n"
        "lw $11, 0x4($14)\n"
        "lw $2, 0x4($17)\n"
        "sll $18, $3, 2\n"
        "lw $8, 0x8($24)\n"
        "sll $17, $11, 2\n"
        "lw $7, 0x4($24)\n"
        "addu $12, $16, $3\n"
        "lw $6, 0x0($2)\n"
        "addu $13, $4, $17\n"
        "sll $10, $8, 2\n"
        "addu $2, $15, $11\n"
        "sll $9, $7, 2\n"
        "addu $14, $19, $18\n"
        "addu $2, $2, $7\n"
        "addu $12, $12, $8\n"
        "addu $13, $13, $9\n"
        "addu $14, $14, $10\n"
        "sw $4, 0x28($29)\n"
        "lui $5, %%hi(D_003CCEE0)\n"
        "sw $3, 0x0($29)\n"
        "addiu $5, $5, %%lo(D_003CCEE0)\n"
        "sw $2, 0x38($29)\n"
        "lui $4, (0x800000 >> 16)\n"
        "sw $17, 0x8($29)\n"
        "addiu $22, $22, 0x1\n"
        "sw $18, 0x10($29)\n"
        "sw $15, 0x18($29)\n"
        "sw $16, 0x20($29)\n"
        "sw $19, 0x30($29)\n"
        "sw $12, 0x40($29)\n"
        "sw $13, 0x48($29)\n"
        "sw $14, 0x50($29)\n"
        "jal FUN_00380ec0\n"
        "sw $20, 0x58($29)\n"
        "lw $3, 0x74($29)\n"
        "lw $2, 0x4($3)\n"
        "sltu $2, $22, $2\n"
        "bnez $2, L_0015DE18\n"
        "addiu $2, $23, 0x4\n"
        "L_0015DFC0:\n"
        ".set at\n"
        ".set reorder\n"
        : "+r"(used), "+r"(alloc), "+r"(i)
        : "r"(obj), "r"(a0_)
        : "$2","$3","$4","$5","$6","$7","$8","$9","$10","$11","$12","$13","$14","$15","$16","$17","$18","$19","$20","$24","$25","$31",
          "hi","lo","$f0","$f1","$f2","$f3","$f4","$f5","$f6","$f7","$f8","$f9","$f10","$f11","$f12","$f13","$f14","$f15","$f16","$f17","$f18","$f19","memory");
        __asm__ volatile("" : "+g"(cats));
    }
#else
    items = 0;
    FUN_0017b350(D_003CCE88);
    extras = 0;
    big = 0;
    FUN_00385cc0(obj->map);
    total = 0;
    room = 0;
    debug_print(0x800000, D_003CCE98);

    for (; i < list_size(&obj->cats); i++) {
        Category *c = *FUN_00384f10(&obj->cats, i);
        List *a = &c->items;
        List *b = &c->extras;
        List *d = &c->big;
        s32 cat_used = (b->count + a->count) * 4 + d->count * 12;
        s32 cat_alloc = (b->capacity + a->capacity) * 4 + d->capacity * 12;

        items += a->count;
        big += d->count;
        used += cat_used;
        extras += b->count;
        total += a->count + b->count + d->count;
        room += a->capacity + b->capacity + d->capacity;
        alloc += cat_alloc;

        if (i % 25 == 24) {
            volatile s32 j;

            for (j = 0; j < 1000000; j++)
                ;
        }

        debug_print(0x800000, D_003CCEE0, c->name->str,
                     a->count, a->capacity, a->count * 4, a->capacity * 4,
                     b->count, b->capacity, b->count * 4, b->capacity * 4,
                     d->count, d->capacity, d->count * 12, d->capacity * 12,
                     d->count + b->count + a->count,
                     d->capacity + b->capacity + a->capacity,
                     d->count * 12 + b->count * 4 + a->count * 4,
                     d->capacity * 12 + b->capacity * 4 + a->capacity * 4,
                     cat_alloc - cat_used);
    }
#endif

    debug_print(0x800000, D_003CCF28);
    {
        f32 n = items;
        f32 e = extras;
        f32 g = big;

        debug_print(0x800000, D_003CCF38, items, extras, lib_fptodp(n / e * 100.0f), big,
                     lib_fptodp(g / n), lib_fptodp(g / e));
    }
    debug_print(0x800000, D_003CCFC0, total, room, room - total);
    debug_print(0x800000, D_003CD008, used, lib_fptodp((f32)used * 0.0009765625f),
                 alloc, lib_fptodp((f32)alloc * 0.0009765625f),
                 alloc - used, lib_fptodp((f32)(alloc - used) * 0.0009765625f));
}
