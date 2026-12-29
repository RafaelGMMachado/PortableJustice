/* Forwards to the base update. */
#include "../include/function_names.h"
extern void HUDMessage_v9(void *, const unsigned short *);

void HUDBriefMessage_v9(void *o, const unsigned short *src)
{
    HUDMessage_v9(o, src);
}
