typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct { f32 x, y, z; } V3;

typedef struct Node {
    u8 pad0[0xC];
    s16 x;
    s16 y;
    s32 pad10[2];
    struct Node *next;
} Node;

typedef struct {
    u8 pad0[0x28];
    s32 ox;
    s32 oy;
} Grid;

typedef struct {
    u8 pad0[0x30];
    Node *head;
} Search;

typedef struct {
    u8 pad0[8];
    Search *search;
    s32 padC;
    s32 count;
    u8 pad14[0x1C - 0x14];
    V3 pts[16];
} Path;

extern Grid *D_003F7368;
extern void FUN_00193780(Search *s);

void FUN_00193b38(Path *self)
{
    Node *head = self->search->head;

    if (head != 0) {
        V3 v;
        Node *prev;
        Node *cur;
        s32 n;
        Node *nn;

        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        prev = head;
        cur = head->next;
        n = 1;
        if (cur != 0) {
            nn = cur->next;

            head->next = 0;
            while (nn != 0) {
                cur->next = prev;
                prev = cur;
                cur = nn;
                nn = nn->next;
                if (++n >= 0x11) {
                    break;
                }
            }
            cur->next = prev;
            self->count = 0;
            {
                nn = cur;

                if (nn != 0) do {
                    n = self->count;
                    if (n >= 16) {
                        break;
                    }
                    v.x = (nn->x + D_003F7368->ox) * 24;
                    v.y = (nn->y + D_003F7368->oy) * 24;
                    self->pts[n] = v;
                    self->count++;
                    nn = nn->next;
                } while (nn != 0);
            }
        } else {
            v.x = (head->x + D_003F7368->ox) * 24;
            v.y = (head->y + D_003F7368->oy) * 24;
            self->pts[0] = v;
            self->count = n;
        }
        FUN_00193780(self->search);
    }
}
