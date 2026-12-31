// globdf.obj: updating availability data-flow sets.
#include "block.h"

struct tagBV;
void __fastcall SbvAnd(tagBV *a, tagBV *b);
void __fastcall SbvCalcDataFlow(tagBV *a, tagBV *b, tagBV *c, tagBV *d, unsigned char *e);


struct AvailList {
    char pad_0[4];
    AvailList *next;              // 4
    void *field_8;                // 8
};

// @ 0x1018dd60 exact
template <bool B>
void GdfUpdateAvail(tagBLOCK *block, unsigned char *changed)
{
    AvailList *p = (AvailList *)block->incoming;
    if (p && !(block->flags_int & 0x100000)) {
        for (; p; p = p->next)
            SbvAnd((tagBV *)block->field_50, *(tagBV **)((char *)p->field_8 + 0x54));
    }
    SbvCalcDataFlow((tagBV *)block->field_54, (tagBV *)block->field_44,
                    (tagBV *)block->field_50, (tagBV *)block->field_48, changed);
}

template void GdfUpdateAvail<true>(tagBLOCK *, unsigned char *);
