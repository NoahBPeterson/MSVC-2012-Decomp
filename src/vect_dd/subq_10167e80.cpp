// Runtime-check subscript terms consist of an offset, a possible index and
// a single additional operand. The diagnostics distinguish the two terms.
#include "tuple.h"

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

static __forceinline bool IsIndex(Tuple *loop, Tuple *t)
{
    if (t == LoopIndex(loop))
        return true;
    if (!((1u << (t->kind & 31)) & 6) || t->sym->definition)
        return false;
    Tuple *def = t->prev;
    return def && def->prev && def->prev->kind == 0x1f &&
        LoopIndex(def->prev) == def && LoopIndex(loop) == def;
}

static __forceinline __int64 Offset(Term *term)
{
    Tuple *c = term->constant;
    return c ? (__int64)(((unsigned __int64)(unsigned)c->field_2c << 32) |
                          (unsigned)c->field_28) : 0;
}

// @ 0x10167e80 open 73% layout: second-term validation and diagnostic blocks are cold in the original and several repeated index tests fold here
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
