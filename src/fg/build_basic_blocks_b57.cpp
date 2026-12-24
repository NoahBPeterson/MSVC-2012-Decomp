// build: /O2
// FgBuildBasicBlocks: cuts a function's tuple list into basic blocks. Every block starts with a marker tuple (kind 0x19).
#include <string.h>
#include <new>
#pragma function(memset)

struct tagFUNC;
struct tagBLOCK;
struct tagGRAPHNODE;
struct Profile {
    int field_0;
    int kind;                                        // 0x4
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                                     // 0x4
    unsigned opcode;                                 // 0x8
    unsigned char kind;                              // 0xc
    unsigned char field_d;                           // 0xd
    unsigned char field_e;                           // 0xe
    unsigned char condition;                         // 0xf
    int type;                                        // 0x10
    int field_14;                                    // 0x14
    Tuple *prev;                                     // 0x18
    int field_1c;                                    // 0x1c
    unsigned short line;                             // 0x20
    unsigned short field_22;                         // 0x22
    int field_24;                                    // 0x24
    union { tagBLOCK *block; Profile *profile; };    // 0x28
    int field_2c;                                    // 0x2c
    Tuple *src;                                      // 0x30
    Tuple *dst;                                      // 0x34

    Tuple(unsigned char k) : kind(k) {}
    static void Remove(Tuple *t, int how);
    static void MoveBefore(Tuple *where, Tuple *t);
};

class BlockTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    BlockTuple() : Tuple(0x19) {}
};

struct tagBLOCK {
    tagBLOCK *next;                                  // 0x0
    tagBLOCK *prev;                                  // 0x4
    char field_8[0x10];                              // 0x8
    int field_18;                                    // 0x18
    Tuple *marker;                                   // 0x1c
    Tuple *last;                                     // 0x20
    char field_24[0x94];                             // 0x24
    int number;                                      // 0xb8
    unsigned char profiled;                          // 0xbc
    char field_bd;                                   // 0xbd
    short field_be;                                  // 0xbe
    short field_c0;                                  // 0xc0
};

struct tagGRAPH {
    tagBLOCK *first;                                 // 0x0
    tagBLOCK *last;                                  // 0x4
    char field_8[8];                                 // 0x8
    unsigned pool;                                   // 0x10
    unsigned nodeSize;                               // 0x14
    int field_18;                                    // 0x18
    tagBLOCK *freeNodes;                             // 0x1c
};

struct tagFUNC {
    char field_0[8];                                 // 0x0
    tagGRAPH *graph;                                 // 0x8
};

// The thread's state from offset 8 of its block; `tls_0` names the same block from its start.
struct State {
    char field_0[0xdc44];
    int field_dc44;                                  // 0xdc4c in the thread block
    char pad_dc48[4];
    int field_dc4c;                                  // 0xdc54
    char pad_dc50[0xdd20 - 0xdc50];
    int field_dd20;                                  // 0xdd28
};
extern __declspec(thread) State tls_8;

struct ThreadBlock {
    char field_0[0x7cc];
    Tuple *freeTuples;                               // 0x7cc
    char pad_7d0[0xdd28 - 0x7d0];
    int field_dd28;                                  // 0xdd28
    char pad_dd2c[0x1073c - 0xdd2c];
    int pogoMode;                                    // 0x1073c
    char pad_10740[0x10748 - 0x10740];
    int field_10748;                                 // 0x10748
    char pad_1074c[0x1159c - 0x1074c];
    unsigned char field_1159c;                       // 0x1159c
};
extern __declspec(thread) ThreadBlock tls_0;

char *getmem(unsigned pool, unsigned size);
tagGRAPHNODE *GrAllocNode(tagGRAPH *graph);
int EhFirstCatch(Tuple *t);
void PogoFgSplitBlock(tagBLOCK *a, tagBLOCK *b, Tuple *t);

static __forceinline State *ThreadState()
{
    State *state = &tls_8;
    __assume(state != 0);
    return state;
}

