// Four global-optimisation functions, each with its marker. The structures and
// helpers below are declared once for the whole file; the offsets are the ones
// c2.dll 17.00.61030 reads.



enum tagMEMPOOL { MEMPOOL_0 = 0, MEMPOOL_3 = 3, MEMPOOL_8 = 8, MEMPOOL_12 = 12 };

// This compilation unit also calls Tuple's private pool allocator and its
// memory-reference register helper. Keep their declarations local.
struct tagFUNC;
struct tagBLOCK;
struct tagSYM;
struct LabelInfo;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
    static void *__fastcall operator new(unsigned bytes, tagMEMPOOL pool);
    friend void __fastcall GdfInsertAssertion(tagFUNC *, Tuple *, tagBLOCK *);
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line, field_22;
    union {
        int field_24;
        tagSYM *sym;
        struct { unsigned char field_24lo, useKind; };
    };
    union { int field_28; tagBLOCK *owner; };
    union { int field_2c; LabelInfo *info; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    unsigned char selectCondition;

    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *UseLeaf(Tuple *);
    static int CmpLeafs(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, int);
    static Tuple *FindPrev(Tuple *, unsigned char);
    static Tuple *FindUseSym(Tuple *, tagSYM *, Tuple **);
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void AppendSrcInstrMemRefRegs(Tuple *);
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    static Tuple *MakeHshBinary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
};


// ---------------------------------------------------------------------------
// bit vectors
// ---------------------------------------------------------------------------

struct tagBV;
struct tagSBV {
    unsigned firstBit;                      // +0
    unsigned lo;                            // +4
    unsigned hi;                            // +8
    tagSBV *next;                           // +0xc
};

struct tagBV {
    tagSBV *head;                           // +0
    signed char width;                      // +4
    unsigned char pad[3];
};

extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 BIT_clear_masks[];

// The compiler's thread block. Several compiler functions keep their state
// there; the offsets below are the ones the code of this file reads.
extern __declspec(thread) unsigned char tls_0[0x13000];

#define TLS_DD70 (*(tagBV **)(tls_0 + 0xdd70))
#define TLS_DD78 (*(tagBV **)(tls_0 + 0xdd78))
#define TLS_DD7C (*(tagBV **)(tls_0 + 0xdd7c))
#define TLS_DCB0 (*(unsigned *)(tls_0 + 0xdcb0))
#define TLS_DCBC (*(unsigned *)(tls_0 + 0xdcbc))
#define TLS_DDD0 (*(void **)(tls_0 + 0xddd0))
#define TLS_DE54 (*(void **)(tls_0 + 0xde54))

// ---------------------------------------------------------------------------
// symbols, loops and blocks
// ---------------------------------------------------------------------------

struct tagPAS;
struct PasLeaf;

struct tagSYM {
    unsigned bits;                          // 0x00
    void *field_4;                          // 0x04
    unsigned short field_8;                 // 0x08
    unsigned char field_a;                  // 0x0a
    unsigned char field_b;                  // 0x0b
    void *field_c;                          // 0x0c a list of symbols sharing this one's range
    void *field_10;                         // 0x10
    void *field_14;                         // 0x14
    void *field_18;                         // 0x18
    void *field_1c;                         // 0x1c
    unsigned field_20;                      // 0x20 the symbol's bit in the bit vectors
    int field_24;                           // 0x24
    int field_28;                           // 0x28
    void *field_2c;                         // 0x2c
    void *field_30;                         // 0x30
    void *field_34;                         // 0x34
    void *field_38;                         // 0x38
    void *field_3c;                         // 0x3c
    void *field_40;                         // 0x40
    void *field_44;                         // 0x44
    tagBV *field_48;                        // 0x48
    void *field_4c;                         // 0x4c
    void *field_50;                         // 0x50
    void *field_54;                         // 0x54
    void *field_58;                         // 0x58
    void *field_5c;                         // 0x5c
    void *field_60;                         // 0x60
};

struct tagFUNC {
    char pad_0[0x48];
    int field_48;                           // +0x48
};

