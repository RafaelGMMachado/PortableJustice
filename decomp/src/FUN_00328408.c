typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VE { s16 d; s16 i; void (*f)(void *, void *); };
struct VT { char pad[0xF0]; struct VE e; };
struct Obj { s32 type; char pad[0x28]; struct VT *vt; };
struct Node { struct Obj *obj; struct Node *next; };

void FUN_00328408(struct Node **arg0)
{
  struct Node *n;
  struct Obj *o;
  for (n = *arg0; n != 0; n = n->next)
  {
    o = n->obj;
    if (o->type == 3)
    {
      struct VE *e = &o->vt->e;
 do { e->f(((char *) o) + e->d, o); } while (0);
    }
  }

}
