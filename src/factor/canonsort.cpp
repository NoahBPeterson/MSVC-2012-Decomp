// build: /O2 /Zc:wchar_t-
// FactCanonSort (factor.obj): weighs a pure expression tree bottom up and sorts the operands of its commutative
// operators by that weight, larger first. OptPureExpr runs it on the tree it returns, FactVar before its own sorts.
// The profile had it compiled for speed (each 1 << kind loads its 1 with a full move); its 8-aligned frame needs
// frame:align=on besides (docs/codegen.md, "The frame"). /Zc:wchar_t- types the assert's file name as
// `const unsigned short *`, as the public name of assert has it.
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }
inline void __cdecl operator delete(void *, void *) {}
char *getmem(unsigned, unsigned);

class TupleType {
public:
    unsigned bits;              // bits 0..11: the size in bytes; bits 12..16: the base type (2 and 4: unsigned)
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM;

class Tuple {
public:
    void *vtable;
    Tuple *next;                // +0x04
    unsigned long opcode;       // +0x08
    unsigned char kind;         // +0x0c
    unsigned char flags;
    unsigned char allocationFlags;  // +0x0e: bit 0 once the tuple is allocated
    unsigned char condition;
    TupleType type;             // +0x10
    int field_14;
    unsigned weight;            // +0x18 (Tuple::prev): the sort weight while the tree is weighed
    unsigned operandFlags;      // +0x1c
    unsigned short line;
    unsigned short field_22;
    union {
        tagSYM *sym;            // +0x24 of a symbol leaf
        unsigned char mode;     // +0x24 of an instruction: 2 a pure expression
    };
    int field_28;
    int field_2c;
    Tuple *src;                 // +0x30: the operands; of a memory leaf, its base
    Tuple *dst;                 // +0x34: the results; of a memory leaf, its index

};

// The symbol behind a register or temporary operand.
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;          // +0x18: the single tuple that defines it, when it has one
};

unsigned __fastcall OptHashNode(Tuple *t);
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
extern TupleType g_103e7354;                // an integer type, set at startup
extern __declspec(thread) Tuple *tls_7bc;   // recycled tuples of 0x30 bytes

// Tuple kinds: 1 and 2 are symbol leaves, 5 and 6 memory leaves, 7 and 8 constants; 1..11 are leaves, the rest
// instructions (14 a call, 0x12 an intrinsic).
// Checked reads: with the assertion after the read, c2 shares the byte but shifts the 1 again for every test.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}
static __forceinline unsigned KindMask(unsigned kind, unsigned kinds)
{
    unsigned bits = (1u << kind) & kinds;
    if (!bits)
        return 0;
    return bits;
}
static __forceinline unsigned IsKind(Tuple *t, unsigned kinds) { return KindMask(KindOf(t), kinds); }
#define IS_SYM_LEAF(t) IsKind(t, 6)
#define IS_MEM_LEAF(t) IsKind(t, 0x60)
#define IS_LEAF(t) IsKind(t, 0xffe)

static __forceinline tagSYM *SymOf(Tuple *t) { __assume(t != 0); return t->sym; }
static __forceinline Tuple *Definition(Tuple *t) { tagSYM *sym = SymOf(t); __assume(sym != 0); return sym->definition; }
#define DEFINITION(t) Definition(t)

// The weight: bits 24..31 the Sethi-Ullman number, 16..23 the node count, 0..15 the hash (OptHashNode).
#define WEIGHT_COUNT(t) (((t)->weight >> 16) & 0xff)
#define WEIGHT_SU(t) ((t)->weight >> 24)
// The copy of OptNodeComplexity in the operand loop reads the weight as a word each time; the last copy reads bytes.
static __forceinline unsigned WeightOf(Tuple *t) { __assume(t != 0); return t->weight; }
#define CHECKED_COUNT(t) ((WeightOf(t) >> 16) & 0xff)
#define CHECKED_SU(t) (WeightOf(t) >> 24)
#define MAKE_WEIGHT(su, count, hash) (((hash) & 0xffff) | (((unsigned char)(count) | (su) << 8) << 16))

// An integer constant. The first 0x24 bytes of a tuple, as its constructors see them, stand in a class of their own: the view of Tuple above is larger than the 0x30 bytes of an integer constant.
class TupleHead {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    char field_14[0x10];
    __forceinline TupleHead(unsigned char k) : kind(k) {}
};
class IntConstTuple : public TupleHead {
    virtual int virtual_function_to_aid_debuggability();
public:
    int field_24;
    __int64 ival;               // +0x28
    __forceinline IntConstTuple() : TupleHead(7) {}
};

