typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

struct FUN_0017d1b0_Node
{
    struct FUN_0017d1b0_Node *next;
};

struct FUN_0017d1b0_Node *FUN_0017d1b0(
    void *arg0,
    struct FUN_0017d1b0_Node *arg1,
    struct FUN_0017d1b0_Node *arg2
)
{
    struct FUN_0017d1b0_Node *current;

    current = arg2;

    if (current != 0)
    {
        do
        {
            if (arg1 == current)
            {
                return current;
            }

            current = current->next;

        } while (current != 0);
    }

    return 0;
}
