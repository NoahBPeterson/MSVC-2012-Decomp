// build: /O2
// FgBuildBasicBlocks: cuts a function's tuple list into basic blocks. Every block starts with a marker tuple (kind 0x19).
#include <string.h>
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

    // __forceinline here and below: under the guessed profile of the marker a plain inline stays a call.
    __forceinline Tuple(unsigned char k) : kind(k) {}
    static void Remove(Tuple *t, int how);
    static void MoveBefore(Tuple *where, Tuple *t);
};

class BlockTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    __forceinline BlockTuple() : Tuple(0x19) {}
    __forceinline void *operator new(size_t, Tuple *where) { return where; }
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
    case 0x595: case 0x596: case 0x597: case 0x59a: case 0x59c:
    case 0x59d: case 0x59e: case 0x59f: case 0x5a0: case 0x5a2: case 0x5a3: case 0x5a4: case 0x5a5: case 0x5a6:
    case 0x5a7: case 0x5a8: case 0x5a9: case 0x5aa: case 0x5ab: case 0x5ac: case 0x5ad: case 0x5ae: case 0x5af:
    case 0x5b0: case 0x5b1: case 0x5b2: case 0x5b3: case 0x5b4: case 0x5b5: case 0x5b8: case 0x5b9:
        return 0;
    default:
        __assume(0);
    }
}

// Does `t` always start a block? One expression: with a `return 1` per test the answer has more ways into the
// block that uses it, and c2 keeps `split` below in other registers.
static __forceinline int StartsBlock(const Tuple *t)
{
    unsigned opcode;
    return t->kind == 0x1a || t->kind == 0x18 || (opcode = t->opcode) == 0x59f
        || (PogoMode() == 2 && tls_0.field_10748 && t->kind == 0x14 && opcode == 0x58f && t->profile->kind == 0x10)
        || (PogoMode() == 1 && t->kind == 0x14 && opcode == 0x58f && KindOf(t->prev) != 0x1a && t->profile->kind == 5);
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

// @ 0x10108e80 forced 0,1,4,11,12,19,21,23,6,7,8,14,15,90,91,18,9,10,45,46,2,3,47,48,50,51,24,25,26,34,75,36,37,38,40,41,42,43,44,16,52,53,81,77,71,65,66,68,69,70,78,79,97,98,80,29,30,96,33,60,61,62,63,64,87,104,31,32,67,92,49,13,5,76,86~/20,54,55,56,82,83,22,57,58,59,84,85,35,27,28,74,39,101,102,105,103,17~,73,72~,88,89,93,94,95,99,100; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad; counts entry=1000 fill @1=1 @2=1000 @13=1 @14=1000 @25=3 @26=1 @53=1 @54=30 @61=30 @62=1 @65=9 @66=1 @81=3 @82=1 @85=1000 @86=1 @89=1 @90=0 @105=0 @106=1 @109=9 @110=1 @113=1 @114=1000 @117=1 @118=0 @125=1 @126=9 @133=3 @134=1 @141=9 @142=1 @165=1 @166=1000 @185=30 @186=1 @189=1 @190=0 @191=1 @192=9 bi@53.0=0:0:0 vflags@1=2 v@1=1:90000,2:3000,4:300,6:300 vflags@2=2 v@2=1:90000,2:3000,4:3000,6:3000,8:3000,10:300,12:300,14:300,16:3000; prio _opcode$1 5; reg _opcode$1 ebx; cse L40#3 off; reg __tls_index$1#4 ecx; reg t1011 ecx; reg __tls_array$1#1 ecx; reg __tls_array$1#2 ecx; reg __tls_array$1#3 ecx; reg __tls_array$1 edx; reg t997 eax
void __fastcall FgBuildBasicBlocks(tagFUNC *func)
{
    int split = 0;
    int depth = 0;
    tagBLOCK *block = func->graph->first;
    Tuple *end = func->graph->last->last;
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
        switch (t->opcode) {
        case 0x56d: case 0x56e: case 0x56f: case 0x570: case 0x571: case 0x572: case 0x573: case 0x575: case 0x57d: {
            Tuple *before = t->prev;
            while (before->opcode == 0x54d)
                before = before->prev;
            if (KindOf(before) != 0x1a)
                split = 1;
        }
        }
        if (split) {
            split = 0;
            Tuple *marker = NewBlockTuple();
            LinkBefore(t, marker);
            Tuple *last = block->last;
            tagBLOCK *node = NewBlock(func->graph, marker, last, block->next);
            node->field_be = block->field_be;
            node->field_c0 = block->field_c0;
            if (t->kind == 0x1a)
                t->block = node;
            if (tls_0.pogoMode == 2 && block->profiled)
                PogoFgSplitBlock(node, block, t);
            block = node;
            block->field_c0 = (short)depth;
        }
        switch (t->kind) {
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
        case 0x19: {
            // A guess: the original's jump table is the one c2 makes for six cases, and the code of the sixth is gone.
            // Any statement without an effect does that; which kind it was does not show.
            unsigned opcode = t->opcode;
            break;
        }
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