static __forceinline int PogoMode()
{
    ThreadBlock *thread = &tls_0;
    __assume(thread != 0);
    return thread->pogoMode;
}

static __forceinline unsigned char KindOf(const Tuple *t)
{
    unsigned char k = t->kind;
    __assume(t != 0);
    return k;
}

static __forceinline int MaskKind(const Tuple *t, unsigned mask)
{
    int bit = (1 << t->kind) & mask;
    if (!bit)
        return 0;
    return bit;
}

// Pragma tuples (kind 0x16) that belong to the block before them.
static __forceinline int StaysWithBlock(unsigned opcode)
{
    switch (opcode) {
    case 0x598: case 0x599:
        return 1;
    case 0x591: case 0x592: case 0x593: case 0x594: case 0x595: case 0x596: case 0x597: case 0x59a: case 0x59c:
    case 0x59d: case 0x59e: case 0x59f: case 0x5a0: case 0x5a2: case 0x5a3: case 0x5a4: case 0x5a5: case 0x5a6:
    case 0x5a7: case 0x5a8: case 0x5a9: case 0x5aa: case 0x5ab: case 0x5ac: case 0x5ad: case 0x5ae: case 0x5af:
    case 0x5b0: case 0x5b1: case 0x5b2: case 0x5b3: case 0x5b4: case 0x5b5: case 0x5b8: case 0x5b9:
        return 0;
    default:
        __assume(0);
    }
}

// Does `t` always start a block?
static __forceinline int StartsBlock(const Tuple *t)
{
    if (t->kind == 0x1a || t->kind == 0x18)
        return 1;
    unsigned opcode = t->opcode;
    if (opcode == 0x59f)
        return 1;
    if (PogoMode() == 2 && tls_0.field_10748 && t->kind == 0x14 && opcode == 0x58f && t->profile->kind == 0x10)
        return 1;
    if (PogoMode() == 1 && t->kind == 0x14 && opcode == 0x58f && KindOf(t->prev) != 0x1a
        && t->profile->kind == 5)
        return 1;
    return 0;
}

static __forceinline int IsRegionMark(unsigned opcode)
{
    if (opcode < 0x56d)
        return 0;
    switch (opcode) {
    case 0x56d: case 0x56e: case 0x56f: case 0x570: case 0x571: case 0x572: case 0x573: case 0x575: case 0x57d:
        return 1;
    }
    return 0;
}

static __forceinline Tuple *PrevInstr(const Tuple *t)
{
    Tuple *p = t->prev;
    while (p->opcode == 0x54d)
        p = p->prev;
    return p;
}

static __forceinline Tuple *NewBlockTuple()
{
    Tuple *b = tls_0.freeTuples;
    if (b) {
        tls_0.freeTuples = b->next;
        memset(b, 0, 0x34);
    } else {
        b = (Tuple *)getmem(0, 0x34);
    }
    b->field_e |= 1;
    Tuple *marker = new (b) BlockTuple;
    marker->line = 0;
    marker->opcode = 0x591;
    return marker;
}

static __forceinline void LinkBefore(Tuple *where, Tuple *t)
{
    t->prev = where->prev;
    where->prev = t;
    t->next = where;
    t->prev->next = t;
}

static __forceinline tagBLOCK *AllocNode(tagGRAPH *graph)
{
    tagBLOCK *node = graph->freeNodes;
    if (node) {
        graph->freeNodes = node->next;
        memset(node, 0, graph->nodeSize);
    } else {
        node = (tagBLOCK *)getmem(graph->pool, graph->nodeSize);
    }
    return node;
}

// A new block with the tuples from `first` to `last`, before `next` in the graph.
static __forceinline tagBLOCK *NewBlock(tagGRAPH *graph, Tuple *first, Tuple *last, tagBLOCK *next)
{
    tagBLOCK *node;
    if (next) {
        node = (tagBLOCK *)GrAllocNode(graph);
        node->next = next;
        node->prev = next->prev;
        if (node->prev)
            node->prev->next = node;
        else
            graph->first = node;
        next->prev = node;
    } else {
        node = AllocNode(graph);
        node->prev = graph->last;
        if (graph->first)
            graph->last->next = node;
        else
            graph->first = node;
        graph->last = node;
    }
    node->marker = first;
    node->last = last;
    node->number = -1;
    node->field_be = 0;
    node->field_c0 = -1;
    first->block = node;
    if (node->prev)
        node->prev->last = first;
    return node;
}

