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

static __forceinline int hasSymbol(Tuple *t)
{
    unsigned char kind = t->kind;
    int mask = (1 << kind) & 6;
    return mask;
}

static __forceinline Tuple *definitionOf(tagSYM *sym) { __assume(sym != 0); return sym->definition; }

static __forceinline bool isDefined(Tuple *t)
{
    __assume(t != 0);
    int mask = 6 & (1 << t->kind);
    if (mask && definitionOf(t->sym))
        return true;
    return false;
}

static __forceinline unsigned char kindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }
static __forceinline Tuple *linkOf(Tuple *t) { __assume(t != 0); return t->prev; }
static __forceinline Tuple *inductionOf(LoopInfo *info) { __assume(info != 0); return info->index; }
static __forceinline Tuple *indexOf(Term *term) { __assume(term != 0); return term->index; }

// Macros, so each test reads the term's index and the links again.
#define LOOP_INDEX(loop) inductionOf((LoopInfo *)(loop)->field_3c)
#define IS_LOOP_VARIABLE(t) \
    (hasSymbol(t) && !isDefined(t) && linkOf(t) && linkOf(linkOf(t)) && kindOf(linkOf(linkOf(t))) == 0x1f && \
     linkOf(t) == LOOP_INDEX(linkOf(linkOf(t))))
#define IS_INDEX(loop, t) \
    ((t) == LOOP_INDEX(loop) || (IS_LOOP_VARIABLE(t) && LOOP_INDEX(loop) == linkOf(t)))

static __forceinline __int64 Offset(Term *term)
{
    Tuple *c = term->constant;
    return c ? *(__int64 *)&c->field_28 : 0;
}

// @ 0x10167e80 forced 0,1,2,3,4,11,13,14,19,24,25,26,27,28,29,30,31,32,33,34,36,37,38,39,40,41,42,43,44,45,46,50,78,81,12,35,80,79,47,48/5,6,7,8,9,10,15,16,17,18,20,21,22,23,49,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77; prio s1719 first; prio s1748 first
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
    Tuple *first = a->operand;
    char firstLevel = a->operandLevel;
    *operand = first;
    *level = firstLevel;
    if (b) {
        // The second term supplies the operand and level even if that operand is null.
        if (first && b->operand)
            return Report(owner, TwoOperands);
        *operand = b->operand;
        *level = b->operandLevel;
    }

    Tuple *index = 0;
    if (indexOf(a) && IS_INDEX(owner, indexOf(a))) {
        if (a->indexLevel)
            return Report(owner, FirstIndexLevel);
        index = indexOf(a);
    }
    if (indexOf(a) && !IS_INDEX(owner, indexOf(a))) {
        if (*operand)
            return Report(owner, ExtraFirstIndex);
        *operand = indexOf(a);
        *level = a->indexLevel;
    }
    if (b) {
        if (indexOf(b) && IS_INDEX(owner, indexOf(b))) {
            if (b->indexLevel)
                return Report(owner, SecondIndexLevel);
            if (index)
                return Report(owner, TwoIndices);
        }
        if (indexOf(b) && !IS_INDEX(owner, indexOf(b))) {
            if (*operand)
                return Report(owner, ExtraSecondIndex);
            char indexLevel = b->indexLevel;
            *operand = indexOf(b);
            *level = indexLevel;
        }
    }
    return true;
}
