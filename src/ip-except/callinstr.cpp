// ip-except.obj: process a call instruction for interprocedural exception optimisation.
#include "fesymbol.h"
#include "bitvector.h"

extern "C" __declspec(dllimport) char *__cdecl strstr(const char *, const char *);

enum tagMEMPOOL {};
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);

struct tagCALLGRAPHNODE {
    char field_0[0x8c];
    unsigned ehIndex;                                   // 0x8c  top bit: a flag
};
#pragma pack(push, 1)
#pragma pack(pop)

// The accessor asserts after the read: the bit is shifted out as a value, not tested in place.
static __forceinline unsigned IsDefined(tagSYMBOL *sym)
{
    unsigned v = sym->isDefined;
    __assume(sym != 0);
    return v;
}

struct EHState { char field_0[0x28]; unsigned long index; };          // 0x28
struct EHScope { int field_0; EHState *state; };                      // 0x04
struct Region {
    char field_0[0xc];
    unsigned char kind;                                 // 0x0c  3: a try region
    char field_d[0x17];
    EHScope *scope;                                     // 0x24
};
struct Owner { char field_0[0x30]; Region *region; };               // 0x30
struct Block { char field_0[0x18]; Owner *owner; };                 // 0x18
struct Flow { char field_0[0x24]; Block *block; };                  // 0x24
struct Link2 { int field_0; Flow *flow; };
struct Link1 { int field_0; Link2 *next; };

class Tuple {
public:
    char field_0[0x30];
    Link1 *field_30;                                    // 0x30
    static tagSYMBOL *GetCallFeSym(Tuple *);
};

class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled { public: T value; };

namespace InterProceduralExceptionOptimization {
extern AccessControlled<unsigned char, ValidateNoWorkerWrite> TreatExternalCallsOptimistically;

class CppEHRegionNode {
public:
    char field_0[0x1c];
    tagBV *calledStates;                                // 0x1c
    tagBV *thrownStates;                                // 0x20
    char field_24[0xc];
    char pool;                                          // 0x30
    char field_31[3];
    unsigned char flags;                                // 0x34  1: may throw anything, 0x20: throws out of here
};

// @ 0x101cd520 forced shrinkwrap off; reg _region$1 ecx
void ProcessCallInstruction(Tuple *t, CppEHRegionNode *node)
{
    tagSYMBOL *sym = Tuple::GetCallFeSym(t);
    if (sym == 0) {
        node->flags |= 1;
    } else if (!(sym->flags & 0x800)) {
        if (!IsDefined(sym)) {
            if (sym->name && strstr(sym->name, "_CxxThrowException")) {
                Region *region = t->field_30->next->flow->block->owner->region;
                EHState *state;
                if (region->kind == 3 && (state = region->scope->state) != 0) {
                    if (node->thrownStates == 0) {
                        int pool = node->pool;
                        tagBV *bv = BvAllocPbv((tagMEMPOOL)pool);
                        bv->pool = pool;
                        node->thrownStates = bv;
                    }
                    SbvSetBit(node->thrownStates, state->index);
                } else {
                    node->flags |= 0x20;
                }
            } else if (!TreatExternalCallsOptimistically.value) {
                node->flags |= 1;
            }
        } else if (sym->field_5c_u8 & 0x20) {
            tagCALLGRAPHNODE *info = sym->node;
            if (node->calledStates == 0) {
                int pool = node->pool;
                tagBV *bv = BvAllocPbv((tagMEMPOOL)pool);
                bv->pool = pool;
                node->calledStates = bv;
            }
            SbvSetBit(node->calledStates, info->ehIndex & 0x7fffffff);
        } else {
            node->flags |= 1;
        }
    }
}
}
