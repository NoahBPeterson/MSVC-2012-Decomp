// build: ltcg
// GdfMarkRegionConstantsLoop (globdf.obj): for one loop, collect the syms and
// PASes the loop may write, then mark the source operands whose value cannot
// change inside it (four passes over the loop body).
#include "tuple.h"

struct tagLOOP;
struct tagBLOCK;
struct tagBV;
struct tagSYM;
struct tagPAS;                      // an entry of a points-at set

struct tagLOOP {
    tagLOOP *next;                 // 0x00
    tagLOOP *child;                // 0x04
    tagLOOP *parent;               // 0x08
    char field_c[8];               // 0x0c
    tagBLOCK *head;                // 0x14
    tagBLOCK *tail;                // 0x18
    char field_1c[0x18];           // 0x1c
    tagBV *regConst;               // 0x34
    char field_38[0x14];           // 0x38
    unsigned flags;                // 0x4c
};

struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    tagBLOCK *prev;                // 0x04
    void *incoming;                // 0x08
    void *outgoing;                // 0x0c
    char field_10[8];              // 0x10
    unsigned flags;                // 0x18
    Tuple *first;                  // 0x1c
    Tuple *end;                    // 0x20
};

#pragma pack(push, 4)
struct tagSBV {
    unsigned long base;            // 0x00
    unsigned __int64 bits;         // 0x04
    tagSBV *next;                  // 0x0c
};
#pragma pack(pop)
struct tagBV {
    tagSBV *nodes;                 // 0x00
    signed char width;             // 0x04
    char pad[3];
};

struct tagPAS {
    tagPAS *next;                 // 0x00
    tagSYM *sym;                   // 0x04
};

struct tagSYM {
    char field_0[8];               // 0x00
    unsigned char kind;            // 0x08
    char field_9[3];               // 0x09
    tagSYM *base;                  // 0x0c
    tagSYM *equivNext;             // 0x10
    int ty;                        // 0x14
    Tuple *def;                    // 0x18
    void *hsh;                     // 0x1c
    unsigned long key;             // 0x20
    int size;                      // 0x24
    int offset;                    // 0x28
    char field_2c[0xc];            // 0x2c
    tagPAS *pasList;               // 0x38, of kind 0xc: it stands for a set of its own
};

extern __declspec(thread) tagBV *tls_dd70;     // the user's variables
extern __declspec(thread) tagBV *tls_dd78;     // the variables the loop alters
extern __declspec(thread) tagBV *tls_dd7c;     // the points-at sets it has seen altered

extern const unsigned __int64 BIT_masks[];

enum tagMEMPOOL { POOL_GDF = 3 };
enum { REGION_CONSTANT = 0x20000 };     // a bit of Tuple::operandFlags

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);
tagSBV *__fastcall SbvAlloc(tagBV *);
unsigned char __fastcall SbvTestAndSetBit(tagBV *, unsigned long);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
void __fastcall SbvCopy(tagBV *, tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);
tagPAS *__fastcall ItfGetPas(unsigned);

static __forceinline tagBV *CreateBV(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->width = (signed char)pool;
    return bv;
}

// SbvGetOrAddNode, inlined.
static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->nodes;
    tagSBV *node;
    while ((node = *link) != 0) {
        if (node->base >= first) {
            if (node->base == first)
                return node;
            break;
        }
        link = &node->next;
    }
    node = SbvAlloc(tls_dd78);
    node->base = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    GetOrAddNode(bv, bit)->bits |= BIT_masks[bit & 63];
}

