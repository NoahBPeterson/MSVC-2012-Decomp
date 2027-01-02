// Renaming queries of the loop unroller (lur.obj).
// build: ltcg
#include "lur.h"

int __fastcall LurCanRenameSecondaryIV(tagSEC *sec)
{
    if (sec->field_c || sec->field_10)
        return 1;
    return 0;
}

struct Field40 { char pad_0[0x48]; int flag; };

// @ 0x1008a4c0 forced 0,3,6,4,5,7,8,2,1
int __fastcall LurNothingToRename(tagLOOP *loop)
{
    Field40 *f = (Field40 *)loop->lur;
    if (f && f->flag)
        return 0;
    for (tagSEC *sec = loop->secondary; sec; sec = sec->next)
        if (LurCanRenameSecondaryIV(sec))
            return 0;
    return 1;
}
