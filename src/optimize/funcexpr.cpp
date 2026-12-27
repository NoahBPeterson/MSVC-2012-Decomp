// build: /O2
// The per-function driver of the expression optimizer: clears the operand marks of the whole function, then hands
// every expression root to OptExpr, once in pass 1 (Vectorize_Finish) and once in pass 2 (dop2_PreLowerGlobalOpts).
#include <intrin.h>
#include "tuple.h"
#include "sym.h"

// Views of the function and its flow graph with the fields read here.
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                  // +0x1c: the block's first tuple
    Tuple *last;                    // +0x20: its last tuple
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    void *symbol;
    int field_4;
    tagFLOWGRAPH *graph;            // +0x08
    char field_c[0x3c];
    int baseLine;                   // +0x48: added to a tuple's line to give the source line
};

enum {
    OPARG = 0x50d,                  // an argument of a call or intrinsic
    OPPAREN = 0x517,                // a parenthesis kept for floating-point rounding
};

enum FPMOperation { FPM_OPERATION_UNKNOWN = 0 };

extern __declspec(thread) int tls_f6f4;            // the OptFuncExpr pass (1 or 2) while it runs, else 0
extern __declspec(thread) unsigned char tls_f6fc;  // cleared before each expression
extern __declspec(thread) unsigned char tls_f5b4;  // set by Vectorize_Finish: expressions may be optimised
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_dcbc;            // the current tuple's line
extern __declspec(thread) int tls_dcb0;            // the current source line
extern TupleType g_103e81f0;                        // a TupleType word

Tuple *__fastcall OptExpr(Tuple *t);
Tuple *__fastcall OptInstrExpr(Tuple *t);
void __fastcall SduRemoveTuple(Tuple *t);
void __fastcall OptEliminateFloatIntrinCvts(Tuple *t);
int __fastcall InDPStubProcessing();
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation operation);

// Operand kinds 1 and 2, a register or a variable, whose symbol has one defining tuple: a temporary of a tree.
#define OPT_IS_REG_OR_VAR(t) ((1 << (t)->kind) & ((1 << 1) | (1 << 2)))
// The bit of a tuple's kind in a set of kinds. The local keeps the original's `and` where a plain test gives `test`.
static __forceinline int KindMask(const Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

#define OPT_IS_TREE_TEMP2(t) (KindMask(t, 6) && (t)->sym->sdsu.definition)
#define OPT_IS_TREE_TEMP(t) (OPT_IS_REG_OR_VAR(t) && (t)->sym->sdsu.definition)

// @ 0x100a74b0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,19,20,22,18,21,23,24,31,32,25,26,27,28,29,30/33,34; counts entry=10 fill L3#1=1/100 L15#1=1/100 L20#1=1000/1 L40#1=9/10 @23=1 @24=9 L40#3=10/9 @3=0 @4=1 L8#3=1/10 vflags@1=2 v@1=2:3000,12:10,14:10; frame align pad; prio t437 first; reg t446 eax; reg t457 ecx; reg t445 ecx
void __fastcall OptFuncExpr(tagFUNC *func, int pass)
{
    tls_f6f4 = pass;
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        t->field_14 = 0;
        if (t->flags & TUPLE_IS_INSTR) {
            // One walk over both operand lists: the sources, then (the first time the list runs out) the destinations.
            int i = 0;
            for (Tuple *opnd = t->src; opnd || (!i++ && (opnd = t->dst)); opnd = opnd->next)
                opnd->field_14 = 0;
        }
    }

    Tuple *last = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->marker->next; t != last; t = next) {
        next = t->next;
        tls_dcbc = t->line;
        if (t->line)
            tls_dcb0 = t->line + func->baseLine;
        if (t->opcode == OPPAREN) {
            Tuple *use;
            use = Tuple::FindUseSym(t, t->dst->sym, &use);
            if (!OPT_IS_TREE_TEMP2(t->dst) || !OPT_IS_TREE_TEMP2(t->src) || use->opcode == OPARG) {
                OptInstrExpr(t);
                SduRemoveTuple(t);
                continue;
            }
        }
        tls_f6fc = 0;
        _ReadWriteBarrier();            // the original stores the flag before it reads the next one
        if (!tls_f5b4)
            continue;
        switch (t->kind) {
        case 18:
            if (!tls_123f4 && !InDPStubProcessing() && FPMOperationIsAllowed((FPMOperation)0x1f)
                && t->type.bits == g_103e81f0.bits)
                OptEliminateFloatIntrinCvts(t);
            // fall through
        case 12: case 13: case 14: case 16: case 20:
            if (t->dst && OPT_IS_TREE_TEMP(t->dst))
                break;
            // fall through
        case 15: case 17: case 19:
            OptExpr(t);
            break;
        case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 31:
            break;
        default:
            __assume(0);
        }
    }
    tls_f6f4 = 0;
}
