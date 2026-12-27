// Whether a load of a spilled candidate can be replaced by computing its value again: the instruction that defined it
// is repeated at the load, so everything it reads has to be in the same register there as at the definition.
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "tuple.h"
#include "context.h"

struct SymHome {
    char pad_0[0x38];
    unsigned candidate;                             // 0x38
};
struct tagSYM {
    unsigned short type;                            // the register's type; its low 12 bits are the size
    char pad_2[0xa];
    SymHome *home;                                  // 0xc
};
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    int field_4;
    Tuple *def;                                     // 0x8: the definition it reloads
    int field_c;
    unsigned block;                                 // 0x10: for a load at a block's start, the block
    unsigned position;                              // 0x14
    unsigned defPosition;                           // 0x18
    unsigned atBlock : 1;                           // 0x1c: at the start of a block (blocks[block].firstPosition)
    unsigned flag2 : 1;
    unsigned flag4 : 1;
    unsigned flag8 : 1;
    unsigned flag10 : 1;
};
struct tagNCOLREGION;
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    tagNCOLREGION *regions;                         // 0x8: none when the candidate has no register anywhere
    char pad_c[0x40];
    unsigned flags;                                 // 0x4c
    char pad_50[0xc];
};
enum { LIFE_FLAG_2 = 2 };
struct BlockData {
    char pad_0[0x24];
    unsigned firstPosition;                         // 0x24
    char pad_28[0xc];
};
struct FuncInfo {
    char pad_0[0xe4];
    unsigned flags;                                 // 0xe4
};
enum { FUNC_HAS_EH = 0x800000, FUNC_HAS_SEH = 0x4000000 };
enum { OP_114 = 0x114, KIND_MEM = 2, KIND_5 = 5, KIND_6 = 6 };

tagSYM *NColGetPhysregAssignedAtAppear(unsigned, tagNCOLLIFETIME *);
int NColInSpillRange(tagSYM *, unsigned);
int NColCanExtendAlreadyProcessed(unsigned, tagNCOLLIFETIME *, Tuple *, tagNCOLLIFETIME *);
int NColHasLoadAtPoint(tagNCOLLIFETIME *, unsigned);
tagREGION *MscGetNearestEnclosingTryRegion(Tuple *, tagREGION *);

// The register has the operand's size.
#define SAME_SIZE(op, reg) (!((unsigned short)((op)->type.bits ^ (reg)->type) & 0xfff))

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

static __forceinline tagNCOLLIFETIME *CandidateOf(tagSYM *sym)
{
    tagNCOLLIFETIME *lifetime = &State()->candidates[sym->home->candidate];
    __assume(lifetime != 0);
    return lifetime;
}

// Keep the second test conditional. The original reads the flags separately.
static __forceinline int hasEH(FuncInfo *func)
{
    _ReadWriteBarrier();
    return (func->flags & FUNC_HAS_EH) != 0;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 32);
    return kind;
}

// An operand in memory of the kinds 5 and 6: the mask is the result.
static __forceinline int IsMemoryKind(unsigned char kind)
{
    int mask = (1 << kind) & ((1 << KIND_5) | (1 << KIND_6));
    if (!mask)
        return 0;
    return mask;
}

// Kind 6 is in the mask already; the original compares with it once more.
static __forceinline int IsMemoryTuple(Tuple *t)
{
    unsigned char kind = t->kind;
    return IsMemoryKind(kind) || kind == KIND_6;
}

// life: the spilled candidate; load: the load to replace; def: the position of the definition to repeat.
// @ 0x100c7640 forced 0,20,21,22,23,1,2,3,4,7,8,9,10,11,12,13,14,17,18,5,6,15,16,24,25,45,31,32,37,19,26,27,28,29,30,34,35,36,33,38,39,40,41,42,43,44; speed off; counts entry=24515 fill L3#1=2910/21605 L5#1=312/21293 L7#1=533/20760 L7#2=2623/18137 L7#3=10320/7817 L7#4=7804/13 L13#1=0/24515 L13#2=20546/3969 L15#1=1026/2943 L17#1=0/2943 L18#1=0/2943 L18#2=2928/15 L18#3=15/0 L20#1=1304/1624 L20#2=1624/0 L28#1=21519/46912 L29#1=22910/24002 L31#1=22904/6 L34#1=12146/10758 L35#1=10700/58 L39#1=11682/464 L41#1=405/59 L41#2=59/0 L44#1=59/0 L46#1=0/59 L46#2=59/0 L50#1=11682/0 L52#1=11671/11 L52#2=11/0 L55#1=4932/6750 L56#1=88/6662 L56#2=6591/71 L58#1=2564/2368; reg t588 esi; reg _src$1 edi; reg _reg$1#1 ebx; reg _dst$1 ecx; reg _src$1#2 edx; reg t574 eax; cse L18#3 off; prio t588 27; prio __tls_index$1 28; prio __tls_array$1 30; reg _load$1#3 ecx; order 20 2 < 1; swap 179
int NColLoadCanBeRecalcd(tagNCOLLIFETIME *life, tagNCOLLOAD *load, unsigned def)
{
    int defsTracked = 0;
    if (!(load->atBlock || load->flag8)) {
        Tuple *at = State()->tuples[load->position];
        if (at->flags & TUPLE_IS_INSTR) {
            Tuple *dst = at->dst;
            if (dst && dst->kind == KIND_REG && !dst->reg && (CandidateOf(dst->sym)->flags & LIFE_FLAG_2))
                defsTracked = 1;
        }
    }
    Tuple *t = State()->tuples[def];
    FuncInfo *func = ((FuncInfo *&)State()->func);
    if ((func->flags & FUNC_HAS_SEH) || hasEH(func)) {
        // with exception handling the load and the definition have to be in the same try region
        if (t->opcode != OP_114) {
            Tuple *src = t->src;
            if (src) {
                if (KindOf(src) == KIND_MEM || IsMemoryTuple(src)) {
                    tagREGION *region = MscGetNearestEnclosingTryRegion(t, State()->tls_113f8);
                    if (region && MscGetNearestEnclosingTryRegion(State()->tuples[load->position], State()->tls_113f8) != region)
                        return 0;
                }
            }
        }
    }
    Tuple *src = t->src;
    unsigned position = load->position;
    for (; src; src = src->next) {
        if (src->kind != KIND_REG)
            continue;
        if (defsTracked)
            return 0;
        tagNCOLLIFETIME *candidate = &State()->candidates[src->sym->home->candidate];
        if (!candidate->regions) {
            if (load->atBlock || load->flag2 || load->flag8 || load->flag10)
                return 0;
            continue;
        }
        if (load->atBlock) {
            tagSYM *reg = NColGetPhysregAssignedAtAppear(position, candidate);
            if (!reg || !SAME_SIZE(src, reg))
                return 0;
            unsigned start = State()->blockData[load->block].firstPosition;
            if (NColGetPhysregAssignedAtAppear(start, candidate) != reg)
                return 0;
            if (NColInSpillRange(reg, position) || NColInSpillRange(reg, start))
                return 0;
            continue;
        }
        if (load->flag8)
            return 0;
        if (load->flag2 && NColHasLoadAtPoint(candidate, position))
            return 0;
        tagSYM *reg = NColGetPhysregAssignedAtAppear(position, candidate);
        if (reg) {
            if (!SAME_SIZE(src, reg) || NColInSpillRange(reg, position))
                return 0;
        } else if (!NColCanExtendAlreadyProcessed(position, candidate, src, life)) {
            return 0;
        }
    }
    return 1;
}
