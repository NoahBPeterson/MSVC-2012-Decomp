// What the global optimiser does with one instruction of a block: share it, fold it, propagate copies into it, look for
// an available alias for the pointers it reads through, and record what it makes available (GoptOptimizeInstr).
// build: ltcg /O2 /Oy- /EHs-c-
#include "pool.h"
#include <map>
#include <intrin.h>
#undef assert
#pragma intrinsic(_BitScanForward)

class Tuple;
struct tagBV;
struct tagSYM;
struct tagBLOCK;
struct tagFUNC;

__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);

enum {
    OP_COMPARE = 0x53d,
    OP_SWITCH = 0x550,
    KIND_MEM = 6,
};

struct TupleType {
    unsigned short size : 12;                       // bits 0..11: the size
    unsigned short base : 4;
    unsigned short field_2;
};

struct tagHSHENTRY {
    void *field_0;
    int opcode;
    TupleType type;                                 // 0x08
    Tuple *operands;                                // 0x0c
};

struct tagSYM {
    char field_0[0x1c];
    tagHSHENTRY *value;                             // 0x1c: the expression this symbol stands for
    unsigned long number;                           // 0x20: its bit in the symbol vectors
};

struct AliasRef {
    unsigned alias;                                 // index of the memory operand's live set
    unsigned field_4;
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    char field_14[0x10];
    tagSYM *sym;                                    // 0x24
    AliasRef ref;                                   // 0x28
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
};

struct tagGOPTLIST {
    tagGOPTLIST *next;
    Tuple *tuple;
};

#pragma pack(push, 4)
struct tagSBVNODE {
    unsigned long firstBit;                         // 0x00
    unsigned __int64 bits;                          // 0x04
    tagSBVNODE *next;                               // 0x0c
};
struct tagSBVNEXTPOS {
    tagSBVNODE *node;
    unsigned __int64 remaining;
};
#pragma pack(pop)
struct tagBV {
    tagSBVNODE *head;
};

typedef std::map<unsigned, tagBV *, std::less<unsigned>,
                 UTCPoolAllocator<13, std::pair<unsigned, tagBV *> > > PointerMap;
typedef std::_Tree<std::_Tmap_traits<unsigned, tagBV *, std::less<unsigned>,
                                     UTCPoolAllocator<13, std::pair<unsigned, tagBV *> >, false> > PointerTree;
// The hinted insert is out of line in the original.
template<> template<> PointerTree::iterator
PointerTree::insert<std::pair<unsigned, tagBV *> >(PointerTree::const_iterator where,
                                                   std::pair<unsigned, tagBV *> &&value);

// The original uses the library's find and operator[]. They are written out below over the map's own nodes, because the
// profiled build has them in line and the head and the root of the tree are read only once for both searches.
struct PointerNode {
    PointerNode *left;                              // 0x00
    PointerNode *parent;                            // 0x04
    PointerNode *right;                             // 0x08
    char color;                                     // 0x0c
    char isNil;                                     // 0x0d
    unsigned pointer;                               // 0x10
    tagBV *equals;                                  // 0x14
};
struct PointerEntry {
    unsigned pointer;
    tagBV *equals;
};
struct PointerIterator {
    PointerNode *node;
    __forceinline PointerIterator(PointerNode *n) : node(n) {}
    __forceinline PointerIterator(const PointerIterator &other) : node(other.node) {}
};

extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 BIT_clear_masks[];

struct ThreadState {
    char field_0[0xdde0];
    unsigned char field_dde0;
    char field_dde1[0xde08 - 0xdde1];
    tagBV *available;                               // 0xde08: values that are available
    char field_de0c[0xde44 - 0xde0c];
    tagGOPTLIST *foldAgain;                         // 0xde44: instructions waiting to be folded again
    char field_de48[0xde58 - 0xde48];
    unsigned char shareValues;                      // 0xde58: common-subexpression elimination is on
    unsigned char shareCompares;                    // 0xde59: only compares are shared
    char field_de5a[0xde60 - 0xde5a];
    unsigned char field_de60;
    char field_de61[0xe298 - 0xde61];
    tagBV **liveSets;                               // 0xe298: the live set of each alias
    char field_e29c[0xeac4 - 0xe29c];
    PointerMap *equalPointers;                      // 0xeac4: for a base pointer, the symbols equal to it
};
__declspec(thread) ThreadState tls_0;

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state;
}

