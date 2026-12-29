#include "../include/function_names.h"
#include "../include/common.h"
extern s32 D_006EB390[];
extern s32 D_003D9BE8[];
extern s32 D_003FC0C8;
s32 *Effect_type(void);
s32 __si_type_info_construct(void *, void *, void *);

s32 *Power_Buff_type(void)
{
  s32 *self = D_006EB390;
  if (self[0] == 0)
  {
    Effect_type();
    __si_type_info_construct(self, D_003D9BE8, &D_003FC0C8);
  }
  return self;
}