struct tagLOOP {
    tagLOOP *next;                          // +0x00
    tagLOOP *nested;                        // +0x04
    void *field_8;                          // +0x08
    void *field_c;                          // +0x0c
    void *field_10;                         // +0x10
    struct tagBLOCK *firstBlock;            // +0x14
    struct tagBLOCK *lastBlock;             // +0x18
    void *field_1c;                         // +0x1c
    void *field_20;                         // +0x20
    void *field_24;                         // +0x24
    void *field_28;                         // +0x28
    void *field_2c;                         // +0x2c
    void *field_30;                         // +0x30
    tagBV *field_34;                        // +0x34 the loop's bit vector
    void *field_38;                         // +0x38
    void *field_3c;                         // +0x3c
    void *field_40;                         // +0x40
    void *field_44;                         // +0x44
    void *field_48;                         // +0x48
    unsigned char field_4c;                 // +0x4c
};

struct tagBLOCK {
    tagBLOCK *next;                         // +0x00
    void *field_4;                          // +0x04
    void *field_8;                          // +0x08
    void *field_c;                          // +0x0c
    void *field_10;                         // +0x10
    void *field_14;                         // +0x14
    unsigned field_18;                      // +0x18 flags
    Tuple *first;                           // +0x1c
    Tuple *last;                            // +0x20
};

// A set of memory locations is a tree: each node holds a list of leaves, and a
// leaf tagged 0xc holds the list of child nodes.
struct tagPAS {
    tagPAS *next;                           // +0
    PasLeaf *leaves;                        // +4
};

struct PasLeaf {
    char pad_0[8];
    unsigned char tag;                      // +8: 0xc when +0x38 holds child nodes
    char pad_9[3];
    tagSYM *field_c;                        // +0xc
    tagSYM *field_10;                       // +0x10
    char pad_14[0x10];
    int field_24;                           // +0x24
    int field_28;                           // +0x28
    char pad_2c[0xc];
    tagPAS *children;                       // +0x38
};

// ---------------------------------------------------------------------------
// callees
// ---------------------------------------------------------------------------

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *bv, unsigned long bit);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall SbvMinus(tagBV *dst, tagBV *src);
unsigned char __fastcall SbvTestAndSetBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
tagPAS *__fastcall ItfGetPas(unsigned index);

// ---------------------------------------------------------------------------
// GdfMarkRegionConstantsLoop
// ---------------------------------------------------------------------------

// The members of a symbol group that overlap `sym`'s range get their bit set in
// the loop's bit vector, allocating a chunk when the vector has none there.
static __forceinline void GdfMarkSymRange(tagSYM *sym)
{
    for (tagSYM *p = (tagSYM *)sym->field_c; p; p = (tagSYM *)p->field_10) {
        if (p != sym
            && (p->field_28 >= sym->field_24 + sym->field_28
                || sym->field_28 >= p->field_24 + p->field_28))
            continue;
        tagSBV *node = SbvGetOrAddNode(TLS_DD70, p->field_20);
        unsigned __int64 mask = BIT_masks[p->field_20 & 0x3f];
        node->lo |= (unsigned)mask;
        node->hi |= (unsigned)(mask >> 32);
    }
}

// The same for a leaf of a PAS tree, whose members live in a sparse vector that
// is grown here by hand.
static __forceinline void GdfMarkPasLeafRange(PasLeaf *leaf)
{
    for (tagSYM *p = leaf->field_c; p; p = (tagSYM *)p->field_10) {
        if ((tagSYM *)leaf != p
            && (p->field_28 >= leaf->field_24 + leaf->field_28
                || leaf->field_28 >= p->field_24 + p->field_28))
            continue;
        unsigned bit = p->field_20;
        unsigned base = bit & 0xffffffc0;
        tagSBV *node = TLS_DD78->head;
        while (node) {
            if (node->firstBit >= base) {
                if (node->firstBit != base)
                    node = 0;
                break;
            }
            node = node->next;
        }
        if (!node) {
            node = SbvAlloc(TLS_DD78);
            node->firstBit = base;
            node->next = TLS_DD78->head;
            TLS_DD78->head = node;
        }
        unsigned __int64 mask = BIT_masks[bit & 0x3f];
        node->lo |= (unsigned)mask;
        node->hi |= (unsigned)(mask >> 32);
    }
}

