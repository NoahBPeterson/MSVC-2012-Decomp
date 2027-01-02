// build: ltcg
// Other sizeopt.obj routines.
#include "context.h"
#include "tuple.h"
#include "symbol.h"
struct tagPOGOVALUEPROBE;
struct tagPROBEINFO;

struct casenode_st {
    casenode_st *next;
    int field_4;
    __int64 low;                            // +08: the first value of the case
    __int64 high;                           // +10: the last value of the case
};

struct SwitchInfo {
    int field_0;
    int field_4;
    unsigned id;
};

struct tagPOGOVALUEPROBE {
    int field_0;
    Tuple *assign;
};

extern TupleType g_103f3380;                // the unsigned type of a switch on 64 bits
extern TupleType g_103f338c;                // the signed one

tagPOGOVALUEPROBE *PogoSwLookupSwitch(unsigned);
tagPROBEINFO *PogoSetSwitchBranchInfo(Tuple *);
void PogoAnnotateValueBranch(Tuple *, __int64, __int64);

// Its body stands in sym/setdef.cpp. It is here because the linked callers keep the tuple in edx over the call.
__declspec(noinline) void SymSetSyDef(tagSYM *sym, Tuple *def)
{
    for (tagSYM *s = sym->root; s; s = s->nextEquiv)
        if (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset))
            s->def = def;
}

// Accessors with an assertion: the original reads both fields again at each of these uses.
static __forceinline int Mode(CContext *state)
{
    __assume(state != 0);
    return state->profileMode;
}

static __forceinline tagSYM *SymOf(Tuple *leaf)
{
    __assume(leaf != 0);
    return leaf->sym;
}

// A switch on a 64-bit value: the value is converted to 32 bits, and two branches to the default label catch the
// values below the first case and above the last. Returns whether the type is unsigned.
// @ 0x101e4990 exact
int __fastcall SzoInt64Switch(casenode_st *node, Tuple *instr, Tuple *label, __int64 belowCount, __int64 belowTotal,
                              __int64 aboveCount, __int64 aboveTotal)
{
    __int64 low = node->low;
    __int64 high;
    do {
        high = node->high;
        node = node->next;
    } while (node);
    int isUnsigned;
    TupleType type = (instr->dst->type.bits & 0x1f000) == 0x1000 ? (isUnsigned = 1, g_103f3380)
                                                                    : (isUnsigned = 0, g_103f338c);
    Tuple *value = Tuple::MakeTmpVar(instr->src->type);
    Tuple *convert = Tuple::MakeTmpUnary(0x514, type, value, Tuple::InsertBefore, instr);
    if (!SymOf(convert->dst)->root->nextEquiv)
        SymOf(convert->dst)->def = convert;
    else
        SymSetSyDef(SymOf(convert->dst), convert);
    Tuple *assign = Tuple::MakeUnary(0x510, value->type, value, instr->src, Tuple::InsertBefore, convert);
    if (tlsContext.profileMode == 1) {
        Tuple *sw = Tuple::FindPrevOpcode(instr, 0x58f);
        tagPOGOVALUEPROBE *probe = PogoSwLookupSwitch(((SwitchInfo *)sw->info)->id);
        Tuple::ReplaceSrc(sw, sw->src, value);
        probe->assign = assign;
    }
    Tuple::ReplaceSrc(instr, instr->src, convert->dst);
    Tuple::ChangeLeafType(instr->dst, type);
    instr->type = type;
    Tuple *where = assign->next;
    if (isUnsigned) {
        Tuple *compare = Tuple::MakeTmpCompare(0x53d, value->type, value, Tuple::MakeIntConst(value->type, low),
                                               Tuple::InsertBefore, where);
        Tuple *branch = Tuple::MakeBranch(0x546, 3, label, compare->dst, compare, Tuple::InsertBefore, where);
        if (Mode(&tlsContext) == 1)
            PogoSetSwitchBranchInfo(branch);
        else if (Mode(&tlsContext) == 2)
            PogoAnnotateValueBranch(branch, belowCount, belowTotal);
    }
    Tuple *compare = Tuple::MakeTmpCompare(0x53d, value->type, value, Tuple::MakeIntConst(value->type, high),
                                           Tuple::InsertBefore, where);
    Tuple *branch = Tuple::MakeBranch(0x546, 4, label, compare->dst, compare, Tuple::InsertBefore, where);
    if (tlsContext.profileMode == 1)
        PogoSetSwitchBranchInfo(branch);
    else if (tlsContext.profileMode == 2)
        PogoAnnotateValueBranch(branch, aboveCount, aboveTotal);
    return isUnsigned;
}
