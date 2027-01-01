#include "fesymbol.h"
#include "tuple.h"
#include "context.h"

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0xb2];
    unsigned char precisionFlags;
    char field_b3[4];
    unsigned flags;
};
#pragma pack(pop)

int MscHasStructParam(int, TupleType, unsigned long);
void PtInlHasBigStackHelper(tagSYMBOL *);
void sub_1005efc0(void *, tagSYMBOL *);
void walk_syms_with_context(int, void *, void (*)(void *, tagSYMBOL *));
struct tagFUNC;

// @ 0x1017f950 exact
bool PtInlHasStructParam(tagSYMBOL *sym, TupleType type)
{
    return static_cast<bool>(MscHasStructParam(sym->flags_int, type, sym->field_44_u));
}

// @ 0x1017f910 exact
int PtInlHasBigStack(tagFUNC *)
{
    tlsContext.tls_11530 = 0;
    walk_syms_with_context(1, (void *)PtInlHasBigStackHelper, sub_1005efc0);
    return (int)tlsContext.tls_11530 > 0x2000;
}

// @ 0x101a9d30 forced 0,3,4,5,6,1,2
int PtInlCGPathMixesPrecision(tagCALLGRAPHNODE *path, tagCALLGRAPHNODE *node)
{
    unsigned char modes = path->precisionFlags >> 5;
    if ((modes & 2) && !(node->flags & 0x40000))
        return 1;
    if ((modes & 1) && (node->flags & 0x40000))
        return 1;
    return 0;
}
