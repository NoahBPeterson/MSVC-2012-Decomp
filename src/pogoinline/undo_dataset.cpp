#include "callgraph.h"
class ValidateNoWorkerWrite {};
template<class T, class Validator> class AccessControlled {
public:
    T value;
};
#pragma pack(push, 1)
#pragma pack(pop)
struct tagPOGODATASET {
    tagPOGODATASET *next_free;
    char field_4[0x1c];
    int field_20;
    char field_24[0x20];
    tagPOGODATASET *child;
};
extern AccessControlled<tagPOGODATASET *, ValidateNoWorkerWrite> PogoDataSetsFreeList;
void PogoPrepAddDataSet(tagCALLGRAPHNODE *, tagPOGODATASET *, tagPOGODATASET *);

// @ 0x10211fd0 forced frame align pad
void PogoInlineUndoPartialInlineDS(tagCALLGRAPHNODE *node, tagPOGODATASET *ds)
{
    if (ds->child) {
        PogoPrepAddDataSet(node, ds, ds->child);
        tagPOGODATASET *child = ds->child;
        child->next_free = PogoDataSetsFreeList.value;
        PogoDataSetsFreeList.value = child;
        ds->child = 0;
    }
    ds->field_20 = node->profile->field_5c_int;
}
