// build: ltcg /O2 /Oy-
// LoptFindNonInductionVariables: collects the variables that cannot be induction
// variables. Walks every tuple of the loop's blocks and marks, in the optimiser's
// bit vectors, anything reachable through a memory reference or symbol set, defs
// with side effects, defs in nested loops, block moves, ?: operands, and class
// members that overlap at different offsets.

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

// The thread's state, at its real offsets: a traced link numbers thread-local variables itself.
struct ThreadState {
    char field_0[0xdd9c];
    tagBV *notInduction;            // 0xdd9c: variables known not to be induction variables
    tagBV *notPropagated;           // 0xdda0: variables that cannot be copy-propagated
    char field_dda4[0x18];
    tagBV *referenced;              // 0xddbc: symbols referenced by the loop
};
__declspec(thread) ThreadState tls_0;

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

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

// SbvGetOrAddNode (0x10055a30), inlined.
static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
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
static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    GetOrAddNode(bv, bit)->bits |= BIT_masks[bit & 63];
}

// The G mark of a tuple, a byte beside the kind.
static __forceinline unsigned char Gmark(Tuple *t)
{
    return ((unsigned char *)t)[0x25];
}

// Do two members of one equivalence class overlap in memory?
static __forceinline int SymOverlap(tagSYM *a, tagSYM *b)
{
    return a->offset < b->size + b->offset && b->offset < a->size + a->offset;
}

static __forceinline unsigned char Kind(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier();        // tested in a register
    return kind;
}

static __forceinline unsigned KindIn(Tuple *leaf, unsigned kinds)
{
    unsigned mask = (1u << leaf->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// Mark every symbol of a points-at set, one level of nested sets deep: a symbol
// of kind SK_12 stands for a list of its own.
static __forceinline void MarkPas(tagPAS *pas)
{
    tagPAS *outer = 0;
    while (pas) {
        tagSYM *s = pas->sym;
        if (s->kind == 0xc) {
            outer = pas;
            pas = (tagPAS *)s->field_38;
            if (!pas) {
                pas = outer->next;
                outer = 0;
                continue;
            }
            s = pas->sym;
        }
        for (tagSYM *m = s->base; m; m = m->equivNext)
            SetBit(tls_0.notInduction, m->key);
        pas = pas->next;
        if (!pas && outer) {
            pas = outer->next;
            outer = 0;
        }
    }
}

// @ 0x100d2990 open 88% regalloc: every block and the 0x34 frame are the original's; what is left are registers (the current tuple in edi, not esi), the thread pointer loaded again at some sites, 'add reg, 8' before five of the reads of notInduction (the original adds it to the thread pointer and reads at 0xdd94), and the block order; no forcing tried beyond the fit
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

            for (Tuple *o = t->src; o; o = o->next) {
                unsigned pas;
                if (o->kind == 6) {
                    pas = o->field_28;
                } else if (o->kind == 0xb) {
                    pas = o->field_24;
                } else {
                    if (KindIn(o, 6) && !o->sym->field_18) {
                        unsigned k = o->sym->key;
                        SetBit(tls_0.referenced, k);
                        if (Tuple::QuerySideEffectHelper(o, 1))
                            SbvSetBit(tls_0.notInduction, k);
                    }
                    continue;
                }
                MarkPas(ItfGetPas(pas));
            }

            for (Tuple *o = t->dst; o; o = o->next) {
                unsigned pas;
                if (KindIn(o, 6)) {
                    if (!o->sym->field_18) {
                        unsigned k = o->sym->key;
                        SetBit(seen, k);
                        if (Tuple::QuerySideEffectDst(o))
                            SbvSetBit(tls_0.notInduction, k);
                        if (nested)
                            SbvSetBit(tls_0.notInduction, k);
                    }
                    continue;
                } else if (o->kind == 6) {
                    pas = o->field_28;
                } else if (o->kind == 0xb) {
                    pas = o->field_24;
                } else {
                    continue;
                }
                MarkPas(ItfGetPas(pas));
            }

            // Block moves and opcode 0x524: the memory symbols they touch.
            tagSYM **ps = syms;
            if (t->opcode == 0x510) {
                if (((t->type >> 12) & 0x1f) == 6 || ((t->type >> 12) & 0x1f) == 7) {
                    if (t->src->kind == 2)
                        *ps++ = t->src->sym;
                    if (t->dst->kind == 2)
                        *ps++ = t->dst->sym;
                }
            } else if (t->opcode == 0x524) {
                if (t->src->kind == 2)
                    *ps++ = t->src->sym;
            }
            *ps = 0;
            for (ps = syms; tagSYM *s = *ps; ps++) {
                for (tagSYM *m = s->base; m; m = m->equivNext) {
                    if (m == s || SymOverlap(m, s)) {
                        SbvSetBit(tls_0.notInduction, m->key);
                        SbvSetBit(tls_0.notPropagated, m->key);
                    }
                }
            }

            if (t->kind == 0x10) {   // ?: the two value operands
                Tuple *before = t->src;
                if (Kind(before->next) == 2)
                    SbvSetBit(tls_0.notInduction, before->next->sym->key);
                before = t->src->next;
                if (Kind(before->next) == 2)
                    SbvSetBit(tls_0.notInduction, before->next->sym->key);
            }
        }
    }

    // Referenced user variables whose class members overlap at other offsets.
    for (unsigned k = SbvNextEx(tls_0.referenced, &it); k != (unsigned)-1; k = SbvNextEx(0, &it)) {
        tagSYM *s = SymKeyToSym(k);
        tagSYM *base = s->base;
        for (tagSYM *m = base; m; m = m->equivNext) {
            if ((SbvTestBit(tls_0.referenced, m->key) || SbvTestBit(seen, m->key))
                && (s == m || SymOverlap(s, m)) && s->offset != m->offset) {
                SbvSetBit(tls_0.notInduction, k);
                SbvSetBit(tls_0.notPropagated, k);
                if (m->type.CanEnreg()) {
                    SbvSetBit(tls_0.notInduction, m->key);
                    SbvSetBit(tls_0.notPropagated, m->key);
                    for (tagSYM *n = base; n; n = n->equivNext) {
                        if ((m == n || SymOverlap(m, n)) && n->type.CanEnreg()) {
                            SbvSetBit(tls_0.notInduction, n->key);
                            SbvSetBit(tls_0.notPropagated, n->key);
                        }
                    }
                }
            }
        }
    }

    SbvFree(seen);
}
