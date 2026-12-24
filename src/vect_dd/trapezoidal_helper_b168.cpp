// vect_dd.obj: the trapezoidal analysis of one bound of a do-loop.
#include "tuple.h"

enum { DEPENDENCE_POOL = 0x21 };
enum { KIND_SYMBOL = 2, KIND_CONST = 7, KIND_BRANCH_1F = 0x1f };
enum { OPCODE_ADD = 0x52c, OPCODE_SUB = 0x52d };

char *getmem(unsigned pool, unsigned size);

struct SymClass { int field_0; void *field_4; };
struct tagSYM {
    int field_0;
    SymClass *field_4;                              // 0x04
    unsigned char storage;                          // 0x08
    char field_9[3];
    int field_c;                                    // 0x0c
    char field_10[8];
    Tuple *definition;                              // 0x18
};

// bound = iv * factor + addend
struct Coefficient {
    Coefficient *next;
    Tuple *iv;                                      // 0x04
    Tuple *addend;                                  // 0x08
    Tuple *symbol;                                  // 0x0c
    int field_10;
    int field_14;
    unsigned char field_18;
    signed char sign;                               // 0x19
    unsigned char field_1a;                         // 0x1a
    unsigned char field_1b;
};

struct DoLoopInfo {
    char field_0[0x20];
    Tuple *iv;                                      // 0x20
};

class DataDependence {
    static unsigned char DD_TrapezoidalAnalysisBuildCoefficients(Tuple *, unsigned char, Coefficient *, Coefficient **);
    static Coefficient *DD_SortCoefficientList(Coefficient *);
    static void DD_TrapezoidalAnalysisHelper(tagFUNC *, Tuple *, Tuple *, Coefficient **);
};

// Is the tuple a register or symbol leaf?
static __forceinline int LeafMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsAliasedSymbol(Tuple *t)
{
    return t->kind == KIND_SYMBOL && t->sym->field_4 && t->sym->field_4->field_4;
}

static __forceinline bool IsUndefinedTemporary(Tuple *t)
{
    return t->kind == KIND_SYMBOL && LeafMask(t) && t->sym->storage == 3 && !t->sym->definition;
}

// Is it the variable of an enclosing do-loop?
static __forceinline bool IsLoopVariable(Tuple *t)
{
    if (LeafMask(t) && !t->sym->definition) {
        Tuple *def = t->ud_link;
        if (def && def->ud_link && def->ud_link->kind == KIND_BRANCH_1F &&
            def == ((DoLoopInfo *)def->ud_link->field_3c)->iv)
            return true;
    }
    return false;
}

static __forceinline bool IsZero(Tuple *t) { return t->kind == KIND_CONST && !(t->field_28 | t->field_2c); }

// @ 0x10164820 open 91%
void DataDependence::DD_TrapezoidalAnalysisHelper(tagFUNC *, Tuple *, Tuple *bound, Coefficient **out)
{
    *out = 0;
    bool aliased = IsAliasedSymbol(bound);
    bool temporary = IsUndefinedTemporary(bound);
    if (!aliased && !temporary) {
        bool isIv = IsLoopVariable(bound);
        bool isConst = bound->kind == KIND_CONST;
        bool isSymbol = !isIv && bound->kind == KIND_SYMBOL;
        Coefficient *c = 0;
        if (isIv || isConst || isSymbol) {
            c = (Coefficient *)getmem(DEPENDENCE_POOL, sizeof(Coefficient));
            if (isIv) {
                c->iv = Tuple::Copy(bound, 0);
                c->field_1a = 0;
            } else if (isConst) {
                c->addend = Tuple::Copy(bound, 0);
            } else if (isSymbol) {
                c->symbol = Tuple::Copy(bound, 0);
                c->sign = 1;
            }
        }
        *out = c;
        return;
    }

    Tuple *def = bound->ud_link;
    if (!def)
        return;
    def = def->ud_link;
    Coefficient *list = 0;
    Coefficient *rest = (Coefficient *)getmem(DEPENDENCE_POOL, sizeof(Coefficient));
    rest->sign = 1;
    if (!DD_TrapezoidalAnalysisBuildCoefficients(def, 0, rest, &list)) {
        if (aliased) {
            Coefficient *c = (Coefficient *)getmem(DEPENDENCE_POOL, sizeof(Coefficient));
            c->symbol = Tuple::Copy(bound, 0);
            c->sign = 1;
            *out = c;
        }
        return;
    }
    Coefficient *sorted = DD_SortCoefficientList(list);
    if (sorted) {
        for (Coefficient *p = sorted; p->next; p = p->next) {
            if (p->iv->sym->field_c == p->next->iv->sym->field_c)
                return;
        }
        sorted->addend = rest->addend;
        sorted->symbol = rest->symbol;
        sorted->sign = rest->sign;
        *out = sorted;
    } else {
        *out = rest;
    }

    // A symbolic part of the form 0 + x or 0 - x is x, with the sign.
    Tuple *symbol = (*out)->symbol;
    if (!symbol || !(symbol->flags & TUPLE_IS_INSTR))
        return;
    if (symbol->opcode != OPCODE_ADD && symbol->opcode != OPCODE_SUB)
        return;
    if (symbol->ud_link)
        return;
    bool plain = IsZero(symbol->src) && !(LeafMask(symbol->src->next) && symbol->src->next->sym->definition);
    if (plain) {
        (*out)->symbol = Tuple::Copy(symbol->src->next, 0);
        if (symbol->opcode == OPCODE_SUB)
            (*out)->sign = -1;
    } else {
        (*out)->symbol = Tuple::Copy(symbol->src, 0);
    }
}
