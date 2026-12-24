// vect_dd.obj: the trapezoidal analysis of one bound of a do-loop.
#include "accessors.h"
#include <intrin.h>

struct tagSYM;
struct tagBLOCK;
struct tagFUNC;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

// Its own class: Copy takes a tagMEMPOOL, which the shared header declares as int.
class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14: the SSA definition number above two flags
    union { Tuple *prev; Tuple *ud_link; };         // 0x18
    int field_1c;
    int field_20;
    tagSYM *sym;                                    // 0x24
    int field_28;                                   // 0x28: with the next, a constant's value
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    int field_3c;                                   // 0x3c

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
};

enum { DEPENDENCE_POOL = 0x21 };
enum { KIND_SYMBOL = 2, KIND_CONST = 7, KIND_BRANCH_1F = 0x1f };
enum { OPCODE_ADD = 0x52c, OPCODE_SUB = 0x52d };

char *getmem(unsigned pool, unsigned size);

struct tagSYMBOL { int field_0; void *field_4; };
CHECKED_READ(field_4)
CHECKED_READ(definition)
CHECKED_READ(kind)
CHECKED_READ(ud_link)
CHECKED_READ(next)
CHECKED_READ(src)
struct tagSYM {
    int field_0;
    tagSYMBOL *field_4;                              // 0x04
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
static __forceinline int LeafMaskOfKind(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int LeafMask(Tuple *t) { return LeafMaskOfKind(Read_kind(t)); }

static __forceinline bool IsUserVariable(Tuple *t)
{
    return Read_kind(t) == KIND_SYMBOL && Read_field_4(t->sym) && !Read_field_4(t->sym)->field_4;
}

static __forceinline bool IsUndefinedTemporary(Tuple *t)
{
    return Read_kind(t) == KIND_SYMBOL && LeafMask(t) && t->sym->storage == 3 && !t->sym->definition;
}

// Is it the variable of an enclosing do-loop? The original reads the definition again for every test.
static __forceinline bool IsLoopVariable(Tuple *t)
{
    if (LeafMask(t) && !(LeafMask(t) && t->sym->definition)) {
        Tuple *def = t->ud_link;
        if (def && def->ud_link) {
            _ReadWriteBarrier();
            unsigned char kind = def->ud_link->kind;
            _ReadWriteBarrier();
            if (kind == KIND_BRANCH_1F && def == ((DoLoopInfo *)def->ud_link->field_3c)->iv)
                return true;
        }
    }
    return false;
}

static __forceinline bool IsZero(Tuple *t) { return t->kind == KIND_CONST && *(__int64 *)&t->field_28 == 0; }

static __forceinline bool HasDefinition(Tuple *previous)
{
    unsigned char kind = previous->next->kind;
    __assume(kind < 0x80);
    if (!LeafMaskOfKind(kind))
        return false;
    _ReadWriteBarrier();
    if (previous->next->sym->definition)
        return true;
    return false;
}

// @ 0x10164820 forced 0,4,5,10,11,12,13,21,22,23,25,26,27,29,31,32,35,61,1,2,3,6,7,8,9,14,15,16,17,18,19,20,33,34,24,28~,36,37,38,39,40,41,46,47,48,49,51,52,53,54,55,57,58,59,50~,44,45,30,42,43,56/60; reg _sorted$1 edi; reg _symbol$1 edi; reg _first$1 edx; reg _next$1 esi; reg _p$1 eax; prio _p$1 first; copyprop L49#1 off; copyprop L49#5 off
void DataDependence::DD_TrapezoidalAnalysisHelper(tagFUNC *, Tuple *, Tuple *bound, Coefficient **out)
{
    *out = 0;
    bool isUser = IsUserVariable(bound);
    bool temporary = IsUndefinedTemporary(bound);
    if (!isUser && !temporary) {
        unsigned char kind = Read_kind(bound);
        bool isIv = IsLoopVariable(bound);
        int isConst = kind == KIND_CONST;
        bool isSymbol = !isIv && kind == KIND_SYMBOL;
        Coefficient *c = 0;
        if (isIv || (unsigned char)isConst || isSymbol) {
            c = (Coefficient *)getmem(DEPENDENCE_POOL, sizeof(Coefficient));
            if (isIv) {
                c->iv = Tuple::Copy(bound, MEMPOOL_DEFAULT);
                c->field_1a = 0;
            } else if ((unsigned char)isConst) {
                c->addend = Tuple::Copy(bound, MEMPOOL_DEFAULT);
            } else if (isSymbol) {
                Tuple *copy = Tuple::Copy(bound, MEMPOOL_DEFAULT);
                c->sign = 1;
                c->symbol = copy;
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
        if (isUser) {
            Coefficient *c = (Coefficient *)getmem(DEPENDENCE_POOL, sizeof(Coefficient));
            Tuple *copy = Tuple::Copy(bound, MEMPOOL_DEFAULT);
            c->sign = 1;
            c->symbol = copy;
            *out = c;
        }
        return;
    }
    Coefficient *sorted = DD_SortCoefficientList(list);
    if (sorted) {
        Coefficient *p = sorted;
        for (;;) {
            Coefficient *next = p->next;
            if (!next)
                break;
            tagSYM *sym = p->iv->sym;
            __assume(sym != 0);
            tagSYM *nextSym = next->iv->sym;
            if (sym->field_c == nextSym->field_c)
                return;
            p = next;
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
    if (!symbol || !(symbol->flags & 1))
        return;
    if (symbol->opcode != OPCODE_ADD && symbol->opcode != OPCODE_SUB)
        return;
    if (symbol->ud_link)
        return;
    Tuple *first = symbol->src;
    bool plain = IsZero(first) && !HasDefinition(first);
    _ReadWriteBarrier();
    if (plain) {
        (*out)->symbol = Tuple::Copy(symbol->src->next, MEMPOOL_DEFAULT);
        if (symbol->opcode == OPCODE_SUB)
            (*out)->sign = -1;
    } else {
        (*out)->symbol = Tuple::Copy(symbol->src, MEMPOOL_DEFAULT);
    }
}
