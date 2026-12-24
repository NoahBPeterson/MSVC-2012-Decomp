// build: ltcg /O2 /Oy-
// LoptFindNonInductionVariables: collects the variables that cannot be induction
// variables. Walks every tuple of the loop's blocks and marks, in the optimiser's
// bit vectors, anything reachable through a memory reference or symbol set, defs
// with side effects, defs in nested loops, block moves, ?: operands, and class
// members that overlap at different offsets.

#include "accessors.h"

enum tagMEMPOOL { POOL_LOPT = 9 };
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];

struct tagSYM;
struct tagBLOCK;
struct tagLOOP;
struct tagBV;
struct tagSBV;
struct tagPAS { tagPAS *next; tagSYM *sym; };
struct tagSBVNEXTPOS { void *node; unsigned bits[2]; };

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f
    unsigned type;                 // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    void *field_1c;                // 0x1c
    unsigned short line;           // 0x20
    unsigned short field_22;       // 0x22
    union { int field_24; tagSYM *sym; };            // 0x24
    union { int field_28; tagSYM *reg; };            // 0x28
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34

    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char how);
    static unsigned char QuerySideEffectDst(Tuple *t);
};

class TupleType {
public:
    unsigned bits;
    int CanEnreg() const;
};

struct tagSYM {
    TupleType type;                 // 0x00
    void *field_4;                  // 0x04
    unsigned char kind;             // 0x08
    unsigned char field_9;          // 0x09
    unsigned char field_a;          // 0x0a
    unsigned char field_b;          // 0x0b
    tagSYM *base;                   // 0x0c equivalence-class root
    tagSYM *equivNext;              // 0x10 next member of the base's chain
    void *field_14;                 // 0x14
    void *field_18;                 // 0x18
    void *field_1c;                 // 0x1c
    unsigned key;                   // 0x20
    int size;                       // 0x24
    int offset;                     // 0x28
    char field_2c[0xc];             // 0x2c
    void *field_38;                 // 0x38 a SK_12's nested pas list
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    char field_4[0x18];
    Tuple *first;                   // 0x1c
    Tuple *end;                     // 0x20
    char field_24[0x88];
    tagLOOP *loop;                  // 0xac
};

struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *head;                 // 0x14
    tagBLOCK *tail;                 // 0x18
};

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;                   // 0x00
    unsigned char pool;             // 0x04
};

// The optimizer's part of the thread's state, 8 bytes behind its start.
struct LoptState {
    char field_0[0xdd94];
    tagBV *notInduction;            // 0xdd94: variables known not to be induction variables
    tagBV *notPropagated;           // 0xdd98: variables that cannot be copy-propagated
    char field_dd9c[0x18];
    tagBV *referenced;              // 0xddb4: symbols referenced by the loop
};
struct ThreadState { char field_0[8]; LoptState lopt; };
__declspec(thread) ThreadState tls_0;
static __forceinline LoptState *State()
{
    LoptState *state = &tls_0.lopt;
    __assume(state != 0);
    return state;
}

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
void __fastcall SbvFree(tagBV *bv);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
tagSYM *__fastcall SymKeyToSym(unsigned long key);
tagPAS *__fastcall ItfGetPas(unsigned pas);

// SbvCreate (0x10126700), inlined: the bit vector comes from the thread's pool.
static __forceinline tagBV *CreateBV(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    return bv;
}

// SbvGetOrAddNode (0x10055a30), inlined. At only gives each use a copy of its own, here and below.
template<int At> static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node;
    while ((node = *link) != 0) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
    }
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

// SbvSetBit (0x10055950), inlined.
template<int At> static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    GetOrAddNode<At>(bv, bit)->bits |= BIT_masks[bit & 63];
}

// The G mark of a tuple, a byte beside the kind.
static __forceinline unsigned char Gmark(Tuple *t)
{
    return ((unsigned char *)t)[0x25];
}

// Do two members of one equivalence class overlap in memory?
template<int At> static __forceinline int SymOverlap(tagSYM *a, tagSYM *b)
{
    return a->offset < b->size + b->offset && b->offset < a->size + a->offset;
}

CHECKED_READ(next)
static __forceinline unsigned char Kind(Tuple *t)
{
    __assume(t != 0);
    return t->kind;
}
// The symbol of a tuple that is known to be a variable.
static __forceinline tagSYM *VariableOf(Tuple *t)
{
    __assume(t->kind == 2);
    return t->sym;
}

static __forceinline unsigned KindIn(Tuple *leaf, unsigned kinds)
{
    unsigned mask = (1u << leaf->kind) & kinds;
    __assume(mask <= kinds);
    return mask;
}

// Mark every symbol of a points-at set, one level of nested sets deep: a symbol
// of kind SK_12 stands for a list of its own.
template<int At> static __forceinline void MarkPas(tagPAS *pas)
{
    tagPAS *outer = 0;
    while (pas) {
        tagSYM *s = pas->sym;
        if (s->kind == 0xc) {
            outer = pas;
            pas = (tagPAS *)s->field_38;
            if (!pas) {
                pas = outer->next;      // an empty set: the original leaves `outer` as it is
                continue;
            }
            s = pas->sym;
        }
        for (tagSYM *m = s->base; m; m = m->equivNext)
            SetBit<At>(State()->notInduction, m->key);
        pas = pas->next;
        if (!pas && outer) {
            pas = outer->next;
            outer = 0;
        }
    }
}

