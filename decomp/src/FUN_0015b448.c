/* Aplica FUN_0015b2f8 a todas as categorias, ou so as de usuario (prefixo "U:" depois de um "~~"
   opcional). Nomes sao hipoteses. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { u8 pad00[4]; u32 count; } List;
typedef struct { s8 *str; } Name;
typedef struct { u8 pad00[4]; Name *name; } Category;
typedef struct { u8 pad00[4]; List cats; } Self;

extern Category **FUN_00384f10(List *list, u32 index);
extern void FUN_0015b2f8(Category *cat, void *item, s32 flag);

static inline u32 list_size(List *list)
{
    return list->count;
}

static inline s32 is_user(const s8 *s)
{
    if (s == 0 || *s == 0)
        return 0;
    if (s[0] == '~' && s[1] == '~') {
        if (s[2] == 'U' || s[2] == 'u') {
            if (s[3] == ':')
                return 1;
        }
    } else if (s[0] == 'U' || s[0] == 'u') {
        return s[1] == ':';
    }
    return 0;
}

void FUN_0015b448(Self *self, void *item, s32 only_user)
{
    u32 i;

    for (i = 0; i < list_size(&self->cats); i++) {
        Category *c = *FUN_00384f10(&self->cats, i);

        if (only_user == 0 || is_user(c->name->str))
            FUN_0015b2f8(c, item, 0);
    }
}
