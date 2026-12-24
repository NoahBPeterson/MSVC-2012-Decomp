// build: /O2
// @ 0x100532a0 forced 0,1,3,4,5,6,7,8,9,10,12,11,13,14,15,16,17,18,19,2~; frame align pad; reg _i$1 edi; reg t315 edi; reg _v$1 edx
// ECGGetVirtualMemberFunctions from ecg.obj: for every type id in a bit vector, get the type;
// for a class type, walk its virtual member function list, call the callback on each member,
// and set the member's bit in the output set.
#include "tuple.h"

#pragma pack(push, 4)
struct tagSBV {
    unsigned long base;                        // 0
    unsigned __int64 bits;                     // 4
    tagSBV *next;                              // 0xc
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;                              // 0
};
struct tagSBVNEXTPOS {
    void *node;                                // 0
    unsigned bits0;                            // 4
    unsigned bits1;                            // 8
};
struct tagSYMBOL {
    char field_0[0x28];
    unsigned long key;                         // 0x28
};
struct tagVFNode {
    char field_0[4];
    struct tagVFVector *functions;             // 4
    char field_8[0x10];
    tagVFNode *next;                           // 0x18
};
struct tagRICHTYPE {
    char field_0[4];
    unsigned kind : 8;                         // 4
    unsigned field_5 : 24;
    char field_8[0x18];
    tagVFNode *field_20;                       // 0x20
};
struct tagVFVector {
    void **first;                              // 0
    void **last;                               // 4
};
struct tagVFEntry {
    tagSYMBOL *symbol;                         // 0
    tagVFEntry *next;                          // 4
};

unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSBV *SbvAlloc(tagBV *bv);
namespace TypeSystem { tagRICHTYPE *__fastcall GetTypeWithId(unsigned id); }
extern const unsigned __int64 BIT_masks[];

// SbvSetBit with SbvGetOrAddNode inlined (SbvAlloc stays a call), as in bitvect.h.
__forceinline tagSBV *SbvGetOrAddNodeInl(unsigned base, tagBV *v)
{
    tagSBV **pp = &v->head;
    tagSBV *p;
    for (; (p = *pp) != 0; pp = &p->next) {
        if (p->base >= base) {
            if (p->base == base)
                return p;
            break;
        }
    }
    p = SbvAlloc(v);
    p->base = base;
    p->next = *pp;
    *pp = p;
    return p;
}
__forceinline void SbvSetBitInl(tagBV *v, unsigned n)
{
    SbvGetOrAddNodeInl(n & ~63u, v)->bits |= BIT_masks[n & 63];
}
static __forceinline unsigned KindOf(tagRICHTYPE *t)
{
    unsigned kind = t->kind;
    __assume(t != 0);
    return kind;
}

void __fastcall ECGGetVirtualMemberFunctions(tagBV *in, tagBV *out,
    int (__fastcall *callback)(tagSYMBOL *, tagRICHTYPE *))
{
    tagSBVNEXTPOS pos;

    for (unsigned long id = SbvNextEx(in, &pos); id != ~0UL; id = SbvNextEx(0, &pos)) {
        tagRICHTYPE *rt = TypeSystem::GetTypeWithId(id);
        if (KindOf(rt) != 4 && KindOf(rt) != 3)
            continue;
        for (tagVFNode *n = rt->field_20; n != 0; n = n->next) {
            tagVFVector *v = n->functions;
            for (int i = 0; i < (int)(v->last - v->first); ++i) {
                tagVFEntry *e = (tagVFEntry *)v->first[i];
                do {
                    tagSYMBOL *sym = e->symbol;
                    if (callback(sym, rt))
                        SbvSetBitInl(out, sym->key);
                    e = e->next;
                } while (e != 0);
            }
        }
    }
}