Tuple *__fastcall GoptCommonSubExpression(Tuple *t, tagBLOCK *blk, tagFUNC *func);
void __fastcall GoptRehashValue(Tuple *t);
unsigned char __fastcall GoptCopyPropagation(Tuple *t);
Tuple *__fastcall GoptConstantFold(Tuple *t, tagBLOCK *blk, tagFUNC *func);
void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char a, unsigned char b, unsigned char c, unsigned char d);
int __fastcall GoptRangeCmpFold(Tuple *t, tagFUNC *func);
void __fastcall GoptUpdateAvail(Tuple *t, int kind);
tagGOPTLIST *__fastcall GoptListPop(tagGOPTLIST *list, void **item);
tagSYM *__fastcall SymKeyToSym(unsigned long key);

// The number of set bits of a half, added up in fields that double in width.
static __forceinline unsigned CountHalf(unsigned x)
{
    x = (x & 0x55555555) + ((x >> 1) & 0x55555555);
    x = (x & 0x33333333) + ((x >> 2) & 0x33333333);
    x = (x & 0x0f0f0f0f) + ((x >> 4) & 0x0f0f0f0f);
    x = (x & 0x00ff00ff) + ((x >> 8) & 0x00ff00ff);
    return (x & 0xffff) + (x >> 16);
}

// Two callees with their bodies: they store nothing, and the caller keeps its registers and what it has read.
__declspec(noinline) unsigned long __fastcall SbvCount(tagBV *bv)
{
    unsigned long count = 0;
    for (tagSBVNODE *node = bv->head; node; node = node->next)
        count += CountHalf((unsigned)node->bits) + CountHalf((unsigned)(node->bits >> 32));
    return count;
}

__declspec(noinline) unsigned long __fastcall BvGetNextSetPos(unsigned __int64 bits)
{
    unsigned long word = (unsigned long)bits;
    unsigned long base;
    if (word) {
        base = 0;
    } else {
        word = (unsigned long)(bits >> 32);
        base = 32;
    }
    unsigned long pos;
    if (_BitScanForward(&pos, word))
        return pos + base;
    return ~0UL;
}

// References, as the library has them: by value each search reads the head and the root again.
static __forceinline PointerNode *&Head(PointerMap *map)
{
    return *(PointerNode **)map;
}

static __forceinline PointerNode *&Root(PointerMap *map)
{
    return Head(map)->parent;
}

static __forceinline PointerIterator End(PointerMap *map)
{
    return PointerIterator(Head(map));
}

// map::lower_bound
static __forceinline PointerIterator LowerBound(PointerMap *map, unsigned pointer)
{
    PointerNode *node = Root(map);
    PointerNode *where = Head(map);
    while (!node->isNil) {
        if (node->pointer < pointer) {
            node = node->right;
        } else {
            where = node;
            node = node->left;
        }
    }
    return PointerIterator(where);
}

// map::find
static __forceinline PointerIterator Find(PointerMap *map, unsigned pointer)
{
    PointerIterator where = LowerBound(map, pointer);
    return where.node == End(map).node || pointer < where.node->pointer ? End(map) : where;
}

// map::operator[]
static __forceinline tagBV *&At(PointerMap *map, unsigned pointer)
{
    PointerIterator where = LowerBound(map, pointer);
    if (where.node == Head(map) || pointer < where.node->pointer) {
        PointerEntry entry = {pointer, 0};
        PointerIterator hint = where;               // the original keeps the hint apart from the result
        where = (PointerIterator &)map->insert(*(PointerTree::const_iterator *)&hint,
                                               (std::pair<unsigned, tagBV *> &&)entry);
    }
    return where.node->equals;
}

static __forceinline tagSBVNODE *SbvFindNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBVNODE *n = bv->head; n; n = n->next)
        if (n->firstBit >= first)
            return n->firstBit == first ? n : 0;
    return 0;
}

static __forceinline int SbvTest(tagBV *bv, unsigned long bit)
{
    tagSBVNODE *n = SbvFindNode(bv, bit);
    if (!n)
        return 0;
    return (n->bits & BIT_masks[bit & 63]) != 0;
}

