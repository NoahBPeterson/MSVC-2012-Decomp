// build: ltcg
// factor.obj: pulling a common factor out of the operands of a sum, a logical operation or a compare, and the merge
// that builds the factored node. The whole-program link is needed for Factoring's calls: the original drops
// FactXor's unread second argument, pushes ecx for FactIsCandidate's unread third one and counts on FactIsCandidate
// leaving ecx and edx, and MapOpcode ecx, alone; those callees have bodies below.
#include "tuple.h"
#include "context.h"

struct tagSYM;


enum {
    OPNOP = 0x4f6,                  // a no-op: the factoring looks through it to its operand
    OPNEG = 0x516,
    OPADD = 0x52c,
    OPMUL = 0x52e,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPOR = 0x532,
    OPXOR = 0x533,
    OPSHR = 0x537,
    OPCMP = 0x53d,
};

#define IS_LEAF(t) ((1 << (t)->kind) & 0xffe)   // kinds 1 to 11

struct tagMOD {
    char field_0[0x364];
    unsigned char vex;              // +0x364
};

extern const int Vex_Opcodes[];

Tuple *FactGetCommonFactor(Tuple *a, Tuple *b, unsigned long opcode);
Tuple *FactGetRem(Tuple *operand, Tuple *factor, unsigned long opcode, unsigned long wrapper);
int FactConst(Tuple *t, unsigned long opcode, unsigned long wrapper);
int FactVar(Tuple *t, unsigned long opcode, unsigned long wrapper);
int FactPullMaskUp(Tuple *expr, __int64 *mask);
void FactCanonSort(Tuple *t);
Tuple *OptConstFold(Tuple *t, Tuple *parent);
Tuple *OptPeeps(Tuple *t, Tuple *parent);
int OptShlToMul(Tuple *t);
int OptDistrib(Tuple **pt, unsigned long opcode, Tuple *parent);
__int64 OptAndMask(Tuple *t);
void SymSetSyDef(tagSYM *sym, Tuple *def);

// Whether an operand of t is an instruction with this opcode. The profile inlined FactIsCandidate at Factoring's two
// compare tests and nowhere else, so those two use its body by this name.
static __forceinline int HasCandidate(Tuple *t, unsigned long opcode)
{
    for (Tuple *e = t->src; e; e = e->next) {
        if (e->opcode_u32 == OPNOP)
            e = e->src;
        if (e->opcode_u32 == opcode)
            return 1;
    }
    return 0;
}

// The body of src/factor/candidate.cpp: it leaves ecx and edx alone and does not read its third argument.
__declspec(noinline) int FactIsCandidate(Tuple *t, unsigned long opcode, unsigned long flags)
{
    return HasCandidate(t, opcode);
}

// The body of src/tuple/builder_symbols.cpp: it leaves ecx alone.
__declspec(noinline) unsigned long MapOpcode(unsigned long opcode)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->module->vex && opcode - 1 <= 0x4f3)
        return Vex_Opcodes[opcode];
    return opcode;
}

// A stand-in for FactXor (0x100af650), which starts by pulling the masks of both operands up through their shifts
// and never reads its second argument.
__declspec(noinline) int FactXor(Tuple *expr, Tuple *parent)
{
    __int64 left, right;
    return FactPullMaskUp(expr->src, &left) + FactPullMaskUp(expr->src->next, &right);
}

// The operand after t, read again at each use.
static __forceinline Tuple *NextOf(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}

// Whether a condition code is a or b. The assumption about the copy keeps c2 from carrying the answer of one such
// question over to the next one, which the original asks again.
static __forceinline int IsEither(unsigned char code, unsigned char a, unsigned char b)
{
    __assume(code <= 0x7f);
    return code == a || code == b;
}

