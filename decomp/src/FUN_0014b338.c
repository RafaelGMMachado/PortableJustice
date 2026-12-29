typedef short s16; typedef unsigned short u16; typedef int s32; typedef float f32;
struct P { u16 x, y, life, vx, vy; };
struct O { char pad[0x64]; f32 lim; char pad2[0x1a]; s16 sz; s16 tail; s16 head; char pad3[0x4B0 - 0x88]; struct P *arr; };

void FUN_0014b338(struct O *o) {
    s32 i = o->head;
    if (i != o->tail) {
        do {
            struct P *p = (struct P *)((char *)o->arr + i * 10);
            p->x += p->vx;
            p->y += p->vy;
            p->life += 7;
            if (!((s16)p->life < (s16)(s32)o->lim)) {
                o->head = (u16)o->head + 1;
                if (o->head == o->sz) o->head = 0;
            }
            i++;
            if (i == o->sz) i = 0;
        } while (i != o->tail);
    }
}
