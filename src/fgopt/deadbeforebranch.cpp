// build: ltcg
// Delete dead producers before a branch. The SSA and register paths use different use lists.
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    int field_18;
};

struct SsaUse {
    unsigned count;
    unsigned field_4, field_8;
};
struct BranchState {
    char field_0[0xdd28];
    int field_dd28;
    char field_dd2c[0x114cc - 0xdd2c];
    SsaUse *uses;
    char field_114d0[0x123f4 - 0x114d0];
    int field_123f4;
};
__declspec(thread) BranchState tls_0;
extern const TupleType g_103e7364;
void MdmRemoveJumpTableCode(Tuple *);
Tuple *SduRemoveNoEffectDef(Tuple *);
void WvmDeleteExpression(Tuple *, unsigned long);
Tuple *PpSsaFindDef(Tuple *, Tuple **);
int MscIsTupCopy(Tuple *, int);

// The linker can discard Remove's unused second argument with the body visible.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// FindReg leaves the register operand in edx for the next iteration.
__declspec(noinline) Tuple *Tuple::FindReg(Tuple *list, tagSYM *reg)
{
    for (; list; list = list->next)
        if (list->kind == KIND_REG && list->reg == reg)
            break;
    return list;
}

static __forceinline void removeCopy(Tuple *operand)
{
    Tuple *value;
    Tuple *def = PpSsaFindDef(operand, &value);
    if (def && MscIsTupCopy(def, 0) && tls_0.uses[(unsigned)value->field_14 >> 2].count == 1)
        Tuple::Remove(def, 0);
}

static __forceinline bool isRegisterOrSymbol(Tuple *t)
{
    return ((1u << t->kind) & 6) != 0;
}

// The original widens the answer to an int before it tests it.
static __forceinline int sameType(const TupleType &a, const TupleType &b)
{
    int same = TupleType::EquivType(a, b);
    __assume(same < 256);
    return same;
}

// @ 0x10184900 forced 0,2,4,5,6,7,8,18,19,20,29,30,12,13,14,3,9,21,24,25,26,37,38,46,1,22/15,16,17,27,28,31,32,44,45,33,34,35,41,42,43,50,52,53,59,51~,60,61,36,39,40,54,55,56,47,48,49,57,58,10,11,23; frame align pad; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1; speed off; reg t511 ecx; reg _dst$1 ecx; cjoin _value$3471 _operand$1$3499; cjoin _value$3478 _operand$1$3499; counts entry=1000 bi@69.0=0:0:0 fill
void __fastcall FgRemoveDeadCodeBeforeBranch(Tuple *branch)
{
    if (branch->kind == 0x13)
        MdmRemoveJumpTableCode(branch);

    Tuple *prev = Tuple::FindPrevInstr(branch);
    if (!prev)
        return;

    if (tls_0.field_dd28) {
        if (prev->opcode == 0x577 && (prev->flags & 0x10)) {
            Tuple *operand = prev->src;
            tagSYM *symbol;
            if (operand && (symbol = operand->reg) != 0) {
                Tuple *def = prev->prev;
                for (; def; def = def->prev) {
                    operand = Tuple::FindReg(def->dst, symbol);
                    if (operand)
                        break;
                }
                if (symbol->kind == 1) {
                    operand->sym = symbol;
                    Tuple::Remove(prev, 0);
                } else if (symbol->kind != 2 && !Tuple::QuerySideEffectHelper(def, 1)) {
                    Tuple *dst = def->dst;
                    while (dst && dst->kind == KIND_REG)
                        dst = dst->next;
                    // Spelled so that c2 does not see that the loop's exit already decides it: the original tests twice.
                    if ((unsigned)dst <= 0) {
                        Tuple::RemoveDst(def, operand);
                        Tuple::Remove(prev, 0);
                    }
                }
            }
        }

        for (Tuple *src = branch->src; src; ) {
            Tuple *next = src->next;
            if (isRegisterOrSymbol(src) && src->sym->field_18) {
                SduRemoveNoEffectDef(src);
                // The helper can replace the operand kind and its flags.
                if (!isRegisterOrSymbol(src) || !(src->operandFlags & 0x80))
                    Tuple::RemoveSrc(branch, src);
            }
            src = next;
        }
        return;
    }

    if (branch->kind == 0x13) {
        if (tls_0.field_123f4)
            WvmDeleteExpression(branch->prev, 0x66e);
        return;
    }
    if (tls_0.field_123f4) {
        WvmDeleteExpression(branch->prev, branch->opcode);
        return;
    }

    tagSYM *reg = branch->src->next->reg;
    Tuple *dst = Tuple::FindDstRegInterf(prev, reg);
    if (!dst || prev->dst->next)
        return;
    if (!sameType(dst->type, g_103e7364))
        return;
    if (prev->opcode == 0x12) {
        removeCopy(prev->src);
        removeCopy(prev->src->next);
    }
    Tuple::Remove(prev, 0);
}
