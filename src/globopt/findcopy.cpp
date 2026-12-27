// build: ltcg
// Look for a value that a copy can propagate into an operand (globopt.obj).
#include "context.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class Tuple;
struct tagSYM;
struct tagFUNC;
struct tagSYMBOL;
struct tagGOPTLIST;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagHSHENTRY {
    void *field_0;
    int opcode;                                     // 0x04
    void *field_8;
    Tuple *target;                                  // 0x0c
};

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                                 // 0x20
};

struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char storage;                          // 0x08
    char field_9[3];
    tagSYM *root;                                   // 0x0c
    tagSYM *nextEquiv;                              // 0x10
    char field_14[4];
    Tuple *definition;                              // 0x18
    tagHSHENTRY *value;                             // 0x1c
    unsigned long number;                           // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char field_2c[0x18];
    tagGOPTLIST *copies;                            // 0x44
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    union {                                         // 0x24
        tagSYM *sym;
        struct {
            unsigned char pendingFolds;
            unsigned char cseState;
        };
    };
    int field_28;
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char);
};

struct tagGOPTLIST {
    tagGOPTLIST *next;                              // 0x00
    tagSYM *sym;                                    // 0x04
};

#pragma pack(push, 4)
struct tagSBVNODE {
    unsigned long firstBit;                         // 0x00
    unsigned __int64 bits;                          // 0x04
    tagSBVNODE *next;                               // 0x0c
};
#pragma pack(pop)

struct tagBV {
    tagSBVNODE *head;
};

extern const unsigned __int64 BIT_masks[];

unsigned char __fastcall GoptWvmCanCopyProp(Tuple *, Tuple *);
unsigned char __fastcall GoptWvmCanCopyPropValue(tagSYM *, tagSYM *, Tuple *);
__declspec(noinline) unsigned char __fastcall GoptWvmCanCopyPropInto(Tuple *t, Tuple *src);
Tuple *__fastcall GoptFindCopyInitValue(tagFUNC *, tagSYM *, TupleType, int);
Tuple *__fastcall GoptCanCopyValue(Tuple *, Tuple *, tagSYM *, tagSYM *, Tuple *);

static __forceinline int IsSymRef(Tuple *leaf)
{
    int isRef = (1 << leaf->kind) & 6;
    if (!isRef)
        return 0;
    return isRef;
}

static __forceinline int IsIndirRef(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (kind != 6)
        return 0;
    return kind;
}

static __forceinline tagSBVNODE *SbvFindNode(tagBV *bv, unsigned long bit)
{
    unsigned long base = bit & ~63UL;
    for (tagSBVNODE *node = bv->head; node; node = node->next)
        if (node->firstBit >= base) {
            if (node->firstBit != base)
                return 0;
            return node;
        }
    return 0;
}

static __forceinline int SbvTest(tagBV *bv, unsigned long bit)
{
    tagSBVNODE *n = SbvFindNode(bv, bit);
    if (!n)
        return 0;
    return (n->bits & BIT_masks[bit & 63]) != 0;
}

static __forceinline int IsAvail(tagSYM *sym)
{
    unsigned long bit = sym->number;
    if (sym->definition)
        return 0;
    return SbvTest(tlsContext.available, bit);
}

static __forceinline tagSYM *GetCopySym(Tuple *leaf)
{
    tagSYM *sym;
    if (IsSymRef(leaf)) {
        sym = leaf->sym;
    } else if (IsIndirRef(leaf)) {
        sym = leaf->sym;
        _ReadWriteBarrier();
    } else {
        sym = 0;
    }
    return sym;
}

__declspec(noinline) unsigned char __fastcall GoptWvmCanCopyPropInto(Tuple *t, Tuple *src)
{
    unsigned char kind = src->kind;
    if (kind == 6) {
        unsigned base = (src->type.bits >> 12) & 0x1f;
        if ((base == 6 || base == 7) && t->opcode != 0x525)
            return 0;
    }
    if (kind == 2) {
        tagSYM *sym = src->sym;
        if (sym != sym->root) {
            unsigned base = (src->type.bits >> 12) & 0x1f;
            if ((base == 6 || base == 7) && t->opcode != 0x525)
                return 0;
        }
    }
    if (t->opcode == 0x510) {
        unsigned base = (t->dst->type.bits >> 12) & 0x1f;
        if ((base == 6 || base == 7) && ((1u << kind) & 0x18) &&
            t->src->kind != 6)
            return 0;
    }
    return 1;
}

// @ 0x1005b2e0 forced 0,1,5,6,7,8,9,11,12,13,14,15,36,37,40,44,45,2,4,16,17,18,19,20,21,22,34,35,41,42,43,23,24,25,29,33,39,3,26,27,28,38/10,30,31,32; speed on; copyprop L5#1 off; copyprop L5#3 off; prio _b$1 first; reg _b$1 ebx; prio _sym$1 1; reg _sym$1 edi; prio _s$1 2; prio _base$1 3; reg _base$1 ecx; reg _n$1 edx; recalcload _copySym$1 off; reg _val$1#1 ecx; reg _vs$1 edx; reg s680 ecx
Tuple *__fastcall GoptFindCopyValue(Tuple *a, Tuple *b)
{
    tagSYM *sym = GetCopySym(b);

    if (!sym || a->opcode == 0x577 ||
        Tuple::QuerySideEffectHelper(b, 1) || (b->flags & 8))
        return 0;

    if (tlsContext.managed && !GoptWvmCanCopyProp(a, 0))
        return 0;

    if (a->cseState == 0x12)
        return 0;

    for (tagSYM *s = sym->root; s; s = s->nextEquiv) {
        if (s->offset > sym->offset || s->size + s->offset < sym->size + sym->offset)
            continue;
        for (tagGOPTLIST *n = s->copies; n; n = n->next) {
            tagSYM *copySym = n->sym;
            if (!IsAvail(copySym))
                continue;
            Tuple *val = copySym->value->target->next;
            if (Tuple::QuerySideEffectHelper(val, 1))
                return 0;
            if (val->kind == 2) {
                tagSYM *vs = val->sym;
                if (vs->root == s->root) {
                    if (vs == s)
                        return 0;
                    if (vs->offset < s->size + s->offset &&
                        s->offset < vs->size + vs->offset) {
                        Tuple *zero = 0;
                        _ReadWriteBarrier();
                        return zero;
                    }
                }
            }
            if (tlsContext.managed &&
                (!GoptWvmCanCopyPropValue(sym, s, val) || !GoptWvmCanCopyPropInto(a, val)))
                return 0;
            Tuple *res = GoptCanCopyValue(a, b, sym, s, val);
            if (res) {
                _ReadWriteBarrier();
                return res;
            }
        }
    }

    tagSYMBOL *feSym = sym->root->symbol;
    if (feSym && (feSym->flags & 0x80)) {
        Tuple *init = GoptFindCopyInitValue(tlsContext.func, sym, b->type, 1);
        if (init)
            return GoptCanCopyValue(a, b, sym, sym, init);
    }
    return 0;
}

unsigned char GoptKeepCopyPropInto(Tuple *t, Tuple *src)
{
    return GoptWvmCanCopyPropInto(t, src);
}