// @ 0x10108e80 open 85% regalloc: registers and block order, and one test of opcode 0x54d that is there twice here; the switch on the kind is `cmp 0xf / jl / sub 0xf` with a direct table in the original and `add -0xf` with a byte index here, perhaps from the profile (guessed ones did not give it); `counts entry=1000 fill` puts `t` in esi as in the original; the second argument of Tuple::Remove is dead in the original. A search over register, priority and spill lines stops at about 60 differing instructions. The original's `sub eax, 0xf` and `sub eax, 0x56d` before the tables stay `add` of the negative number here with or without ltcg and with speed on; do-while in PrevInstr, a local for the opcode and `switch (kind - 0xf)` are no closer
void __fastcall FgBuildBasicBlocks(tagFUNC *func)
{
    tagBLOCK *block = func->graph->first;
    Tuple *end = func->graph->last->last;
    int split = 0;
    int depth = 0;
    Tuple *next;

    for (Tuple *t = block->marker->next; t != end; t = next) {
        next = t->next;
        if (t->kind == 0x16 && ThreadState()->field_dc44 == 0 && StaysWithBlock(t->opcode)) {
            if (t->block) {
                Tuple *before = t->prev;
                if (MaskKind(before, 0xa0000))
                    Tuple::MoveBefore(before, t);
            } else {
                Tuple::Remove(t, 0);
            }
            continue;
        }
        split |= StartsBlock(t);
        if ((IsRegionMark(t->opcode) && KindOf(PrevInstr(t)) != 0x1a) || split) {
            split = 0;
            Tuple *marker = NewBlockTuple();
            LinkBefore(t, marker);
            tagBLOCK *node = NewBlock(func->graph, marker, block->last, block->next);
            node->field_be = block->field_be;
            node->field_c0 = block->field_c0;
            if (t->kind == 0x1a)
                t->block = node;
            if (PogoMode() == 2 && block->profiled)
                PogoFgSplitBlock(node, block, t);
            block = node;
            block->field_c0 = (short)depth;
        }
        int kind = t->kind;
        if (kind < 0xf)
            continue;
        switch (kind) {
        case 0xf:
            if (ThreadState()->field_dd20 == 0) {
                split = 1;
                while ((next->kind == 0x16 && next->opcode != 0x59f) || next->opcode == 0x16a)
                    next = next->next;
            }
            break;
        case 0x11:
        case 0x13:
        case 0x17:
            if (ThreadState()->field_dc4c && t->opcode == 0x54d)
                break;
            split = 1;
            if (t->opcode == 0x548)
                block->field_18 |= 0x1000000;
            break;
        case 0x14:
            if (PogoMode() == 2 && tls_0.field_10748 && t->kind == 0x14 && t->opcode == 0x58f
                && t->profile->kind == 0xf) {
                split = 1;
                break;
            }
            if (t->opcode == 0x57e)
                split = 1;
            if (tls_0.field_dd28 && tls_0.field_1159c == 0) {
                switch (t->opcode) {
                case 0x56d:
                case 0x57d:
                    ++depth;
                    block->field_c0 = (short)depth;
                    break;
                case 0x57e:
                    if (!EhFirstCatch(t))
                        break;
                case 0x56f:
                case 0x571:
                case 0x586:
                    --depth;
                    break;
                }
            }
            break;
        case 0x16:
            if (t->opcode == 0x59d)
                split = 1;
            break;
        case 0x1a: {
            Tuple *name = t->dst;
            t->block = block;
            for (; name; name = name->next)
                name->block = block;
            break;
        }
        }
    }
}

