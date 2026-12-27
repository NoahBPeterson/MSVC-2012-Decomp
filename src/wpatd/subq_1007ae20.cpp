// wpatd: on-the-fly SSA constant propagation.
// @ 0x1007ae20 forced 0,1,19,20,21,22,2,3,5,6,7,8,9,10,12,13,14,15,16,17,18,11/4; frame align pad; reg _i$1 ecx; headmerge L9#1 off; reg _op$1#1 esi; reg _op$1#2 edx; corder tv513 < _slot$1
#include "tuple.h"

struct tagSYM;
struct s_realt;

struct tagSYM {
    char pad_0[0xc];
    tagSYM *base;               // 0xc
    tagSYM *equivNext;          // 0x10
    char pad_14[4];
    Tuple *def;                 // 0x18
};

struct tagWPACONSTINFO {
    unsigned char kind;         // 0
    char field_1[7];
    union {
        __int64 ival;           // 8
        s_realt *fval;          // 8
    } v;
};

struct SSAUSE {
    Tuple **slot;               // 0
    Tuple *instr;               // 4
};

struct SSAUSEVEC {
    unsigned count;             // 0
    unsigned field_4;           // 4
    SSAUSE *uses;               // 8
};

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagWPACONSTINFO *, ValidateNoWorkerWrite> g_103f985c;
extern __declspec(thread) SSAUSEVEC *tls_114cc;
extern __declspec(thread) int tls_114e4;

int WpaSSAConstPropOptOnFlyIsUseless(Tuple *instr, Tuple *operand);
int WpaSSAConstPropConstArgs(Tuple *instr);
void SsaRemoveAllUses(Tuple *t);
void SsaAddAllUses(Tuple *t);
Tuple *OptExpr(Tuple *t);
void SymSetSyDef(tagSYM *sym, Tuple *t);

// The register kinds of a leaf as a bit mask.
static __forceinline int RegKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Reads the thread-local table pointer again at each call: the two reads at the top of the loop stay separate.
static __forceinline SSAUSEVEC *SsaVecs()
{
    return *(SSAUSEVEC *volatile *)&tls_114cc;
}

void __fastcall WpaSSAConstPropOptOnFly(unsigned int n)
{
    for (unsigned i = 0; i < tls_114cc[n].count; ) {
        Tuple **slot = SsaVecs()[n].uses[i].slot;
        Tuple *ins = SsaVecs()[n].uses[i].instr;
        if (!WpaSSAConstPropOptOnFlyIsUseless(ins, *slot)) {
            int clearedDef = 0;
            Tuple *c;
            SsaRemoveAllUses(ins);
            Tuple **at = slot;
            if (g_103f985c.value[n].kind == 1) {
                Tuple *op = *at;
                __assume(op != 0);
                c = Tuple::MakeIntConst(op->type, g_103f985c.value[n].v.ival);
            } else {
                Tuple *op = *at;
                __assume(op != 0);
                c = Tuple::MakeFloatConst(op->type, g_103f985c.value[n].v.fval);
            }
            Tuple::ReplaceSrc(ins, *slot, c);
            if (WpaSSAConstPropConstArgs(ins)) {
                int kindMask = RegKindMask(ins->dst);
                if (kindMask && ins->dst->sym->def != 0) {
                    ins->dst->sym->def = 0;
                    clearedDef = 1;
                }
                Tuple *tmp = Tuple::MakeTmpReg(ins->dst->type);
                Tuple::AppendDst(ins, tmp);
                if (tmp->sym->base->equivNext == 0)
                    tmp->sym->def = ins;
                else
                    SymSetSyDef(tmp->sym, ins);
                Tuple *odst = ins->dst;
                Tuple::UnlinkDst(ins, odst);
                tls_114e4 = 0;
                ins = OptExpr(ins);
                for (Tuple *s = ins->src; s; s = s->next)
                    s->ud_link = 0;
                Tuple::AppendDst(ins, odst);
                Tuple::RemoveDst(ins, ins->dst);
                odst->ud_link = ins;
                if (clearedDef)
                    ins->dst->sym->def = ins;
                tls_114e4 = 1;
            }
            SsaAddAllUses(ins);
        }
        if (tls_114cc[n].uses[i].slot == slot)
            i++;
    }
}
