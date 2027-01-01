// Allocating a data set from the free list and linking it into the node's record.
#include "callgraph.h"
#include "pool.h"

class ValidateNoWorkerWrite {};

template <class T, class V>
class AccessControlled {
public:
    T value;
};

struct tagPOGODATASET;

extern AccessControlled<tagPOGODATASET *, ValidateNoWorkerWrite> PogoDataSetsFreeList;

template <class T>
T *__fastcall MscListNew(int count, T **listHead);
template tagPOGODATASET *__fastcall MscListNew<tagPOGODATASET>(int, tagPOGODATASET **);

#pragma pack(push, 1)


struct tagPOGODATASET {
    void *next;
    tagCALLGRAPHNODE *node;
    unsigned long id;
    char pad_c[0x18 - 0xc];
    void *field_18;
    void *field_1c;
};
#pragma pack(pop)

// @ 0x102179b0 exact
tagPOGODATASET *__fastcall PogoPrepAllocateDataSet(tagCALLGRAPHNODE *node, unsigned long id)
{
    // MscListNew does not read its first argument; the node pointer stays in ecx.
    tagPOGODATASET *ds = MscListNew<tagPOGODATASET>((int)node, &PogoDataSetsFreeList.value);
    if (id != (unsigned long)-1) {
        if (node->profile->field_c_dataset)
            node->profile->field_c_dataset->next = ds;
        else
            node->profile->field_8 = ds;
        node->profile->field_c_dataset = ds;
    }
    if (node->profile->field_18)
        ds->field_1c = getmem(20, node->profile->field_18 * 8);
    if (node->profile->field_2c)
        ds->field_18 = getmem(20, node->profile->field_2c * 8);
    ds->node = node;
    ds->id = id;
    return ds;
}