// Walk a PAS tree from `pas`, applying GdfMarkPasLeafRange to every leaf.
static __forceinline void GdfMarkPasTree(tagPAS *pas)
{
    tagPAS *parent = 0;
    while (pas) {
        PasLeaf *leaf = pas->leaves;
        if (leaf->tag == 0xc) {
            parent = pas;
            pas = leaf->children;
            if (!pas) {
                pas = parent->next;
                continue;
            }
            leaf = pas->leaves;
        }
        GdfMarkPasLeafRange(leaf);
        pas = pas->next;
        if (!pas) {
            if (!parent)
                break;
            pas = parent->next;
            parent = 0;
        }
    }
}

void __fastcall GdfMarkRegionConstantsLoop(tagLOOP *loop);

// ---------------------------------------------------------------------------
// LoptInsertIVUpdates
// ---------------------------------------------------------------------------

// A definition/use record reached from tagSYM::field_1c.
struct LoptDefUse {
    char pad_0[4];
    unsigned long field_4;                  // +4 opcode
    TupleType field_8;                      // +8 type
    Tuple *field_c;                         // +0xc tuple
};

// An entry of the use list at tagSYM::field_5c.
struct LoptUse {
    LoptUse *next;                          // +0
    Tuple *t;                               // +4
};

unsigned long __fastcall LoptTranslateOpcode(unsigned long op);
unsigned char __fastcall LoptIsInductionVariable(Tuple *t);
Tuple *__fastcall LoptGenExpression(TupleType type, Tuple *a, Tuple *b, unsigned char c);
Tuple *__fastcall LoptMakeIVorRC(TupleType type, unsigned long op, Tuple *a, Tuple *b);
Tuple *__fastcall LoptForceSrcType(unsigned long op, Tuple *t, TupleType type);
void *__fastcall GoptListPush(void *list, void *item);
tagSYM *__fastcall HshEnterAssign(Tuple *t, unsigned char flag);
void __fastcall ChangeLeafType(Tuple *t, TupleType type);

// The value of the other type's base type folded into `type`.
static __forceinline TupleType LoptMergeBaseType(TupleType type, TupleType other)
{
    type.bits = (type.bits & ~0x1f000u) | (other.bits & 0x1f000u);
    return type;
}

