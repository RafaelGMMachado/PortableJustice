struct Q { float x, y, z, w; };
extern short FUN_00142d70(float, float);
int FUN_00104db8(struct Q *q)
{
    return FUN_00142d70(2.0f * (q->x * q->y + q->z * q->w),
                 q->x * q->x - q->y * q->y - q->z * q->z + q->w * q->w);
}