// @ 0x100d2990 forced 0,1,2,3,4,5,56,114,115,116,117,118,132,119,131,120,25,26,27,42,43,44,45,46,47,106,107,48,50,91,52,53,54,28,29,32,33,37,38,39,40,41,61,62,63,64,65,66,67,68,58,59,60,110,111,112,113,51,6,7,8,11,12,13,14,15,16,18,17,19,20,21,22,134,135,24~,9,10,69,70,71,122,74,75,79,80,81,82,83,93,84,92,85,86,87,88,89,90~,76,78,94,95,96,57,72,73,23,34,36,55,108,109,123,124,125,126,127,128,129,130,97,100,101,102,103,104,105,98,99,121,133,30,31,35,77,49; counts entry=1000 fill L10#1=1000/7861 L11#1=661/7201 L11#2=7083/118 L14#1=7083/8249 L16#1=1237/7012 L18#1=37/1200 L21#1=11/26 L21#2=3/23 L24#1=23/1 L32#1=7083/6378 L34#1=957/5421 L35#1=2168/3253 L44#1=928/29 L46#1=11/917 L57#1=5859/1224 L57#2=20/1205 L57#3=1185/19 L67#1=7083/290 L68#1=289/248 L69#1=2/246 L77#1=2833/4250 L88#1=1000/12492 L91#1=12492/13491 L93#1=8095/5397 L93#2=5149/248 L93#3=7914/429 L93#5=7920/80 L96#1=70/10 L99#1=10/323; reg t1687 edx; reg t1677 edx; reg t1686 edx; reg s1876 eax; lines docs/forced/100d2990.txt
void __fastcall LoptFindNonInductionVariables(tagLOOP *loop)
{
    union {                         // one stack slot, first for the loop, then for the walk after it
        tagSYM *syms[3];
        tagSBVNEXTPOS it;
    };
    tagBV *seen = CreateBV(POOL_LOPT);

    for (tagBLOCK *blk = loop->head; blk != loop->tail->next; blk = blk->next) {
        unsigned char nested = blk->loop != loop;
        for (Tuple *t = blk->first->next; t != blk->end; t = t->next) {
            if (!(t->flags & 1) || Gmark(t) == 0x12)
                continue;

            for (Tuple *use = t->src; use; use = use->next) {
                unsigned pas;
                if (use->kind == 6) {
                    pas = use->field_28;
                } else if (use->kind == 0xb) {
                    pas = use->field_24;
                } else {
                    if (KindIn(use, 6) && !use->sym->field_18) {
                        unsigned k = use->sym->key;
                        SetBit<0>(State()->referenced, k);
                        if (Tuple::QuerySideEffectHelper(use, 1))
                            SbvSetBit(State()->notInduction, k);
                    }
                    continue;
                }
                MarkPas<2>(ItfGetPas(pas));
            }

            for (Tuple *def = t->dst; def; def = def->next) {
                unsigned pas;
                if (KindIn(def, 6)) {
                    if (!def->sym->field_18) {
                        unsigned k = def->sym->key;
                        SetBit<1>(seen, k);
                        if (Tuple::QuerySideEffectDst(def))
                            SbvSetBit(State()->notInduction, k);
                        if (nested)
                            SbvSetBit(State()->notInduction, k);
                    }
                    continue;
                } else if (def->kind == 6) {
                    pas = def->field_28;
                } else if (def->kind == 0xb) {
                    pas = def->field_24;
                } else {
                    continue;
                }
                MarkPas<3>(ItfGetPas(pas));
            }

            // Block moves and opcode 0x524: the memory symbols they touch.
            tagSYM **ps = syms;
            if (t->opcode == 0x510 &&
                (((t->type >> 12) & 0x1f) == 6 || ((t->type >> 12) & 0x1f) == 7)) {
                if (t->src->kind == 2)
                    *ps++ = t->src->sym;
                if (t->dst->kind == 2)
                    *ps++ = t->dst->sym;
            } else if (t->opcode == 0x524) {
                if (t->src->kind == 2)
                    *ps++ = t->src->sym;
            }
            *ps = 0;
            for (ps = syms; tagSYM *s = *ps; ps++) {
                for (tagSYM *m = s->base; m; m = m->equivNext) {
                    if (m == s || SymOverlap<0>(m, s)) {
                        unsigned key = m->key;
                        SbvSetBit(State()->notInduction, key);
                        SbvSetBit(State()->notPropagated, key);
                    }
                }
            }

            if (t->kind == 0x10) {   // ?: the two value operands
                if (Kind(Read_next(t->src)) == 2)
                    SbvSetBit(State()->notInduction, VariableOf(Read_next(t->src))->key);
                // The original reaches the set without the pointer to the state in this one place.
                if (Kind(Read_next(t->src->next)) == 2)
                    SbvSetBit(tls_0.lopt.notInduction, VariableOf(Read_next(t->src->next))->key);
            }
        }
    }

    // Referenced user variables whose class members overlap at other offsets.
    for (unsigned k = SbvNextEx(State()->referenced, &it); k != (unsigned)-1; k = SbvNextEx(0, &it)) {
        tagSYM *s = SymKeyToSym(k);
        tagSYM *base = s->base;
        for (tagSYM *m = base; m; m = m->equivNext) {
            if ((SbvTestBit(State()->referenced, m->key) || SbvTestBit(seen, m->key))
                && (s == m || SymOverlap<1>(s, m)) && s->offset != m->offset) {
                SbvSetBit(State()->notInduction, k);
                SbvSetBit(State()->notPropagated, k);
                if (m->type.CanEnreg()) {
                    SbvSetBit(State()->notInduction, m->key);
                    SbvSetBit(State()->notPropagated, m->key);
                    for (tagSYM *n = base; n; n = n->equivNext) {
                        if ((m == n || SymOverlap<2>(m, n)) && n->type.CanEnreg()) {
                            SbvSetBit(State()->notInduction, n->key);
                            SbvSetBit(State()->notPropagated, n->key);
                        }
                    }
                }
            }
        }
    }

    SbvFree(seen);
}