// @ 0x1015e410 open 86% schedule: the TLS base is loaded once and kept in edi (the original reloads it), and the shared LoptMakeIVorRC tails are written out twice in this source
void __fastcall LoptInsertIVUpdates(tagFUNC *func, unsigned short arg)
{
    if ((void *)TLS_DDD0 == (void *)-1)
        return;
    for (;;) {
        TLS_DCBC = arg;
        if (arg)
            TLS_DCB0 = func->field_48 + arg;
        tagSYM *sym = (tagSYM *)(void *)TLS_DDD0;
        LoptDefUse *du = (LoptDefUse *)sym->field_1c;
        TupleType type = du->field_8;
        unsigned long op = LoptTranslateOpcode(du->field_4);
        Tuple *iv = du->field_c;
        Tuple *x, *y, *saved = iv;
        if (LoptIsInductionVariable(iv)) {
            x = iv;
            y = iv->next;
            saved = y;
        } else if (op == 0x514 || op == 0x52d) {
            x = iv;
            y = iv->next;
            saved = y;
        } else {
            x = iv->next;
            y = iv;
        }

        Tuple *symTuple = Tuple::MakeSym(0x4fc, type, sym);
        Tuple *expr = LoptGenExpression(type, x, (Tuple *)TLS_DE54, 0);
        Tuple *value;
        if (op == 0x514)
            value = Tuple::MakeTmpUnary(0x514, type, expr, Tuple::InsertBefore, (Tuple *)TLS_DE54);
        else
            value = Tuple::MakeTmpBinary(op, type, expr,
                                         LoptGenExpression(type, y, (Tuple *)TLS_DE54, 0),
                                         Tuple::InsertBefore, (Tuple *)TLS_DE54);
        Tuple *update = Tuple::MakeUnary(0x510, type, symTuple, value->dst, Tuple::InsertBefore,
                                         (Tuple *)TLS_DE54);
        (void)update;

        Tuple *uses = 0;
        if (x->kind == 2)
            uses = (Tuple *)((tagSYM *)x->sym)->field_5c;
        for (LoptUse *use = (LoptUse *)uses; use; use = use->next) {
            Tuple *t = use->t;
            Tuple *copy = Tuple::Copy(symTuple, 0);
            type = LoptMergeBaseType(type, t->type);
            copy->type.bits = type.bits;
            Tuple *q = t;
            if ((t->opcode == 0x52c || t->opcode == 0x52d) && t->next->opcode == 0x510
                && !Tuple::CmpLeafs(t->dst, t->next->src)
                && !Tuple::CmpLeafs(t->next->dst, t->src))
                q = t->next;
            TLS_DCBC = q->line;
            if (q->line)
                TLS_DCB0 = func->field_48 + q->line;

            if (t->opcode == 0x510) {
                Tuple *src = t->src;
                if (((1u << src->kind) & 6) && ((1u << src->kind) & 6)
                    && ((tagSYM *)src->sym)->field_1c) {
                    LoptDefUse *def = (LoptDefUse *)((tagSYM *)src->sym)->field_1c;
                    unsigned long dop = def->field_4;
                    if (dop == 0x539 || dop == 0x53a)
                        dop = LoptTranslateOpcode(dop);
                    if (dop == 0x52c || dop == 0x52d) {
                        Tuple *d = def->field_c;
                        Tuple *a;
                        if (LoptIsInductionVariable(d) || dop == 0x52d) {
                            a = d;
                            d = d->next;
                        } else {
                            a = d->next;
                        }
                        Tuple *made = LoptMakeIVorRC(type, op, a, saved);
                        if (op == 0x52e || op == 0x514) {
                            if (op == 0x514 && (d->type.bits & 0x1f000u) == 0x2000u) {
                                TupleType tmp;
                                tmp.bits = 0x1000u | (d->type.bits & 0xfffu);
                                ChangeLeafType(d, tmp);
                            }
                            made = LoptMakeIVorRC(type, op, d, saved);
                        }
                        Tuple *bin = Tuple::MakeTmpBinary(dop, type, made, a, Tuple::InsertAfter, q);
                        Tuple *un = Tuple::MakeUnary(0x510, type, symTuple, bin->dst,
                                                     Tuple::InsertAfter, bin);
                        sym->field_5c = GoptListPush(sym->field_5c, un);
                        continue;
                    }
                    if (dop == 0x514 || dop == 0x53b || dop == 0x53c) {
                        Tuple *made = LoptMakeIVorRC(type, op, src, saved);
                        Tuple *un = Tuple::MakeUnary(0x510, type, symTuple, made,
                                                     Tuple::InsertAfter, q);
                        HshEnterAssign(un, 1);
                        continue;
                    }
                }
                if (((1u << t->src->kind) & 6) && ((tagSYM *)t->src->sym)->field_18) {
                    Tuple *d = (Tuple *)((tagSYM *)t->src->sym)->field_18;
                    Tuple *a = LoptForceSrcType(op, d->src, type);
                    Tuple *b = LoptForceSrcType(op, d->src->next, type);
                    Tuple *made = LoptMakeIVorRC(type, op, a, saved);
                    if (op == 0x52e || op == 0x514)
                        made = LoptMakeIVorRC(type, op, b, saved);
                    Tuple *bin = Tuple::MakeTmpBinary(d->opcode, type, made, b,
                                                      Tuple::InsertAfter, q);
                    Tuple *un = Tuple::MakeUnary(0x510, type, symTuple, bin->dst,
                                                 Tuple::InsertAfter, bin);
                    sym->field_5c = GoptListPush(sym->field_5c, un);
                    continue;
                }
            }
            if (t->opcode == 0x52c || t->opcode == 0x52d) {
                LoptDefUse *def = (LoptDefUse *)((tagSYM *)t->dst->sym)->field_1c;
                unsigned long dop = def->field_4;
                Tuple *d = def->field_c;
                Tuple *a;
                if (LoptIsInductionVariable(d)) {
                    a = d;
                    d = d->next;
                } else {
                    a = d->next;
                }
                Tuple *made = LoptMakeIVorRC(type, op, a, saved);
                Tuple *bin = Tuple::MakeTmpBinary(dop, type, made, d, Tuple::InsertAfter, q);
                Tuple *un = Tuple::MakeUnary(0x510, type, symTuple, bin->dst,
                                             Tuple::InsertAfter, bin);
                sym->field_5c = GoptListPush(sym->field_5c, un);
            } else if (t->opcode == 0x510) {
                Tuple *forced = LoptForceSrcType(op, t->src, type);
                Tuple *made = LoptMakeIVorRC(type, op, forced, saved);
                Tuple *un = Tuple::MakeUnary(0x510, type, symTuple, made, Tuple::InsertAfter, q);
                HshEnterAssign(un, 1);
            }
        }
        sym = (tagSYM *)sym->field_34;
        if (sym == (tagSYM *)-1)
            return;
    }
}