// The same with the call.
static __forceinline void SetBitOut(tagBV *bv, unsigned long bit)
{
    tagSBV *node = SbvGetOrAddNode(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

static __forceinline int TestBit(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV *node = bv->nodes;
    for (;;) {
        if (!node)
            return 0;
        if (node->base >= first)
            break;
        node = node->next;
    }
    if (!node || node->base != first)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

static __forceinline unsigned KindIn(Tuple *leaf, unsigned kinds)
{
    unsigned mask = (1u << leaf->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// Is it a temporary, with one definition?
static __forceinline int IsTemporary(Tuple *leaf)
{
    return KindIn(leaf, 6) && leaf->sym->def;
}

static __forceinline int SymOverlap(tagSYM *a, tagSYM *b)
{
    return a->offset < b->size + b->offset && b->offset < a->size + a->offset;
}

static __forceinline void MarkAlteredSym(tagSYM *sym)
{
    for (tagSYM *m = sym->base; m; m = m->equivNext) {
        if (m == sym || SymOverlap(m, sym))
            SetBitOut(tls_dd78, m->key);
    }
}

// Every variable of a points-at set, and of the sets that stand in it for others.
static __forceinline void MarkAlteredPas(tagPAS *pas)
{
    tagPAS *outer = 0;
    while (pas) {
        tagSYM *sym = pas->sym;
        if (sym->kind == 0xc) {
            outer = pas;
            pas = sym->pasList;
            if (!pas) {
                pas = outer->next;
                continue;
            }
            sym = pas->sym;
        }
        for (tagSYM *m = sym->base; m; m = m->equivNext) {
            if (m == sym || SymOverlap(m, sym))
                SetBit(tls_dd78, m->key);
        }
        pas = pas->next;
        if (!pas && outer) {
            pas = outer->next;
            outer = 0;
        }
    }
}

static __forceinline int PasAltered(tagPAS *pas)
{
    tagPAS *outer = 0;
    while (pas) {
        tagSYM *sym = pas->sym;
        if (sym->kind == 0xc) {
            outer = pas;
            pas = sym->pasList;
            if (!pas) {
                pas = outer->next;
                continue;
            }
            sym = pas->sym;
        }
        for (tagSYM *m = sym->base; m; m = m->equivNext) {
            if (TestBit(tls_dd78, m->key))
                return 1;
        }
        pas = pas->next;
        if (!pas && outer) {
            pas = outer->next;
            outer = 0;
        }
    }
    return 0;
}

// @ 0x10099830 open 92% regalloc: with registers left out, 14 of the 427 instructions differ, half of them jumps; what is left is registers, spills (forced so far: shrinkwrap off; reg _kind$1 cl; reg _flags$1 edi; reg _l$1#3 ebx), 'add ecx, 8' before one read of the altered set (the original reads it at 0xdd70 of that) and the order of about 124 blocks, which was not tried
void __fastcall GdfMarkRegionConstantsLoop(tagLOOP *loop)
{
    for (tagLOOP *inner = loop->child; inner; inner = inner->next)
        GdfMarkRegionConstantsLoop(inner);
    if (loop->flags & 1) {
        loop->regConst = CreateBV(POOL_GDF);
        return;
    }
    tagBLOCK *head = loop->head;
    tagBLOCK *tail = loop->tail;

    // What the loop may write.
    tagBLOCK *end1 = tail->next;
    for (tagBLOCK *b = head; b != end1; b = b->next) {
        if (b->flags & 1)
            continue;
        for (Tuple *t = b->first->next; t != b->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *l = t->dst; l; l = l->next) {
                if (l->kind <= 2) {
                    if (!l->sym->def)
                        MarkAlteredSym(l->sym);
                } else {
                    unsigned pas = l->kind == 6 ? l->field_28 : l->field_24;
                    if (!SbvTestAndSetBit(tls_dd7c, pas))
                        MarkAlteredPas(ItfGetPas(pas));
                }
            }
        }
    }

    // The variables that stay as they are.
    loop->regConst = CreateBV(POOL_GDF);
    SbvCopy(loop->regConst, tls_dd70);
    SbvMinus(loop->regConst, tls_dd78);

    // The source operands that are constant in the loop.
    tagBLOCK *end2 = tail->next;
    for (tagBLOCK *b = head; b != end2; b = b->next) {
        if (b->flags & 1)
            continue;
        for (Tuple *t = b->first->next; t != b->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *l = t->src; l; l = l->next) {
                unsigned char kind = l->kind;
                _ReadWriteBarrier();        // read before the flag is cleared
                l->operandFlags &= ~REGION_CONSTANT;
                unsigned flags = l->operandFlags;
                switch (kind) {
                case 1:
                case 2:
                    if (IsTemporary(l) || TestBit(tls_dd78, l->sym->key))
                        continue;
                    break;
                case 6:
                    if (PasAltered(ItfGetPas(l->field_28)))
                        continue;
                    flags = l->operandFlags;
                    // fall through
                case 5:
                    if (l->opcode == 0x4fe) {
                        if (IsTemporary(l->src) || SbvTestBit(tls_dd78, l->src->sym->key))
                            continue;
                    }
                    break;
                case 3:
                case 4:
                case 7:
                case 8:
                case 9:
                    break;
                default:
                    continue;
                }
                l->operandFlags = flags | REGION_CONSTANT;
            }
        }
    }

    // And the temporaries that are computed from such operands only.
    tagBLOCK *end3 = tail->next;
    for (tagBLOCK *b = head; b != end3; b = b->next) {
        if (b->flags & 1)
            continue;
        for (Tuple *t = b->first->next; t != b->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            Tuple *dst = t->dst;
            if (dst && IsTemporary(dst) && !(dst->operandFlags & REGION_CONSTANT)) {
                Tuple *l = t->src;
                while (l && (l->operandFlags & REGION_CONSTANT))
                    l = l->next;
                if (!l) {
                    Tuple *use;
                    dst->operandFlags |= REGION_CONSTANT;
                    Tuple::FindUse(t, &use);
                    use->operandFlags |= REGION_CONSTANT;
                }
            }
        }
        b->flags |= 1;
    }
}