// Factors expr, a node of the tree OptPeeps works on (parent is the node above it, or 0), and returns the new node.
// A sum factors over products (shifts by a constant become products first), an and over ors, an or or a xor over
// ands, and the three of them over shifts by the same amount. In the second pass a compare whose condition is taken
// from parent or from the branch drops a common shift for a mask, (x >> k) == (y >> k) becoming
// (x & m) == (y & m), and for == or != turns (x & k) == (y & k) into ((x ^ y) & k) == 0.
// @ 0x100ae870 forced 0,1,2,3,63,64,4,5,6,7,9,10,11,12,14,15,18,21,22,23,25,26,34,35,36,37,38,39,55,60,56,59,61,47,48,19,20,50,51,53,54,52,49,62,40,41,43,45,46,8,42~,17,29,31,33,44~,57,58,28,32,13,24,16,27/30; prio _parent$1 first; reg _parent$1 ebx; reg _compare$1 edx; reg _operand$1 ecx; reg t610 esi; reg s743 ecx
Tuple *Factoring(Tuple *expr, Tuple *parent)
{
    // This test before the switch gives the original's ja, je and early return for the opcodes below OPAND.
    unsigned long op = expr->opcode_u32;
    if (op != OPADD && op <= OPAND && op != OPAND) return expr;
    switch (op) {
    case OPADD:
        for (Tuple *s = expr->src; s; s = s->next)
            if (s->opcode_u32 == OPSHL && OptShlToMul(s))
                FactCanonSort(s);
        if (FactVar(expr, OPMUL, OPNEG))
            return OptPeeps(expr, parent);
        if (FactXor(expr, parent))
            return OptPeeps(expr, parent);
        break;
    case OPAND:
        if (FactVar(expr, OPOR, OPNOP)
            || FactIsCandidate(expr, OPSHL, OPNOP) && FactVar(expr, OPSHL, OPNOP)
            || FactIsCandidate(expr, OPSHR, OPNOP) && FactVar(expr, OPSHR, OPNOP))
            return OptPeeps(expr, parent);
        break;
    case OPOR:
    case OPXOR:
        if (FactVar(expr, OPAND, OPNOP)
            || FactIsCandidate(expr, OPSHL, OPNOP) && FactVar(expr, OPSHL, OPNOP)
            || FactIsCandidate(expr, OPSHR, OPNOP) && FactVar(expr, OPSHR, OPNOP)
            || tlsContext.optPass == 2 && FactXor(expr, parent))
            return OptPeeps(expr, parent);
        break;
    case OPCMP: {
        if (tlsContext.optPass != 2)
            break;
        unsigned char cc = parent ? parent->align : tlsContext.statement->condition & 0x1f;
        // A left shift keeps the order of signed values only for == and != (condition codes 1 and 2).
        if (HasCandidate(expr, OPSHR) && FactConst(expr, OPSHR, OPNOP)
            || ((expr->type.bits & 0x1f000) != 0x1000 || IsEither(cc, 2, 1))
               && HasCandidate(expr, OPSHL) && FactConst(expr, OPSHL, OPNOP)) {
            // expr's operand is now (x cmp y) shift k: expr takes x and y back, and the shift, made an and with
            // the mask of the bits it keeps, takes expr's place and is distributed over its operands.
            if (expr->src->next) {
                Tuple::Free(NextOf(expr->src));
                expr->src->next = 0;
            }
            Tuple *shift = expr->src;
            Tuple *compare = shift->src;        // the merged compare
            Tuple *t = compare;                 // the same; then the node returned
            expr->src = compare->src;
            compare->src = 0;
            if (parent) {
                Tuple::InsertAfterLeaf(parent, expr, shift);
                Tuple::UnlinkSrc(parent, expr);
                compare = *(Tuple *volatile *)&t;   // the original reads its slot again on this path only
            }
            Tuple::ReplaceSrc(shift, compare, expr);
            __int64 mask = Tuple::FixIval(OptAndMask(shift), shift->type);
            Tuple *operand = shift->src;
            t = shift;
            operand->next->ival = mask;
            shift->src->next->type = shift->type;
            shift->opcode_u32 = MapOpcode(OPAND);
            OptDistrib(&t, OPCMP, parent);
            expr = t;
            break;
        }
        if (IsEither(cc, 1, 2) && expr->src->opcode_u32 == OPAND && expr->src->next->opcode_u32 == OPAND
            && FactConst(expr, OPAND, OPNOP)) {
            // expr's operand is now k & (x cmp y): the inner compare becomes x ^ y, and expr compares with 0.
            Tuple::AppendSrc(expr, Tuple::MakeIntConst(expr->type, 0));
            Tuple *x = expr->src->src->next;
            x->opcode_u32 = MapOpcode(OPXOR);
            Tuple::ReplaceDst(x, x->dst, Tuple::MakeTmpReg(x->type));
            SymSetSyDef(x->dst->sym, x);
        }
        break;
    }
    }
    return expr;
}