// ---------------------------------------------------------------------------
// GdfInsertAssertion
// ---------------------------------------------------------------------------

unsigned long __fastcall MapOpcode(unsigned long op);
tagSYM *__fastcall HshEnterAssertion(unsigned long op, TupleType type, Tuple *a, Tuple *b);
void __fastcall HshUpdateKillLists(tagSYM *sym);
unsigned long __fastcall HshGetAssertionOpcode(unsigned char cc);
unsigned long __fastcall GdfGetNaNSafeFloatAssertion(unsigned long op, int flag);

extern void *g_1002bad0;                   // the SymTuple vtable
extern void *g_1002baa8;                   // the OpTuple vtable

#pragma pack(push, 1)
struct BranchSymbol {
    char field_0[0x37];
    Tuple *label;
};
struct LabelInfo {
    char field_0[0x47];
    unsigned short flags;
};
#pragma pack(pop)

struct GdfArc {
    GdfArc *nextOut;
    GdfArc *nextIn;
};

extern const unsigned char g_100025a4[];  // inverse branch condition
void __cdecl HshMakeSrcList(unsigned count, ...);
tagSYM *HshEnterLocal(unsigned long, TupleType);

static __forceinline unsigned long AssertionOpcode(unsigned cc)
{
    switch (cc) {
    case 1: return 0x53f;
    case 2: return 0x540;
    case 3: return 0x541;
    case 4: return 0x542;
    case 5: return 0x543;
    default: return 0x544;
    }
}

static __forceinline void SetAssertionLine(tagFUNC *func, Tuple *where)
{
    TLS_DCBC = where->line;
    if (where->line)
        TLS_DCB0 = func->field_48 + where->line;
}

static __forceinline bool IsAssertionInt(Tuple *t)
{
    return (1u << ((t->type.bits >> 12) & 31)) & 0x1e;
}

static __forceinline bool IsAssertionLeaf(Tuple *t)
{
    return (1u << t->kind) & 6;
}

static __forceinline bool IsNonzero(Tuple *t)
{
    return (t->field_28 | t->field_2c) != 0;
}

// A compare followed by a select between zero and nonzero determines the
// condition directly. Otherwise keep the assertion against zero.
static __forceinline void AssertSelectedValue(tagFUNC *func, Tuple *t)
{
    Tuple *sel = t->prev;
    if (!IsAssertionInt(t))
        return;
    if (IsAssertionLeaf(t->src) && sel && sel->opcode == 0x552 &&
        sel->prev && sel->prev->opcode == 0x53d &&
        !Tuple::CmpLeafs(t->src, sel->dst) &&
        !Tuple::CmpLeafs(sel->src, sel->prev->dst)) {
        Tuple *cmp = sel->prev;
        Tuple *left = cmp->src;
        Tuple *right = left->next;
        Tuple *a = sel->src->next;
        if ((left->kind != 7 || right->kind != 7) && a->kind == 7 &&
            a->next->kind == 7 && IsNonzero(a) != IsNonzero(a->next)) {
            unsigned char cc = sel->selectCondition;
            if (!IsNonzero(a))
                cc = g_100025a4[cc];
            unsigned long op = HshGetAssertionOpcode(cc);
            SetAssertionLine(func, t);
            Tuple::MakeHshBinary(op, cmp->type, left, right, Tuple::InsertAfter, t)->useKind = 2;
            return;
        }
    }
    Tuple *src = t->src;
    if (IsAssertionInt(src)) {
        TupleType type = src->type;
        Tuple *zero = Tuple::MakeIntConst(type, 0);
        SetAssertionLine(func, t);
        Tuple::MakeHshBinary(0x540, type, src, zero, Tuple::InsertAfter, t)->useKind = 2;
    }
}

