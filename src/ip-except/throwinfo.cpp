// build: ltcg /Ob1
#include "bitvector.h"

#pragma pack(push, 1)
struct tagMOD;
struct Initializer {
    int field_0;
    Initializer *next;
    unsigned long key;
    char field_c[2];
    int value;
};
struct InitList {
    int field_0;
    Initializer *first;
};
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    char field_c[0x1c];
    unsigned long index;
    char field_2c[11];
    InitList *init;
};
#pragma pack(pop)
tagSYMBOL *symlook(unsigned long, tagMOD *);
enum tagMEMPOOL { POOL_0 };
tagBV *BvAllocPbv(tagMEMPOOL);
unsigned char SbvOrWithChange(tagBV *, tagBV *);
unsigned char SbvTestAndSetBit(tagBV *, unsigned long);

namespace InterProceduralExceptionOptimization {
struct ThrowInfo { int attributes; };

// @ 0x1013a530 forced 0,1,3,4,2,5
tagSYMBOL *GetCatchableTypeArraySymbol(tagSYMBOL *symbol, ThrowInfo *info)
{
    Initializer *item = symbol->init->first;
    for (int i = 0; ; ++i) {
        if (i == 0)
            info->attributes = item->value;
        if (i == 3)
            break;
        item = item->next;
    }
    return symlook(item->key, symbol->module);
}

class CppEHRegionNode {
    char field_0[0x24];
    tagBV *cumulativeThrownTypes;
    tagBV *inFlight;
    unsigned field_2c;
    char pool;
public:
    bool UpdateCumulativeThrownTypes(tagBV *);
    bool AddInFlightThrowInfoSymbol(tagSYMBOL *);
};

// @ 0x10138c20 forced frame align pad
bool CppEHRegionNode::UpdateCumulativeThrownTypes(tagBV *types)
{
    if (!cumulativeThrownTypes) {
        tagMEMPOOL p = (tagMEMPOOL)pool;
        tagBV *bv = BvAllocPbv(p);
        bv->pool = (char)p;
        cumulativeThrownTypes = bv;
    }
    return SbvOrWithChange(cumulativeThrownTypes, types) ? true : false;
}

// @ 0x1013a5b0 forced 0,2,1; frame align pad; reg t73 eax
bool CppEHRegionNode::AddInFlightThrowInfoSymbol(tagSYMBOL *symbol)
{
    if (!inFlight) {
        tagMEMPOOL p = (tagMEMPOOL)pool;
        tagBV *bv = BvAllocPbv(p);
        bv->pool = (char)p;
        inFlight = bv;
    }
    return !SbvTestAndSetBit(inFlight, symbol->index);
}
}
