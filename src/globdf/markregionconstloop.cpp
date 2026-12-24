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

// The thread's block.
struct GdfState {
    char field_0[0xdd68];
    tagBV *userSyms;               // 0xdd70 of the block: the user's variables
    int field_dd74;
    tagBV *altered;                // 0xdd78: the variables the loop alters
    tagBV *alteredPas;             // 0xdd7c: the points-at sets it has seen altered
};
struct ThreadBlock {
    int field_0;
    int field_4;
    GdfState state;                // 0x8
};
__declspec(thread) ThreadBlock tls_0;

// One read of the altered variables goes through the state's address.
static __forceinline tagBV *Altered()
{
    GdfState *state = &tls_0.state;
    __assume(state != 0);
    return state->altered;
}

extern const unsigned __int64 BIT_masks[];

enum tagMEMPOOL { POOL_GDF = 3 };
enum { REGION_CONSTANT = 0x20000 };     // a bit of Tuple::operandFlags

tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);
tagSBV *__fastcall SbvAlloc(tagBV *);
unsigned char __fastcall SbvTestAndSetBit(tagBV *, unsigned long);
void __fastcall SbvCopy(tagBV *, tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);
tagPAS *__fastcall ItfGetPas(unsigned);

// The operand's flags and kind through their address, as an accessor gives them: each use reads them again.
static __forceinline unsigned &Flags(Tuple *leaf)
{
    unsigned *flags = &leaf->operandFlags;
    __assume(flags != 0);
    return *flags;
}

static __forceinline unsigned char KindOf(Tuple *leaf)
{
    unsigned char *kind = &leaf->kind;
    __assume(kind != 0);
    return *kind;
}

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
    node = SbvAlloc(bv);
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

static __forceinline tagSBV *FindNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->nodes; node; node = node->next) {
        if (node->base >= first) {
            if (node->base != first)
                return 0;
            return node;
        }
    }
    return 0;
}

static __forceinline int TestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = FindNode(bv, bit);
    return node && (node->bits & BIT_masks[bit & 63]);
}

