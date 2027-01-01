// Creating a data set: allocate enough room for the simple and value counts.
#include "callgraph.h"
#include "pool.h"

struct tagPGDSIMPLECOUNTRECORD;


#pragma pack(push, 1)
#pragma pack(pop)

// @ 0x10218900 exact
tagPGDSIMPLECOUNTRECORD *__fastcall PogoPrepCreatePGDDataSet(tagCALLGRAPHNODE *node)
{
    return (tagPGDSIMPLECOUNTRECORD *)getmem(20, (node->profile->field_36 + node->profile->field_34) * 8);
}
