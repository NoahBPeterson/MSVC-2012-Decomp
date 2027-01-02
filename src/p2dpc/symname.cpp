#include "fleet/p2dpc_s016.h"


// @ 0x10232c30 forced frame align pad
void DPCCodeEmitter::GenSymName(tagSYM *s, int a)
{
    text.Append("v");
    text.Append((unsigned long)s->flags_20);
    if (a)
        text.Append("_tag");
}