// The first step of the walk has BvGetNextSetPos in line.
static __forceinline unsigned long SbvFirst(tagBV *bv, tagSBVNEXTPOS *pos)
{
    pos->node = bv->head;
    pos->remaining = pos->node ? pos->node->bits : 0;
    unsigned long word;
    unsigned long offset;
    if ((unsigned long)pos->remaining) {
        offset = 0;
        word = (unsigned long)pos->remaining;
    } else {
        offset = 32;
        word = (unsigned long)(pos->remaining >> 32);
    }
    unsigned long found;
    unsigned long bit;
    if (_BitScanForward(&found, word)) {
        found += offset;
        bit = found + pos->node->firstBit;
        pos->remaining &= BIT_clear_masks[bit & 63];
    } else {
        bit = ~0UL;
    }
    return bit;
}

static __forceinline unsigned long SbvNext(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long bit = BvGetNextSetPos(pos->remaining);
    if (bit != ~0UL) {
        bit += pos->node->firstBit;
        pos->remaining &= BIT_clear_masks[bit & 63];
    }
    return bit;
}

// The kind of an operand is one of a few; the check keeps the byte a value of its own while registers are chosen.
static __forceinline unsigned char Kind(const Tuple *operand)
{
    unsigned char kind = operand->kind;
    __assume(kind < 32);
    return kind;
}

// @ 0x1005a7a0 forced lines docs/forced/1005a7a0.txt
void __fastcall GoptOptimizeInstr(Tuple *t, tagBLOCK *blk, tagFUNC *func)
{
    if (State()->shareValues || (State()->shareCompares && t->opcode == OP_COMPARE)) {
        t = GoptCommonSubExpression(t, blk, func);
        if (!t)
            return;
        GoptRehashValue(t);
    }

    if (t->opcode == OP_COMPARE) {
        t = GoptConstantFold(t, blk, func);
        if (!t)
            return;
        GoptRehashLexicalHelper(t, 0, 0, 0, 1);
        if (!State()->shareValues && !State()->field_dde0)
            GoptRangeCmpFold(t, func);
    }

    if (GoptCopyPropagation(t) || (State()->foldAgain && State()->foldAgain->tuple == t)) {
        if (State()->foldAgain && State()->foldAgain->tuple == t) {
            void *item;
            State()->foldAgain = GoptListPop(State()->foldAgain, &item);
        }
        t = GoptConstantFold(t, blk, func);
        if (!t)
            return;
        unsigned char flag = State()->field_de60;
        GoptRehashLexicalHelper(t, 0, flag, 0, 1);
        if (State()->shareValues || (State()->shareCompares && t->opcode == OP_COMPARE)) {
            t = GoptCommonSubExpression(t, blk, func);
            if (!t)
                return;
        }
    }

    if (t->opcode == OP_SWITCH) {
        t = GoptConstantFold(t, blk, func);
        if (!t)
            return;
        GoptRehashLexicalHelper(t, 0, 0, 0, 1);
    }

    // The memory operands, destinations first: a base pointer that is not available is replaced by an equal one
    // that is, when that does not make the live range much longer.
    Tuple *s = t->dst;
    unsigned char changed = 0;
    int sources = 0;
    for (;;) {
        if (!s) {
            if (sources++)
                break;
            s = t->src;
            if (!s)
                break;
        }
        if (Kind(s) == KIND_MEM) {
            if (!SbvTest(State()->available, s->sym->number)) {
                PointerMap *map = State()->equalPointers;
                unsigned long base = s->src->sym->number;
                if (Find(map, base).node != End(map).node) {
                    tagBV *equals = At(map, base);
                    if (equals) {
                        tagSBVNEXTPOS pos;
                        for (unsigned long bit = SbvFirst(equals, &pos); bit != ~0UL; bit = SbvNext(&pos)) {
                            if (!SbvTest(State()->available, bit))
                                continue;
                            if (s->sym->number == bit)
                                assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\globopt.c",
                                       0x1d15);
                            tagSYM *other = SymKeyToSym(bit);
                            AliasRef ref = other->value->operands->next->ref;
                            if (other->value->type.size != s->type.size)
                                continue;
                            tagBV **liveSets = State()->liveSets;
                            int oldCount = SbvCount(liveSets[s->ref.alias]);
                            int newCount = SbvCount(liveSets[ref.alias]);
                            if (newCount - oldCount <= 30) {
                                s->ref.alias = ref.alias;
                                changed = 1;
                                break;
                            }
                        }
                    }
                }
            }
        }
        s = s->next;
    }

    if (changed)
        GoptRehashLexicalHelper(t, 0, 0, 0, 1);
    GoptUpdateAvail(t, 0);
}