// @ 0x100bf0f0 open 80% layout: the selected-value fallback and the label tests are split into cold blocks
void __fastcall GdfInsertAssertion(tagFUNC *func, Tuple *t, tagBLOCK *block)
{
    if (t->opcode == 0x58d) {
        AssertSelectedValue(func, t);
        return;
    }
    if (!block->field_c)
        return;
    Tuple *arg = t->src;
    if (IsAssertionLeaf(arg) && arg->sym->field_18)
        return;
    arg = arg->next;
    if (IsAssertionLeaf(arg) && arg->sym->field_18)
        return;

    Tuple *operand;
    Tuple *branch = Tuple::FindUseSym(t, t->dst->sym, &operand);
    if (!branch || branch->kind != 0x11)
        return;
    Tuple *next = t->next;
    while (next && !(next->flags & 1)) {
        if (next->kind == 0x19)
            return;
        next = next->next;
    }
    if (next != branch || !((GdfArc *)block->field_c)->nextOut)
        return;
    Tuple *left = t->src;
    Tuple *right = left->next;
    if (((1u << left->kind) & 0x180) && ((1u << right->kind) & 0x180))
        return;

    unsigned char cc = branch->condition;
    unsigned index = cc & 31;
    unsigned long taken = AssertionOpcode(index);
    if ((t->type.bits & 0x1f000) == 0x5000)
        taken = GdfGetNaNSafeFloatAssertion(taken, (cc >> 5) & 1);

    // The taken and fallthrough assertions are independent. Neither is valid
    // at an entry reached by another predecessor.
    if (taken != 0x4f6) {
        Tuple *label = ((BranchSymbol *)branch->src->sym)->label;
        tagBLOCK *target = label->owner;
        if (!target)
            target = Tuple::FindPrev(label, 0x19)->owner;
        GdfArc *in = (GdfArc *)target->field_8;
        if (in && !in->nextIn && (label->next->kind != 0x1a || !(label->next->info->flags & 1))) {
            SetAssertionLine(func, label);
            Tuple::MakeHshBinary(taken, t->type, left, right, Tuple::InsertAfter, label)->useKind = 2;
        }
    }

    unsigned long op = AssertionOpcode(g_100025a4[index]);
    if ((t->type.bits & 0x1f000) == 0x5000) {
        op = GdfGetNaNSafeFloatAssertion(op, (~branch->condition >> 5) & 1);
        if (op == 0x4f6)
            return;
    }
    Tuple *where = block->next->first;
    if (where->next->kind == 0x1a)
        where = where->next;
    GdfArc *in = (GdfArc *)block->next->field_8;
    if (!in || in->nextIn)
        return;
    Tuple *loc = where->next;
    if (loc->kind == 0x1a && (loc->info->flags & 1))
        return;
    while (loc && !(loc->flags & 1)) {
        if (loc->kind == 0x19) {
            loc = 0;
            break;
        }
        if (loc->kind == 0x1a)
            break;
        loc = loc->next;
    }
    if (loc)
        SetAssertionLine(func, loc);

    TupleType type = t->type;
    tagSYM *sym;
    if (op - 0x53f <= 5)
        sym = HshEnterAssertion(op, type, left, right);
    else {
        HshMakeSrcList(2, left, right);
        sym = HshEnterLocal(op, type);
    }
    Tuple *leaf = (Tuple *)Tuple::operator new(0x2c, MEMPOOL_0);
    if (leaf) {
        leaf->kind = 2;
        leaf->vtable = &g_1002bad0;
        leaf->opcode = MapOpcode(0x4fc);
        leaf->type = type;
        leaf->sym = sym;
        HshUpdateKillLists(sym);
    }
    Tuple *result = (Tuple *)Tuple::operator new(0x40, MEMPOOL_0);
    if (result) {
        result->kind = 0xc;
        result->vtable = &g_1002baa8;
        result->flags |= 1;
        result->opcode = MapOpcode(op);
        result->type = type;
        result->dst = Tuple::UseLeaf(leaf);
        result->src = Tuple::UseLeaf(left);
        result->src->next = Tuple::UseLeaf(right);
        Tuple::AppendSrcInstrMemRefRegs(result);
        Tuple::InsertAfter(where, result);
    }
    result->line = (unsigned short)TLS_DCBC;
    result->useKind = 2;
}
// ---------------------------------------------------------------------------
// HshUpdateKillVectors
// ---------------------------------------------------------------------------

