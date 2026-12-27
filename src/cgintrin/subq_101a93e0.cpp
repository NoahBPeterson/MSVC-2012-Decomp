// Peephole for an XMM compare whose result feeds a conditional branch.
#include "tuple.h"
#include "context.h"

struct tagSYM {
    char pad_00[0x18];
    Tuple *field_18;             // 0x18
    char pad_1c[0x48];
};

struct tagINTRINOPCODEMAP {
    unsigned opcode;
    unsigned flags;                 // 0x400: the operands change places; 0x2c800: info is a type
    unsigned info;                  // a TupleType or, for a comparison, its condition
};
extern tagINTRINOPCODEMAP IntrinOpcodeMap[];
extern const unsigned char MdCCToCC[];
extern const unsigned char TupCCInverse[];

static __forceinline __int64 ValueOf(Tuple *t) { return *(__int64 *)&t->field_28; }

static __forceinline int KindMask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

unsigned char CCPTupCondcode(Tuple *);
void __fastcall CCPChangeCC(Tuple *, unsigned char);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);
Tuple *__fastcall CgiLowerIntrin(Tuple *);

// @ 0x101a93e0 forced 0,1,29/2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28; shrinkwrap off; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; headmerge L5#1 off; headmerge L20#1 off; prio _use$1 last
Tuple *__fastcall CgiXmmCmpPeep(Tuple *t, Tuple **out)
{
    if (!(IntrinOpcodeMap[t->intrinNum].flags & 8))
        return 0;
    Tuple *dst = t->dst;
    if (!dst)
        return 0;
    if (!KindMask(dst->kind))
        return 0;
    if (!dst->sym->field_18)
        return 0;
    Tuple *use = Tuple::FindUse(t, 0);
    if (use->opcode != 0x53d)
        return 0;
    Tuple *mem = use->src->next;
    if (mem->kind != 7)
        return 0;
    if (ValueOf(mem) != 0 && ValueOf(mem) != 1)
        return 0;
    Tuple *useDst = use->dst;
    if (!useDst)
        return 0;
    if (!KindMask(useDst->kind))
        return 0;
    if (!useDst->sym->field_18)
        return 0;
    Tuple *test = Tuple::FindUse(use, 0);
    if (test->opcode != 0x546 && test->opcode != 0x552)
        return 0;
    unsigned char cc = CCPTupCondcode(test);
    if (cc != 1 && cc != 2)
        return 0;
    unsigned char newCC = MdCCToCC[IntrinOpcodeMap[t->intrinNum].info - 0x22];
    if (cc == 2) {
        if (ValueOf(mem) == 1)
            newCC = TupCCInverse[newCC];
    } else if (cc == 1) {
        if (ValueOf(mem) == 0)
            newCC = TupCCInverse[newCC];
    }
    CCPChangeCC(test, newCC);
    Tuple *newDst = Tuple::ReplaceDst(t, dst, useDst);
    newDst->reg = &tlsContext.registers[353];
    tagSYM *reg = &tlsContext.registers[353];
    Tuple *flags = test->src;
    if (test->opcode != 0x552)
        flags = flags->next;
    flags->reg = reg;
    SymSetSyDef(useDst->sym, t);
    Tuple::Remove(use, (int)t);
    if (out)
        *out = t->next;
    return CgiLowerIntrin(t);
}
