// Factoring (factor.obj): a factor that the operands of a sum share, a variable (FactVar) or a constant (FactConst),
// is pulled out. `opcode` is the operation whose factor is looked for (OPMUL in a sum, OPAND in an OR), `wrapper` the
// unary operation an operand may stand under (OPNEG in a sum, else OPNOP).
#include "tuple.h"
#include "sym.h"

enum {
    OPSHL = 0x530,                  // the factor of a shift is its second operand (FactGetFactor)
    OPAND = 0x531,
    OPOR = 0x532,
    OPSHR = 0x537,
};
enum { KIND_INT_CONST = 7 };
enum tagMEMPOOL { MEMPOOL_8 = 8 };                  // the pool FactHashAdd takes its records from
extern __declspec(thread) unsigned long tls_dc40;   // the opcode whose factor is pulled out
extern __declspec(thread) unsigned long tls_dc44;   // the unary wrapper an operand may stand under
extern __declspec(thread) int tls_f6ec;             // a rewrite changed the tree
extern __declspec(thread) int tls_f6f4;             // the OptFuncExpr pass (1 or 2) while it runs, else 0

Tuple *FactGetFactor(Tuple *expr);
void FactCanonSort(Tuple *expr);
void FactHashInit();
void FactUseCounts(Tuple *expr, unsigned long opcode, unsigned long wrapper);
void FactVarSort(Tuple *expr, unsigned long opcode, unsigned long wrapper);
void FactConstSort(Tuple *expr, unsigned long opcode, unsigned long wrapper);
void FactMergeFact(Tuple *expr, Tuple *a, Tuple *b, unsigned long opcode, unsigned long wrapper);
int FactIsConstFactor(Tuple *expr, Tuple *a, Tuple *b, unsigned long opcode);

int SduTreeQuerySideEffect(Tuple *t);

// The memory pools, as the inlined freemem sees them.
struct pool {
    pool *next;
    unsigned size;
};
struct pool_header {
    pool *first;
    unsigned field_4, field_8, field_c, field_10;
};
class MEMALLO {
public:
    static void FreePoolList(pool *first, pool *last);
};
struct ThreadPools {
    char field_0[8];
    pool_header pools[47];          // 0x008
    char field_3b4[0x9c];
    unsigned field_450[47], field_50c[47], field_5c8[47];
};
extern __declspec(thread) ThreadPools tls_0;
extern "C" __declspec(dllimport) void __cdecl free(void *);

// Kinds 1 and 2 are symbol leaves, 7 and 8 constants.
static __forceinline unsigned IsConst(Tuple *t)
{
    unsigned leaf = (1 << t->kind) & 0x180;
    __assume(leaf <= 0x180);
    return leaf;
}
static __forceinline unsigned IsSymbol(Tuple *t)
{
    unsigned leaf = (1 << t->kind) & 6;
    __assume(leaf <= 6);
    return leaf;
}

int FactConst(Tuple *expr, unsigned long opcode, unsigned long wrapper);

