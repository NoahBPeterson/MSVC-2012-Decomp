// Constant folding of one expression tree (optimize.obj), and the wrapper that runs the optimizer on one instruction.
// The profile had OptConstFold compiled for speed and OptInstrExpr for size: the pragmas around OptConstFold give each
// function the original's choice. TupleType::Init's third argument is one nobody reads: the whole-program link passes
// whatever ecx holds. The file keeps the plain build all the same, because under `// build: ltcg` check.py cannot pair
// OptInstrExpr's jump table.
#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
#include <intrin.h>
#include "symbol.h"
#include "context.h"

enum TyBaseType { TY_BLOCK = 6 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

// The barrier keeps the caller's later reads of the link and of the kinds, as in the original.
static __forceinline unsigned char TupleKind(const Tuple *t)
{
    unsigned char k = t->kind;
    _ReadWriteBarrier();
    return k;
}

enum FPMOperation { FPM_OPERATION_UNKNOWN = 0 };

// The compiler's thread-local state, from offset 8 of the thread's block; the offsets below count from its start.

// The state reached through its address (docs/codegen.md, "Thread-local state").
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

extern TupleType g_103e8200;        // the type of a 32-bit offset
extern TupleType g_103e81f0;         // a TupleType word

enum {
    OPADD = 0x52c,
};

Tuple *__fastcall OptLiftSrc(Tuple *t, Tuple *parent);
Tuple *__fastcall OptApplyIntArith(Tuple *t, TupleType type, Tuple *a, Tuple *b);
Tuple *__fastcall OptApplyFloatArith(Tuple *t, TupleType type, Tuple *a, Tuple *b);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long, long offset);
Tuple *__fastcall OptExpr(Tuple *t);
void __fastcall OptEliminateFloatIntrinCvts(Tuple *t);
int __fastcall InDPStubProcessing();
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation operation);

// Operand kinds 1 and 2, a register or a variable, whose symbol has one defining tuple: a temporary of a tree.
#define OPT_IS_REG_OR_VAR(t) ((1 << (t)->kind) & ((1 << 1) | (1 << 2)))
#define OPT_IS_TREE_TEMP(t) (OPT_IS_REG_OR_VAR(t) && (t)->sym->definition)

// The operator classes. The whole-program link inlines them here.
__forceinline unsigned char Tuple::IsOpcodeCommutative(unsigned long op)
{
    switch (op) {
    case 0x52c: case 0x52e: case 0x531: case 0x532: case 0x533: case 0x53f: case 0x540:
        return true;
    default:
        return false;
    }
}

__forceinline unsigned char Tuple::IsOpcodeUnary(unsigned long op)
{
    switch (op) {
    case 0x50d: case 0x50f: case 0x510:
    case 0x512: case 0x513: case 0x514: case 0x515:
    case 0x516: case 0x517: case 0x518: case 0x519:
    case 0x51c: case 0x51d:
    case 0x524: case 0x525:
    case 0x528: case 0x547: case 0x550: case 0x58e:
        return true;
    default:
        return false;
    }
}

__forceinline unsigned char Tuple::IsOpcodeBinary(unsigned long op)
{
    switch (op) {
    case 0x52c: case 0x52d: case 0x52e:
    case 0x530: case 0x531: case 0x532: case 0x533: case 0x534:
    case 0x535: case 0x536: case 0x537: case 0x538:
    case 0x53d:
    case 0x53f: case 0x540: case 0x541: case 0x542: case 0x543: case 0x544:
        return true;
    default:
        return false;
    }
}

// The bits of `mask` a type's class has: kept in a local, as the original does not test it on the spot.
static __forceinline bool ClassMask(const TupleType &type, int mask)
{
    int bits = (1 << type.Base()) & mask;
    if (!bits)
        return false;
    return true;
}

