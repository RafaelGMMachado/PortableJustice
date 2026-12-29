/* Reinicia o objeto i: aponta para os dados do mesmo índice e chama as duas inicializações. */
struct Data { char pad[184]; };
struct Obj { char pad[1448]; struct Data *data; };

extern struct Data D_006C2D60[];
extern struct Obj D_006C1DF8[];

extern void FUN_001be3a0(struct Obj *);
extern void FUN_001be448(struct Obj *);

static inline void set_data(struct Obj *o, struct Data *data) { o->data = data; }

static inline void reset(struct Obj *o)
{
    FUN_001be3a0(o);
    FUN_001be448(o);
}

void FUN_001bf668(int i)
{
    set_data(&D_006C1DF8[i], &D_006C2D60[i]);
    reset(&D_006C1DF8[i]);
}
