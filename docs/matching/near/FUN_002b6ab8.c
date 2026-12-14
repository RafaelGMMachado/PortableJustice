struct V2 { float x; float y; } __attribute__((packed, aligned(4)));

struct V2 *FUN_002b6ab8(struct V2 *out, char *o)
{
    struct V2 r;
    r.x = -1.0f;
    r.y = -1.0f;
    if (*(unsigned char *)(o + 0x88) < 0x10) {
        r.x = *(int *)(o + *(unsigned char *)(o + 0x88) * 8 + 8);
        r.y = *(int *)(o + *(unsigned char *)(o + 0x88) * 8 + 12);
    }
    *out = r;
    return out;
}
