#include "fesymbol.h"
struct tagBV;
struct tagPOGODATASET {
    tagPOGODATASET *next;
    char field_4[0x3c];
    tagBV *field_40;
};
struct tagPGD {
    char field_0[8];
    tagPOGODATASET *datasets;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x9e];
    tagPGD *pgd;
    char field_a2[0x5a];
    unsigned flags;
};
#pragma pack(pop)
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> WpaBUPass;
void SbvFree(tagBV *);
void PogoInlineUndoPartialInlineDS(tagCALLGRAPHNODE *, tagPOGODATASET *);

// @ 0x10212010 forced frame align pad
void PogoInlineUndoPartialInlinee(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *node = sym->node;
    node->flags &= ~0x100;
    if (WpaBUPass.value) {
        for (tagPOGODATASET *ds = node->pgd->datasets; ds; ds = ds->next) {
            SbvFree(ds->field_40);
            ds->field_40 = 0;
            PogoInlineUndoPartialInlineDS(node, ds);
        }
    }
}
