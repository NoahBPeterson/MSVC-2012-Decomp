// Runtime-check subscript terms consist of an offset, a possible index and
// a single additional operand. The diagnostics distinguish the two terms.
#include "tuple.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM {
    char pad_0[0x18];
    Tuple *definition;
};

struct Term {
    Term *next;
    Tuple *index, *constant, *operand;
    int field_10, field_14;
    unsigned char field_18;
    char operandLevel, indexLevel;
    unsigned char field_1b;
};

struct Subscript {
    Subscript *next;
    Term *term;
};
struct LoopInfo {
    char pad_0[0x20];
    Tuple *index;
};

enum LUR_ANALYSIS_RESULT {
    TwoOperands = 0x60, ExtraFirstIndex, ExtraSecondIndex,
    InvalidFirst = 0x66, InvalidSecond, FirstIndexLevel, SecondIndexLevel, TwoIndices
};
class VectorizerDiagnosticManager {
public:
    void QueueVectorizationDiagnostic(Tuple *, LUR_ANALYSIS_RESULT);
};
extern __declspec(thread) VectorizerDiagnosticManager *tls_f5b0;

class DataDependence {
    static bool DD_RuntimeChecksParseSubscript(Tuple *, Subscript *, int *, Tuple **, char *);
};

static __forceinline bool Report(Tuple *owner, LUR_ANALYSIS_RESULT code)
{
    tls_f5b0->QueueVectorizationDiagnostic(owner, code);
    return false;
}

static __forceinline bool Clean(Term *t)
{
    return !t->field_18 && !t->field_14 && !t->field_10 && !t->field_1b;
}

static __forceinline Tuple *LoopIndex(Tuple *loop)
{
    return ((LoopInfo *)loop->field_3c)->index;
}

static __forceinline int hasSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    return mask;
}

static __forceinline Tuple *definitionOf(tagSYM *sym) { __assume(sym != 0); return sym->definition; }

static __forceinline bool isDefined(Tuple *t)
{
    unsigned char kind = t->kind;
    int mask = 6 & (1 << kind);
    if (mask && definitionOf(t->sym))
        return true;
    return false;
}

// The original loads the links again for each test, and the kind before it compares.
static __forceinline Tuple *linkOf(Tuple *t) { __assume(t != 0); return t->prev; }
static __forceinline unsigned char kindOf(Tuple *t) { unsigned char kind = t->kind; _ReadWriteBarrier(); return kind; }

static __forceinline bool isLoopVariable(Tuple *t)
{
    if (isDefined(t))
        return false;
    if (!linkOf(t))
        return false;
    _ReadWriteBarrier();
    if (!linkOf(linkOf(t)))
        return false;
    if (kindOf(linkOf(linkOf(t))) != 0x1f)
        return false;
    if (linkOf(t) != LoopIndex(linkOf(linkOf(t))))
        return false;
    return true;
}

static __forceinline bool IsIndex(Tuple *loop, Tuple *t)
{
    if (t == LoopIndex(loop))
        return true;
    if (hasSymbol(t) && isLoopVariable(t) && LoopIndex(loop) == linkOf(t))
        return true;
    return false;
}

static __forceinline __int64 Offset(Term *term)
{
    Tuple *c = term->constant;
    return c ? *(__int64 *)&c->field_28 : 0;
}

// @ 0x10167e80 open 96% regalloc: with the terms, their indexes and the loop record in locals and their registers forced, what is left is a copy of the link (mov eax, ecx) before the first two comparisons with the loop index, and the block order
bool DataDependence::DD_RuntimeChecksParseSubscript(
    Tuple *owner, Subscript *sub, int *offset, Tuple **operand, char *level)
{
    Term *a = sub->term;
    if (!Clean(a))
        return Report(owner, InvalidFirst);
    Term *b = a->next;
    if (b && (!Clean(b) || b->next))
        return Report(owner, InvalidSecond);
    *offset = (int)Offset(a);
    if (b)
        *offset += (int)Offset(b);
    *operand = a->operand;
    *level = a->operandLevel;
    if (b) {
        // The second term supplies the operand and level even if that operand is null.
        if (*operand && b->operand)
            return Report(owner, TwoOperands);
        *operand = b->operand;
        *level = b->operandLevel;
    }

    Tuple *index = 0;
    if (a->index && IsIndex(owner, a->index)) {
        if (a->indexLevel)
            return Report(owner, FirstIndexLevel);
        index = a->index;
    }
    if (a->index && !IsIndex(owner, a->index)) {
        if (*operand)
            return Report(owner, ExtraFirstIndex);
        *operand = a->index;
        *level = a->indexLevel;
    }
    if (b) {
        if (b->index && IsIndex(owner, b->index)) {
            if (b->indexLevel)
                return Report(owner, SecondIndexLevel);
            if (index)
                return Report(owner, TwoIndices);
        }
        if (b->index && !IsIndex(owner, b->index)) {
            if (*operand)
                return Report(owner, ExtraSecondIndex);
            *operand = b->index;
            *level = b->indexLevel;
        }
    }
    return true;
}
