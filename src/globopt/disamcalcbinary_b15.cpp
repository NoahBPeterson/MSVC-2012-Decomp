// build: ltcg
// The difference of two operands inside a loop, folded as far as it goes, for the disambiguator.
#include <intrin.h>
#include "accessors.h"
#include "context.h"
struct tagLOOP;
struct tagSYM;
class Tuple;

enum TyBaseType { TY_ADDRESS = 6 };
enum TyFEAlign { TY_FEALIGN };
enum tagMEMPOOL { MEMPOOL_HEAP };

#include "symbol.h"

void LoptCalcClear();
void LoptChangeLeafType(Tuple *t, TupleType type);
int LurIsUnrenamableIV(Tuple *t, tagLOOP *loop);
void DisamRemoveConvert(Tuple *t);
Tuple *OptInstrExpr(Tuple *t);
unsigned long MapOpcode(unsigned long op);
void SymSetSyDef(tagSYM *sym, Tuple *t);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long tag, long offset);

// A stand-in for SduReplicatePureTree (0x1008cdc0, src/sdsu/savant_b140.cpp), not its code: the link has to see that
// neither address is kept, or `first` and `pass` get a stack slot each.
__declspec(noinline) Tuple *SduReplicatePureTree(tagSYM *sym, Tuple **head, Tuple **tail)
{
    Tuple *t = sym->def;
    *head = t;
    while (t->next)
        t = t->next;
    *tail = t;
    return t;
}
CHECKED_READ(next)
CHECKED_READ(sym)
CHECKED_READ(equiv)
CHECKED_READ(def)

// The assertion after the read keeps the byte in a register for the tests that follow.
static __forceinline unsigned char Read_kind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// Whether the leaf is a symbol or a register.
static __forceinline int HasSym(Tuple *t)
{
    int kinds = 1 << t->kind & 6;
    if (!kinds)
        return 0;
    return kinds;
}

static __forceinline tagSYM *SymOf(Tuple *t)
{
    tagSYM *sym = t->sym;
    _ReadWriteBarrier();
    return sym;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind;
}

// @ 0x1008b100 forced 0,1,2,3,21,22,23,24,25,27,28,37,45,38,44,4,11,5,10,12,13,14,15,16,18,19,20,17,6,7,8,9,39,40,42,43,46,41/26,29,30,31,32,33,34,35,36; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg _use$1 ecx; reg _instr$1 edx; reg _dst$1 eax; corder _last < _pass$1 < _where$1
Tuple *DisamCalcBinary(Tuple *a, Tuple *b, unsigned long op, tagLOOP *loop)
{
    LoptCalcClear();
    Tuple *where = tlsContext.calcList;
    TupleType type = a->type;
    Tuple *last = Tuple::Copy(a, MEMPOOL_HEAP);
    Tuple *right = Tuple::Copy(b, MEMPOOL_HEAP);
    LoptChangeLeafType(right, type);
    Tuple *dst = Tuple::MakeTmpBinary(0x52d, type, last, right, Tuple::InsertBefore, where)->dst;
    Tuple *head;
    {
        Tuple *first;
        SduReplicatePureTree(dst->sym, &first, &last);
        LoptCalcClear();
        head = first;
    }
    Tuple *next;
    for (Tuple *t = head; t; t = next) {
        next = t->next;
        Tuple::InsertBefore(where, t);
    }
    for (Tuple *t = head; t != last; t = t->next) {
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            if (Read_kind(leaf) == 2 && (!HasSym(leaf) || !leaf->sym->def) && LurIsUnrenamableIV(leaf, loop))
                leaf->operandFlags |= 0x100;
        }
        // The sources, then the destinations.
        int pass = 0;
        for (Tuple *leaf = t->src; leaf || (!pass++ && (leaf = t->dst) != 0); leaf = leaf->next) {
            if (leaf->kind == 7)
                Tuple::ChangeLeafType(leaf, type);
            else if ((leaf->type.bits & 0x1f000) != 0x5000)
                leaf->type.sizeAndBase = type.bits;
        }
        if ((t->type.bits & 0x1f000) != 0x5000)
            t->type.sizeAndBase = type.bits;
    }
    Tuple *result = where->prev;
    dst = result->dst;
    if (SymOf(dst)->equiv->field_10)
        SymSetSyDef(SymOf(dst), 0);
    else
        SymOf(dst)->def = 0;
    DisamRemoveConvert(tlsContext.calcBegin);
    OptInstrExpr(result);
    result = where->prev;
    if (result->opcode == 0x52d) {
        Tuple *src = result->src;
        if (src->kind == 7 && KindOf(Read_next(src)) == 3) {
            __int64 offset = Read_sym(Read_next(src))->offset;
            if (offset >= src->value) {
                offset -= src->value;
                if (offset == (int)offset) {
                    TupleType address(TY_ADDRESS, 0, TY_FEALIGN);
                    tagSYM *equiv = src->next->sym->equiv;
                    tagSYM *sym = SymMakeEquiv(equiv, address, 0, (long)offset);
                    Tuple::RemoveSrc(result, result->src);
                    result->opcode = MapOpcode(0x516);
                    result->src->sym = sym;
                }
            }
        }
    }
    for (Tuple *instr = tlsContext.calcBegin; instr; instr = instr->next) {
        if (instr->flags & 1) {
            for (Tuple *use = instr->src; use; use = use->next) {
                if (use->kind == 2)
                    use->operandFlags &= ~0x100;
            }
        }
    }
    return result;
}