struct HshNode {
    HshNode *field_0;                       // +0, link in the owner's list
    HshNode *field_4;                       // +4, link in the symbol's list
    tagSYM *sym;                            // +8
    tagSYM *owner;                          // +0xc
};

struct tagSBVNEXTPOS {
    unsigned char bytes[12];
};

char *__fastcall getmem(unsigned pool, unsigned size);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
unsigned char __fastcall SbvOrWithChange(tagBV *dst, tagBV *src);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
int __fastcall ItfIsTooBigPasIndex(unsigned index);
void *__fastcall ItfAddBvToPasBvPairs(void *list, unsigned pas, tagBV *bv, int pool);

// A fresh sparse node for bit-vector `index`, from the thread's free list (the
// state at TLS+8) or from a new 0xa0-byte chunk.
static __forceinline tagSBV *HshNewNode(unsigned char index)
{
    tagSBV **freeList = (tagSBV **)(tls_0 + 8 + 0x448);
    tagSBV *node = freeList[index];
    if (!node) {
        char *chunk = (char *)getmem(0xa0, 8);
        tagSBV *end = (tagSBV *)(chunk + 0x90);
        node = (tagSBV *)(chunk + 0x10);
        freeList[index] = node;
        tagSBV *p = node;
        while ((char *)p < (char *)end) {
            p->next = (tagSBV *)((char *)p + 0x10);
            p = p->next;
        }
        ((tagSBV **)(tls_0 + 8 + 0x504))[index] = end;
        end->next = 0;
    } else {
        freeList[index] = node->next;
    }
    node->lo = 0;
    node->hi = 0;
    return node;
}

// Merge the sparse chain `src` into `dst`, sorted by firstBit, taking nodes
// from the free lists; returns nonzero when a word of dst changed.
static __forceinline int HshMergeSparse(tagSBV **dstp, tagSBV *src)
{
    int changed = 0;
    tagSBV *dst = *dstp;
    while (src) {
        if (!dst) {
            tagSBV *node = HshNewNode((unsigned char)src->lo);
            node->firstBit = src->firstBit;
            node->lo = src->lo;
            node->hi = src->hi;
            *dstp = node;
            dstp = &node->next;
            src = src->next;
            continue;
        }
        if (src->firstBit < dst->firstBit) {
            src = src->next;
            continue;
        }
        if (src->firstBit > dst->firstBit) {
            tagSBV *node = HshNewNode((unsigned char)dst->lo);
            node->firstBit = dst->firstBit;
            node->next = dst;
            *dstp = node;
            dstp = &node->next;
            continue;
        }
        unsigned lo = dst->lo, hi = dst->hi;
        dst->lo |= src->lo;
        dst->hi |= src->hi;
        changed |= (dst->lo ^ lo) | (dst->hi ^ hi);
        dstp = &dst->next;
        dst = dst->next;
        src = src->next;
    }
    return changed;
}

// Clear the lowest set bit of the sparse chain in *p, returning its index.
static __forceinline unsigned HshTakeBit(tagSBV **p)
{
    tagSBV *node = *p;
    unsigned lo = node->lo, hi = node->hi;
    unsigned bit;
    if (lo) {
        bit = 0;
        while (!(lo & 1)) {
            lo >>= 1;
            bit++;
        }
        node->lo &= BIT_clear_masks[(node->firstBit + bit) & 0x3f];
    } else {
        bit = 0;
        while (!(hi & 1)) {
            hi >>= 1;
            bit++;
        }
        node->hi &= ((unsigned *)BIT_clear_masks)[(((node->firstBit + bit) & 0x3f) * 2 + 1)];
        bit += 0x20;
    }
    return node->firstBit + bit;
}

