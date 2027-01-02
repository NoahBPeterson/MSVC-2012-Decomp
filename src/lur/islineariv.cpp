#include "decls.h"

// @ 0x1008b350 forced 0,2,3,5,6,8,11,12,13,14,1,4,7,9,10; reg sym esi; reg loop edx; reg lur edi; reg e edx; reg stride edx; order 5 2 < 1
int __fastcall LurIsLinearIv(tagLOOP *loop, tagSYM *sym, __int64 *out)
{
    if (!(sym->flags_3a & 1))
        return 0;
    tagLUR *lur = loop->lur;
    Tuple *stride;
    if (lur->field_48 && sym->field_c_int == ((LinearCheck *)lur->field_48)->field_24->field_c) {
        stride = lur->field_44;
    } else {
        StrideEntry *e = (StrideEntry *)loop->field_44;
        if (!e)
            return 0;
        for (;;) {
            if (sym->field_c_int == ((LinearCheck *)e->field_0)->field_24->field_c)
                break;
            e = e->next;
            if (!e)
                return 0;
        }
        stride = e->field_4;
    }
    *out = *(__int64 *)&stride->field_28;
    return 1;
}