// Sorts the operands by how often their factors occur when there is anything to sort (more than two operands, or one
// that is itself a product), then merges each following operand whose factor is the first one's, until one is not:
// x*a + x*b becomes x*(a + b). A constant factor is left to FactConst, except in pass 2; a factor that is a temporary
// of a tree, or has a side effect, stops the merging. Returns 1 when something was merged, else what FactConst returns.
// The bodies of FactGetFactor (three of its five calls), OptAreEqualTrees and freemem are written out where the
// profile inlined them. The first temporary test calls Tuple's accessors, the second one has them inlined.
// @ 0x100aec40 forced 0,1,2,3,51,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,63,64,65,66,67,39,40,28,29,30,31,32,60,27,34,35,36,37,38,61,42,43,44,45,46,62,50,25,47,48,49,26,33,41,52,53,54,55,56,57,68,69,70,58,59,71; counts entry=100000 fill L12#1=1/9 L12#2=1/9 L12#3=1/9 L12#4=9/1 L12#5=1/1 L12#6=9/1 L12#7=1/1 L21#1=9/1 L24#1=9/1 L26#1=1/9 L26#2=9/1 L31#1=9/1 L35#1=1/9 L35#2=1/9 L37#1=1/9 L42#1=1/99 L42#2=99/1 L42#3=1/1 L42#4=1/1 L49#1=1/1 L49#2=9/1 L53#1=9/1 L56#1=9/1 L58#1=1/9 L58#2=9/1 L63#1=9/1 L67#1=9/1 L67#2=9/1 L72#1=9/1 L75#1=9/1 L77#1=1/9 L77#2=9/1 L82#1=9/1 L87#1=9/1 L87#2=9/1 L99#1=9/1 L101#1=9/1 L102#1=1/9 L110#1=1/9 L119#1=9/1; speed off; cse L31#5 off; cse L82#1 off; cse L26#5 off; cse L63#1 off; cse L26#10 off; cse L58#1 off; cse L58#2 off; cse L75#1 off; cse L77#1 off; cse L77#2 off; prio blocks$1 last; copyprop L20 off; copyprop L22 off; copyprop L99#1 off; cse L72#1 off; frame align pad; conv ?FreePoolList@MEMALLO@@SIXPAUpool@@0@Z dead=1; cse L12#10 off; cse L12#12 off; cse L12#13 off; order 0 12 < 3; order 15 4 < 2
int FactVar(Tuple *expr, unsigned long opcode, unsigned long wrapper)
{
    int changed = 0;
    tls_dc44 = wrapper;
    tls_dc40 = opcode;
    Tuple *a = expr->src;
    if (a->next->next
        || a->opcode == opcode
        || a->next->opcode == opcode
        || (a->opcode == wrapper
            && a->src->opcode == opcode)
        || (a->next->opcode == wrapper
            && a->next->src->opcode == opcode)) {
        FactCanonSort(expr);
        FactHashInit();
        FactUseCounts(expr, opcode, wrapper);
        FactVarSort(expr, opcode, wrapper);
    }
    Tuple *first = expr->src;
    Tuple *factor = first;                // FactGetFactor(first)
    unsigned long factorOp = factor->opcode;
    if (factorOp == tls_dc44)
        factor = factor->src;
    factorOp = factor->opcode;
    if (factorOp == tls_dc40) {
        if (tls_dc40 == OPSHR
            || tls_dc40 == OPSHL)
            factor = factor->src->next;
        else
            factor = factor->src;
        factorOp = factor->opcode;
        if (factorOp == tls_dc44)
            factor = factor->src;
    }
    if (tls_f6f4 == 2
        || !IsConst(factor)) {
        Tuple *next;
        for (Tuple *cur = first->next; cur; cur = next) {
            next = cur->next;
            if ((opcode == OPSHL
                 || opcode == OPSHR)
                && (expr->src->opcode != opcode
                    || cur->opcode != opcode))
                break;
            Tuple *head = expr->src;
            Tuple *headFactor = FactGetFactor(head);
            unsigned leaf = (1 << headFactor->get_kind()) & 6;
            __assume(leaf <= 6);
            if (leaf
                && headFactor->get_sym()->sdsu.definition)
                break;
            Tuple *curFactor = cur;          // FactGetFactor(cur)
            unsigned long curOp = cur->opcode;
            if (curOp == tls_dc44)
                curFactor = curFactor->src;
            unsigned long curFactorOp = curFactor->opcode;
            if (curFactorOp == tls_dc40) {
                if (tls_dc40 == OPSHL
                    || tls_dc40 == OPSHR)
                    curFactor = curFactor->src->next;
                else
                    curFactor = curFactor->src;
                curFactorOp = curFactor->opcode;
                if (curFactorOp == tls_dc44)
                    curFactor = curFactor->src;
            }
            if (IsSymbol(curFactor)
                && curFactor->sym->sdsu.definition)
                break;
            // OptAreEqualTrees
            // its second operand: FactGetFactor(cur) again
            Tuple *right = cur;
            if (curOp == tls_dc44)
                right = right->src;
            unsigned long rightOp = right->opcode;
            if (rightOp == tls_dc40) {
                if (tls_dc40 == OPSHL
                    || tls_dc40 == OPSHR)
                    right = right->src->next;
                else
                    right = right->src;
                rightOp = right->opcode;
                if (rightOp == tls_dc44)
                    right = right->src;
            }
            Tuple *left = FactGetFactor(head);
            if (Tuple::CmpInstrs(left, right)
                || SduTreeQuerySideEffect(left))
                break;
            tls_f6ec = changed = 1;
            FactMergeFact(expr, expr->src, cur, opcode, wrapper);
        }
    }

    // freemem(MEMPOOL_8)
    pool *blocks = tls_0.pools[MEMPOOL_8].first;
    pool *prev = 0;
    pool *following;
    pool *p = blocks;
    for (; p; p = following) {
        following = p->next;
        if (p->size > 0xff8) {
            if (prev)
                prev->next = following;
            else
                blocks = following;
            free(p);
        } else
            prev = p;
    }
    if (prev)
        MEMALLO::FreePoolList(blocks, prev);
    pool_header *header = &tls_0.pools[MEMPOOL_8];
    header->first = 0;
    header->field_4 = header->field_8 = 0;
    header->field_c = header->field_10 = 0;
    tls_0.field_450[MEMPOOL_8] = 0;
    tls_0.field_50c[MEMPOOL_8] = 0;
    tls_0.field_5c8[MEMPOOL_8] = 0;
    if (changed)
        return 1;
    return FactConst(expr, opcode, wrapper);
}