// @ 0x10138eb0 open 64% regalloc: the sparse merge is one inline helper at the same four call sites and the PAS walk is there; the node index and the free-list bookkeeping around it are not the original's
void __fastcall HshUpdateKillVectors(tagSYM *sym)
{
    for (HshNode *n = (HshNode *)sym->field_40; n; n = (HshNode *)n->field_4) {
        tagSYM *other = (tagSYM *)n->owner;
        if (!other->field_48->head) {
            SbvCopy(other->field_48, sym->field_48);
            if (other->field_48->head)
                HshUpdateKillVectors(other);
            continue;
        }
        if (HshMergeSparse(&other->field_48->head, sym->field_48->head))
            HshUpdateKillVectors(other);
    }

    // symbols whose ranges overlap share their kill vectors
    tagSYM *s = (tagSYM *)sym->field_c;
    if (s->field_1c && ((tagSYM *)s->field_c)->field_10) {
        for (tagSYM *p = s; p; p = (tagSYM *)p->field_10) {
            if (p == sym)
                continue;
            if (p->field_28 >= sym->field_24 + sym->field_28
                || sym->field_28 >= p->field_24 + p->field_28)
                continue;
            if (!p->field_48) {
                tagBV *bv = BvAllocPbv(MEMPOOL_12);
                bv->width = 0xc;
                p->field_48 = bv;
                SbvSetBit(bv, p->field_20);
            }
            if (SbvOrWithChange(p->field_48, sym->field_48))
                HshUpdateKillVectors(p);
            if (SbvOrWithChange(sym->field_48, p->field_48))
                HshUpdateKillVectors(sym);
        }
    }

    tagSYM *t = (tagSYM *)sym->field_c;
    if (t->field_1c && ((tagSYM *)t->field_c)->field_10) {
        for (tagSYM *p = t; p; p = (tagSYM *)p->field_10) {
            if (p == sym)
                continue;
            if (p->field_28 >= sym->field_24 + sym->field_28
                || sym->field_28 >= p->field_24 + p->field_28)
                continue;
            if (!p->field_48) {
                tagBV *bv = BvAllocPbv(MEMPOOL_12);
                bv->width = 0xc;
                p->field_48 = bv;
                SbvSetBit(bv, p->field_20);
            }
            if (SbvOrWithChange(p->field_48, sym->field_48))
                HshUpdateKillVectors(p);
            if (SbvOrWithChange(sym->field_48, p->field_48))
                HshUpdateKillVectors(sym);
        }
    }

    t = (tagSYM *)sym->field_c;
    Tuple *instr = (Tuple *)t->field_1c;
    if (!instr)
        return;
    unsigned long op = (unsigned long)instr->opcode;
    if (op != 0x4fe && op != 0x545 && op != 0x553)
        return;
    Tuple *leaf = (Tuple *)t->field_c;
    while (leaf && leaf->kind != 0xb)
        leaf = leaf->next;
    if (!leaf)
        return;
    unsigned pas = (unsigned)leaf->sym;
    if (((unsigned char *)tls_0)[0xeab8]) {
        if (ItfIsTooBigPasIndex(pas))
            return;
    }
    tagSBV *nodes = ((tagSBV **)((char *)tls_0 + 0xebc8))[pas];
    if (!nodes)
        return;
    tagSBVNEXTPOS pos;
    unsigned bit = SbvNextEx((tagBV *)nodes, &pos);
    while (bit != (unsigned)-1) {
        tagSBV *from = ((tagSBV **)((char *)tls_0 + 0xe298))[bit];
        if (from)
            HshMergeSparse(&sym->field_48->head, from);
        else
            SbvCopy(sym->field_48, (tagBV *)nodes);
        from = ((tagSBV **)((char *)tls_0 + 0xe290))[bit];
        if (from)
            HshMergeSparse(&sym->field_48->head, from);
        from = ((tagSBV **)((char *)tls_0 + 0xe28c))[bit];
        if (from)
            HshMergeSparse(&sym->field_48->head, from);
        HshTakeBit(&sym->field_48->head);
        bit = SbvNextEx(0, &pos);
    }
    if (sym->field_48) {
        void *pairs = *(void **)((char *)tls_0 + 0xeab4);
        pairs = ItfAddBvToPasBvPairs(pairs, pas, sym->field_48, MEMPOOL_12);
        *(void **)((char *)tls_0 + 0xeab4) = pairs;
    }
}