#pragma optimize("t", on)
// @ 0x100aabd0 forced 0,1,2,3,15,13,18,19,20,21,22,23,34,26,27,10,11,42,12,14,24,25,6,7,8,9,37,38,39,5,4,40,41,28,29,30,31,32,33,35,36,65,43,44,47,48,49,50,51,52,45,46,53,54,55,16,17,59,62,56,57,58,60,61/63,64; lines docs/forced/100aabd0.txt
Tuple *__fastcall OptConstFold(Tuple *t, Tuple *parent)
{
    if (Tuple::IsOpcodeCommutative(t->opcode)) {
        if (ClassMask(t->type, 0x1e)) {
            // Integer and pointer types: every integer constant is folded into the first one.
            Tuple *addr = 0;
            Tuple *c = 0;
            Tuple *next;
            for (Tuple *s = t->src; s; s = next) {
                next = s->next;
                if (s->kind == 7) {
                    if (!c) {
                        c = s;
                        continue;
                    }
                    if (OptApplyIntArith(t, t->type, c, s)) {
                        Tuple::RemoveSrc(t, s);
                        State()->changed = 1;
                    }
                } else if (s->kind == 3 && t->opcode == OPADD)
                    addr = s;
            }
            // An address plus a constant becomes the address of the symbol at that offset.
            if (((unsigned char &)tlsContext.tls_f5b4) && addr && c && !(addr->sym->flags_a & 0x40)
                && addr->sym->offset + (long)c->value >= 0
                && ((addr->sym->type.bits & 0x1f000) == 0x6000 || (addr->sym->type.bits & 0x1f000) == 0x7000
                    || (long)c->value < (int)((unsigned short)addr->sym->type.bits & 0xfff) || tlsContext.optPass > 0)
                && Tuple::FixIval(c->value, g_103e8200) == Tuple::FixIval(c->value, c->type)) {
                tagSYM *sym = addr->sym;    // read before the block type is built, as in the original
                TupleType type(TY_BLOCK, 0);
                addr->sym = SymMakeEquiv(sym, type, 0, (long)c->value);
                Tuple::RemoveSrc(t, c);
            }
        } else if (t->type.Base() == 5) {
            // Floating point: the same, as long as each fold succeeds.
            Tuple *c = 0;
            Tuple *next;
            for (Tuple *s = t->src; s; s = next) {
                next = s->next;
                unsigned char kind = s->kind;   // a variable, so that `next` is read back after it, as in the original
                if (kind == 8) {
                    if (c) {
                        c = OptApplyFloatArith(t, t->type, c, s);
                        if (c) {
                            Tuple::RemoveSrc(t, s);
                            tlsContext.changed = 1;
                        }
                    } else
                        c = s;
                }
            }
        }
        if (!t->src->next)
            t = OptLiftSrc(t, parent);
    } else if (Tuple::IsOpcodeUnary(t->opcode)) {
        Tuple *s = t->src;
        if (s->kind == 7) {
            if (OptApplyIntArith(t, t->type, s, 0)) {
                t = OptLiftSrc(t, parent);
                tlsContext.changed = 1;
            }
        } else if (s->kind == 8) {
            if (OptApplyFloatArith(t, t->type, s, 0)) {
                t = OptLiftSrc(t, parent);
                tlsContext.changed = 1;
            }
        }
    } else if (Tuple::IsOpcodeBinary(t->opcode)) {
        Tuple *s = t->src;
        if (s->kind == 7 && TupleKind(s->next) == 7) {
            if (OptApplyIntArith(t, t->type, s, s->next)) {
                Tuple::RemoveSrc(t, t->src->next);
                t = OptLiftSrc(t, parent);
                tlsContext.changed = 1;
            }
        } else if (s->kind == 8 && TupleKind(s->next) == 8) {
            if (OptApplyFloatArith(t, t->type, s, s->next)) {
                Tuple::RemoveSrc(t, t->src->next);
                t = OptLiftSrc(t, parent);
                tlsContext.changed = 1;
            }
        }
    }
    return t;
}

#pragma optimize("", on)
// @ 0x10162470 forced 0,1,2,8,9,10,12,11,3,4,5/6,7
Tuple *__fastcall OptInstrExpr(Tuple *t)
{
    tlsContext.tls_f6fc = 0;
    if (((unsigned char &)tlsContext.tls_f5b4)) {
        switch (t->kind) {
        case 18:
            if (!tlsContext.managed && !InDPStubProcessing() && FPMOperationIsAllowed((FPMOperation)0x1f)
                && t->type.bits == g_103e81f0.bits)
                OptEliminateFloatIntrinCvts(t);
            // fall through
        case 12: case 13: case 14: case 16: case 20:
            if (t->dst && OPT_IS_TREE_TEMP(t->dst))
                break;
            // fall through
        case 15: case 17: case 19:
            t = OptExpr(t);
            break;
        }
    }
    return t;
}