// When at least two operands have an integer constant factor (an operand under `opcode` counts when one of its
// operands is a constant; for a shift, its count), sorts the operands and merges the first pair of operands with
// constant factors that FactIsConstFactor accepts. In an OR, an operand that is itself the constant ends the search
// for the constant of OPAND products.
// @ 0x100af4d0 forced 0,16,17,1,3,4,14,15,35,36,13,5,6,7,10,11,8,9,2,18,19,20,23,30,24,25,28,33,34,31,32,29,12~,21,22,26,27~; order 0 14 < 16 < 5 < 15; reg a edi
int FactConst(Tuple *expr, unsigned long opcode, unsigned long wrapper)
{
    int changed = 0;
    int count = 0;
    tls_dc44 = wrapper;
    tls_dc40 = opcode;
    for (Tuple *src = expr->src; src; src = src->next) {
        Tuple *e = src;
        if (e->opcode == wrapper)
            e = e->src;
        if (e->kind == KIND_INT_CONST) {
            count++;
        } else if (e->opcode == opcode) {
            if (opcode == OPSHR || opcode == OPSHL) {
                if (e->src->next->kind == KIND_INT_CONST)
                    count++;
            } else {
                for (Tuple *x = e->src; x; x = x->next) {
                    if (x->kind == KIND_INT_CONST) {
                        count++;
                        break;
                    }
                }
            }
        }
        if (count >= 2)
            break;
    }
    if (count < 2)
        return 0;
    FactCanonSort(expr);
    FactConstSort(expr, opcode, wrapper);
    for (Tuple *a = expr->src; a; a = a->next) {
        Tuple *fa = FactGetFactor(a);
        if (fa->kind != KIND_INT_CONST)
            break;
        if (expr->opcode == OPOR && fa == a && opcode == OPAND)
            break;
        for (Tuple *b = a->next; b; b = b->next) {
            Tuple *fb = FactGetFactor(b);
            if (fb->kind != KIND_INT_CONST)
                break;
            if (expr->opcode == OPOR && fb == b && opcode == OPAND)
                break;
            if (FactIsConstFactor(expr, a, b, opcode)) {
                tls_f6ec = changed = 1;
                FactMergeFact(expr, a, b, opcode, wrapper);
                break;
            }
        }
        if (changed)
            break;
    }
    return changed;
}