static __forceinline unsigned KindIn(unsigned char kind, unsigned kinds)
{
    unsigned mask = (1u << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// SbvTestBit (bitvect.obj), as the whole program's build sees it.
__declspec(noinline) unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = FindNode(bv, bit);
    return node && (node->bits & BIT_masks[bit & 63]);
}

// Is it a temporary, with one definition?
static __forceinline int IsTemporary(Tuple *leaf, unsigned char kind)
{
    return KindIn(kind, 6) && leaf->sym->def;
}

static __forceinline int SymOverlap(tagSYM *a, tagSYM *b)
{
    return a->offset < b->size + b->offset && b->offset < a->size + a->offset;
}

static __forceinline void MarkAlteredSym(tagSYM *sym)
{
    for (tagSYM *m = sym->base; m; m = m->equivNext) {
        if (m == sym || SymOverlap(m, sym))
            SetBitOut(Altered(), m->key);
    }
}

// Walks a points-at set.  A member of kind 0xc stands for a set of its own, which is walked in its place.
struct PasWalk {
    tagPAS *pas, *outer;

    __forceinline PasWalk(unsigned index) : pas(ItfGetPas(index)), outer(0) {}

    __forceinline void Next()
    {
        pas = pas->next;
        if (!pas && outer) {
            pas = outer->next;
            outer = 0;
        }
    }
};

// Every variable of a points-at set, and of the sets that stand in it for others.
static __forceinline void MarkAlteredPas(unsigned index)
{
    PasWalk walk(index);
    while (walk.pas) {
        tagSYM *sym = walk.pas->sym;
        if (sym->kind == 0xc) {
            walk.outer = walk.pas;
            walk.pas = sym->pasList;
            if (!walk.pas) {
                walk.pas = walk.outer->next;        // an empty set
                continue;
            }
            sym = walk.pas->sym;
        }
        for (tagSYM *m = sym->base; m; m = m->equivNext) {
            if (m == sym || SymOverlap(m, sym))
                SetBit(tls_0.state.altered, m->key);
        }
        walk.Next();
    }
}

static __forceinline int AllConstant(Tuple *l)
{
    for (; l; l = l->next) {
        if (!(l->operandFlags & REGION_CONSTANT))
            return 0;
    }
    return 1;
}

// Is one of its variables altered?  The set has a member.
static __forceinline int PasAltered(PasWalk &walk)
{
    do {
        tagSYM *sym = walk.pas->sym;
        if (sym->kind == 0xc) {
            walk.outer = walk.pas;
            walk.pas = sym->pasList;
            if (!walk.pas) {
                walk.pas = walk.outer->next;        // an empty set
                continue;
            }
            sym = walk.pas->sym;
        }
        for (tagSYM *m = sym->base; m; m = m->equivNext) {
            if (TestBit(tls_0.state.altered, m->key))
                return 1;
        }
        walk.Next();
    } while (walk.pas);
    return 0;
}

// @ 0x10099830 forced 0,1,2,3,5,6,7,8,9,10,40,48,39,49,50,51,52,53,54,55,56,57,58,59,60,61,62,41,42,43,46,47,44,45,11,12,14,15,36,37,38,16,20,21,22,25,28,26,27,30,32,33,34,35,23,24~,17,19,13,63,64,105,106,107,108,109,110,111,65,68,66,67,70,71,73,74,103,104,75,76,80,81,82,85,83,87,88,90,91,92,93,94,95,96,97,98,99,100,101,102,84,77,79,86,89,126,127,128,112,113,125,114,115,116,117,118,119,122,120,124,121,123,4,129,29,31,69,72,18,78; shrinkwrap off; prio _flags$1 64; reg _kind$1 cl; prio _state$1 last; prio __tls_index$1 64; reg __tls_array$1#2 edx; reg t1330 eax; slot _b$1$4426 -8; slot _t$1$4427 -16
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
                if (l->kind > 2) {
                    unsigned pas = l->kind == 6 ? l->field_28 : l->field_24;
                    if (!SbvTestAndSetBit(tls_0.state.alteredPas, pas))
                        MarkAlteredPas(pas);
                } else if (!l->sym->def) {
                    MarkAlteredSym(l->sym);
                }
            }
        }
    }

    // The variables that stay as they are.
    loop->regConst = CreateBV(POOL_GDF);
    SbvCopy(loop->regConst, tls_0.state.userSyms);
    SbvMinus(loop->regConst, tls_0.state.altered);

    // The source operands that are constant in the loop.
    tagBLOCK *end2 = tail->next;
    for (tagBLOCK *b = head; b != end2; b = b->next) {
        if (b->flags & 1)
            continue;
        for (Tuple *t = b->first->next; t != b->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *l = t->src; l; l = l->next) {
                unsigned char kind = KindOf(l);
                Flags(l) &= ~REGION_CONSTANT;
                unsigned flags = l->operandFlags;
                switch (kind) {
                case 1:
                case 2:
                    if (IsTemporary(l, l->kind) || TestBit(tls_0.state.altered, l->sym->key))
                        continue;
                    break;
                case 6:
                {
                    PasWalk walk(l->field_28);
                    if (walk.pas) {
                        if (PasAltered(walk))
                            continue;
                        flags = Flags(l);
                    }
                }
                    // fall through
                case 5:
                    if (l->opcode == 0x4fe) {
                        if (IsTemporary(l->src, l->src->kind) || SbvTestBit(tls_0.state.altered, l->src->sym->key))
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
                Flags(l) = flags | REGION_CONSTANT;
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
            if (dst && IsTemporary(dst, dst->kind) && !(dst->operandFlags & REGION_CONSTANT) && AllConstant(t->src)) {
                Tuple *use;
                dst->operandFlags |= REGION_CONSTANT;
                Tuple::FindUse(t, &use);
                use->operandFlags |= REGION_CONSTANT;
            }
        }
        b->flags |= 1;
    }
}