// The bodies of Tuple::MakeIntConst (0x100ae7a0), MscMergeSort<Tuple> (0x1016ede0: a stable bottom-up merge sort of a
// linked list, runs of 1, 2, 4, ... elements merged in pairs until one run is left), its merge, OptCmpHashVal
// (0x100aabb0: larger weights first) and OptNodeComplexity (the Sethi-Ullman number, the node count and the hash) are
// written out where the profile inlined them.
// @ 0x100ac2c0 open 87% regalloc: whole body, all calls inlined by hand; the checked accessors give the reads of kind, definition and weight that the original repeats. Left: registers, stack slots and block order. With `frame align on` the kind of the operand is in bl and spilled (dl there), the operand in edi (esi there) and the frame is 8 bytes smaller; `/Oy` gives ebp to a variable, which the original does not
void FactCanonSort(Tuple *t)
{
    if (IS_LEAF(t))
        return;
    for (Tuple *s = t->src; s; s = s->next) {
        if (IS_SYM_LEAF(s)
            && DEFINITION(s)) {
            // A temporary stands for its defining node when that node belongs to the pure tree (weighed already),
            // and weighs nothing otherwise.
            if (DEFINITION(s)->mode == 2)
                s->weight = DEFINITION(s)->weight;
            else
                s->weight = 0;
        } else if (IS_MEM_LEAF(s)
                   && ((s->src
                        && IS_SYM_LEAF(s->src)
                        && DEFINITION(s->src))
                       || (s->dst
                           && IS_SYM_LEAF(s->dst)
                           && DEFINITION(s->dst)))) {
            // Memory through temporaries: the weights of the base's and the index's definitions, or'ed.
            s->weight = 0;
            if (s->src
                && IS_SYM_LEAF(s->src)
                && DEFINITION(s->src))
                s->weight = DEFINITION(s->src)->weight;
            if (s->dst
                && IS_SYM_LEAF(s->dst)
                && DEFINITION(s->dst))
                s->weight |= DEFINITION(s->dst)->weight;
        } else if (!IS_LEAF(s)) {
            FactCanonSort(s);
        } else {
            // s->weight = OptNodeComplexity(s)
            if (IS_LEAF(s)) {
                unsigned leafOne = !IsKind(s, 0x180);
                s->weight = MAKE_WEIGHT(0, leafOne, OptHashNode(s));
            } else {
                unsigned leafSu, leafCount;
                Tuple *leafSrc = s->src, *leafNext;
                if (leafSrc) {
                    leafCount = CHECKED_COUNT(leafSrc) + 1;
                    leafSu = CHECKED_SU(leafSrc);
                    for (leafSrc = leafSrc->next; leafSrc; leafSrc = leafNext) {
                        leafNext = leafSrc->next;
                        leafCount += CHECKED_COUNT(leafSrc);
                        if (CHECKED_SU(leafSrc) > leafSu)
                            leafSu = CHECKED_SU(leafSrc) + 1;
                        else if (CHECKED_SU(leafSrc) == leafSu)
                            leafSu++;
                    }
                } else {
                    leafSu = 0;
                    leafCount = 0;
                }
                if (s->kind == 0xe)
                    leafSu += 7;
                else if (s->kind == 0x12)
                    leafSu += 5;
                s->weight = MAKE_WEIGHT(leafSu, leafCount, OptHashNode(s));
            }
        }
    }
    for (Tuple *d = t->dst; d; d = d->next)
        if (IS_MEM_LEAF(d)
            && d->src
            && IS_SYM_LEAF(d->src)
            && DEFINITION(d->src))
            d->weight = DEFINITION(d->src)->weight;
    switch (t->opcode) {
    case 0x52c: case 0x52e: case 0x531: case 0x532: case 0x533: case 0x53f: case 0x540: {
        // The commutative operators (Tuple::IsOpcodeCommutative's set): t->src = MscMergeSort(t->src, OptCmpHashVal, 0)
        Tuple *list = t->src;
        bool had;
        if (list)
            had = true;
        else
            had = false;
        Tuple *head = tls_7bc;                   // Tuple::MakeIntConst(g_103e7354, 0)
        TupleType headType = g_103e7354;
        if (head) {
            tls_7bc = head->next;
            memset(head, 0, sizeof(IntConstTuple));
        } else
            head = (Tuple *)getmem(0, sizeof(IntConstTuple));
        head->allocationFlags |= 1;
        IntConstTuple *headConst = ::new(head) IntConstTuple;
        headConst->opcode = 0x4f7;
        headConst->type = headType;
        int headShift = (8 - (headType.bits & 0xfff)) * 8;
        unsigned headBase = (headType.bits >> 12) & 0x1f;
        __int64 headValue = 0;
        __int64 headIval;
        if (headBase == 2
            || headBase == 4)
            headIval = headValue & (~0ULL >> headShift);
        else
            headIval = (headValue << headShift) >> headShift;
        headConst->ival = headIval;
        Tuple *left = 0, *right = 0;
        head->next = list;
        for (int k = 1; left != head->next
             && right != head->next; k *= 2) {
            Tuple *prev = head;
            Tuple *p = head->next;
            while (p) {
                Tuple *q = left = p;
                int i = 1;
                while ((right = q->next) != 0 && i < k) {
                    q = right;
                    i++;
                }
                if (!right) {
                    prev->next = left;
                    break;
                }
                q->next = 0;
                Tuple *r = right;
                int j = 1;
                while ((p = r->next) != 0 && j < k) {
                    r = p;
                    j++;
                }
                r->next = 0;
                // merge
                Tuple *a = left, *b = right;
                Tuple *merged = tls_7bc;                   // Tuple::MakeIntConst(g_103e7354, 0)
                TupleType mergedType = g_103e7354;
                if (merged) {
                    tls_7bc = merged->next;
                    memset(merged, 0, sizeof(IntConstTuple));
                } else
                    merged = (Tuple *)getmem(0, sizeof(IntConstTuple));
                merged->allocationFlags |= 1;
                IntConstTuple *mergedConst = ::new(merged) IntConstTuple;
                mergedConst->opcode = 0x4f7;
                mergedConst->type = mergedType;
                int mergedShift = (8 - (mergedType.bits & 0xfff)) * 8;
                unsigned mergedBase = (mergedType.bits >> 12) & 0x1f;
                __int64 mergedValue = 0;
                __int64 mergedIval;
                if (mergedBase == 2
                    || mergedBase == 4)
                    mergedIval = mergedValue & (~0ULL >> mergedShift);
                else
                    mergedIval = (mergedValue << mergedShift) >> mergedShift;
                mergedConst->ival = mergedIval;
                Tuple *tail = merged;
                while (a) {
                    if (!b)
                        break;
                    if (a->weight >= b->weight) {
                        tail->next = a;
                        tail = a;
                        a = a->next;
                    } else {
                        tail->next = b;
                        tail = b;
                        b = b->next;
                    }
                }
                if (b)
                    tail->next = b;
                else
                    tail->next = a;
                Tuple *n;
                while ((n = tail->next) != 0)
                    tail = n;
                prev->next = merged->next;
                prev = tail;
            }
        }
        t->src = head->next;
        bool has;
        if (t->src)
            has = true;
        else
            has = false;
        if (had != has)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\factor.c", 0x375);
        break;
    }
    }
    // t->weight = OptNodeComplexity(t)
    if ((1 << t->kind) & 0xffe) {
        unsigned nodeOne = !((1 << t->kind) & 0x180);
        t->weight = MAKE_WEIGHT(0, nodeOne, OptHashNode(t));
    } else {
        unsigned nodeSu, nodeCount;
        Tuple *nodeSrc = t->src, *nodeNext;
        if (nodeSrc) {
            nodeCount = WEIGHT_COUNT(nodeSrc) + 1;
            nodeSu = WEIGHT_SU(nodeSrc);
            for (nodeSrc = nodeSrc->next; nodeSrc; nodeSrc = nodeNext) {
                nodeNext = nodeSrc->next;
                nodeCount += WEIGHT_COUNT(nodeSrc);
                if (WEIGHT_SU(nodeSrc) > nodeSu)
                    nodeSu = WEIGHT_SU(nodeSrc) + 1;
                else if (WEIGHT_SU(nodeSrc) == nodeSu)
                    nodeSu++;
            }
        } else {
            nodeSu = 0;
            nodeCount = 0;
        }
        if (t->kind == 0xe)
            nodeSu += 7;
        else if (t->kind == 0x12)
            nodeSu += 5;
        t->weight = MAKE_WEIGHT(nodeSu, nodeCount, OptHashNode(t));
    }
}
