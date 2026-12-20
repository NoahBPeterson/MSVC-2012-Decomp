// Points-to analysis: turn a load/store through a pointer with a known single target into a direct symbol access.
#include "tuple.h"

struct tagSYM {
    char pad_00[8];
    unsigned char kind_8;   // 0x08
    char pad_09[3];
    tagSYM *parent;         // 0x0c
    char pad_10[0x08];
    Tuple *value;           // 0x18
    char pad_1c[0x34];
    unsigned char flags_50; // 0x50
};

extern const unsigned long SymExtractOpcode[];
tagSYM *__fastcall SymKeyToSym(unsigned long key);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long off);
extern "C" void __fastcall sub_10236600(Tuple *);

class PointsToAnalysis {
public:
    union AddrOf {
        struct { unsigned long field_0; long field_4; };
        char raw[8];
        AddrOf();   // not inline: GetAddrOf builds the result through a hidden pointer
    };
private:
    static AddrOf __fastcall GetAddrOf(tagSYM *sym, AddrOf const *list);
    void ReplaceDerefInInstr(Tuple *instr, AddrOf *list);
};

// @ 0x102366b0 open 93% regalloc: src1 is spilled into the instr argument slot and sym kept in ebx in the original (this build does the reverse), and the original frame has 8 more bytes of locals (0x14 vs 0xc)
void PointsToAnalysis::ReplaceDerefInInstr(Tuple *instr, AddrOf *list)
{
    if (instr->opcode != 0x510 && instr->opcode != 0x525)
        return;

    Tuple *src1 = instr->src;
    Tuple *src2 = instr->dst;
    Tuple *ref = src2;
    if (ref->kind != 6) {
        if (src1->kind != 6)
            return;
        ref = src1;
    }
    if (!ref)
        return;

    Tuple *base = ref->src;
    AddrOf a = GetAddrOf(base->sym, list);
    if (!(a.field_0 | a.field_4))
        return;
    if (a.field_0 == (unsigned long)-1 && a.field_4 == 0)
        return;

    tagSYM *sym = SymKeyToSym(a.field_0);
    if (sym->flags_50 & 2)
        return;

    unsigned short size = (unsigned short)instr->type.bits;
    size &= 0xfff;
    tagSYM *eq = SymMakeEquiv(sym, instr->type, size, a.field_4);
    Tuple *repl = Tuple::MakeSym(SymExtractOpcode[sym->kind_8], instr->type, eq);
    if (sym->flags_50 & 8) {
        tagSYM *p = sym->parent;
        if (sym != p)
            p->flags_50 |= 8;
    }
    if (ref == src1)
        Tuple::ReplaceAndUnlinkSrc(instr, ref, repl);
    else
        Tuple::ReplaceAndUnlinkDst(instr, ref, repl);

    if ((1 << base->kind) & 6) {
        Tuple *def = base->sym->value;
        if (def)
            sub_10236600(def);
    }
}
