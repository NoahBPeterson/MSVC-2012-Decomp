// Legalizing the operands of a machine instruction (lower.obj).
#include "tuple.h"

extern signed char g_10006909[], g_10006911[], g_10006912[];
extern signed char g_1000690a[], g_1000690b[], g_1000690c[];

tagSYM *__fastcall SymMakeTmpVar(TupleType type);
void __fastcall LoMdAddCopy(Tuple *a, Tuple *b, Tuple *c);
unsigned long __fastcall LoMOVorLEA(Tuple *t);

static __forceinline int Get(const signed char *table, int i) { int v = table[i]; __assume(i >= 0); return v; }
static __forceinline unsigned char KindOf(Tuple *t) { __assume(t != 0); return t->kind; }
static __forceinline int IsMem(int kind) { int mask = (1 << kind) & 0x18; if (!mask) return 0; return mask; }

static __forceinline int NeedsReg(Tuple *t, Tuple *opr, int c)
{
    if (c == 0) return 1;
    if (c == 1) { if (KindOf(t->dst) == 1) return 0; return 1; }
    if (c == 4) { if (!IsMem(opr->kind)) return 0; return 1; }
    return 0;
}

// @ 0x101468c0 forced 0,1,4,5,6,7,8,11,13,25,9,10,14,15,16,19,2,3,12,17,18/20,21,22,23,24
void __fastcall LoMdLegalizeSimpleInstr(Tuple *t)
{
    int idx = t->opcode * 11;
    Tuple *opr;
    int c;

    if (Get(g_10006911, idx)) {
        Tuple *dst = t->dst;
        if (g_10006909[idx] == 0 && KindOf(dst) != 1) {
            TupleType type = dst->type;
            Tuple *reg = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), 0);
            LoMdAddCopy(dst, reg, t);
            Tuple::ReplaceDst(t, dst, reg);
        }
    }

    int n = Get(g_10006912, idx);
    if (n < 1)
        return;

    opr = t->src;
    c = g_1000690a[idx + (opr->kind != 7) * 3];
    if (opr->kind != 1) {
        if (NeedsReg(t, opr, c)) {
            TupleType type = opr->type;
            Tuple *reg = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), 0);
            Tuple::MakeUnary(LoMOVorLEA(opr), reg->type, reg, opr, Tuple::InsertAfter, t->prev);
            Tuple *q = Tuple::ReplaceAndUnlinkSrc(t, opr, reg);
            Tuple::Free(opr);
            opr = q;
        }
    }

    if (n < 2)
        return;
    opr = opr->next;
    c = g_1000690b[idx + (opr->kind != 7) * 3];
    if (opr->kind != 1) {
        if (c == 0 || (c == 2 && KindOf(t->src) != 1)) {
            TupleType type = opr->type;
            Tuple *reg = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), 0);
            LoMdAddCopy(reg, opr, t->prev);
            opr = Tuple::ReplaceSrc(t, opr, reg);
        }
    }

    if (n < 3)
        return;
    opr = opr->next;
    c = g_1000690c[idx + (opr->kind != 7) * 3];
    if (opr->kind != 1) {
        if (c == 0 || (c == 6 && KindOf(t->src->next) != 1)) {
            TupleType type = opr->type;
            Tuple *reg = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), 0);
            LoMdAddCopy(reg, opr, t->prev);
            Tuple::ReplaceSrc(t, opr, reg);
        }
    }
}
