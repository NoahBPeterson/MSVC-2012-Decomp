// build: /O2
// ssa_alias.obj. Process the leading phis, then recurse through unvisited successors.
struct tagBLOCK;
class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x04
    unsigned opcode;                                // 0x08
    unsigned char kind;                             // 0x0c
    char pad_d[0x14 - 0xd];
    unsigned tag;                                   // 0x14
    Tuple *link;                                    // 0x18
    char pad_1c[0x24 - 0x1c];
    unsigned char mark, state;                      // 0x24, 0x25
    char pad_26[0x2c - 0x26];
    tagBLOCK *block;                                // 0x2c
    Tuple *src;                                     // 0x30
};

struct tagARC {
    tagARC *next;
    char pad_4[8];
    tagBLOCK *dest;
};

struct tagBLOCK {
    char pad_0[0xc];
    tagARC *outgoing;                               // 0x0c
    char pad_10[8];
    unsigned flags;                                 // 0x18
    Tuple *first, *last;                            // 0x1c, 0x20
    char pad_24[0xb8 - 0x24];
    unsigned long number;                           // 0xb8
};

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;                         // 0x00
    BitWord bits;                                   // 0x04
    tagSBV *next;                                   // 0x0c
};
#pragma pack(pop)

struct tagBV { tagSBV *head; signed char pool; };
struct WebState {
    char pad[0x448];
    tagSBV *first[47], *last[47];                   // 0x448, 0x504
};

extern __declspec(thread) WebState tls_8;
char *getmem(unsigned, unsigned);
int SsaMarkWeb(Tuple *, tagBV *);

// The thread's state. With the assertion each caller has a pointer of its own.
static __forceinline WebState *getState()
{
    WebState *s = &tls_8;
    __assume(s != 0);
    return s;
}

// SbvFreeList (0x100d7150), in line here: gives the vector's nodes back to the free list of their pool.
static __forceinline void ClearVisited(tagBV *bv)
{
    if (!bv->head)
        return;
    int pool = bv->pool;
    if (getState()->first[pool])
        getState()->last[pool]->next = bv->head;
    else
        getState()->first[pool] = bv->head;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (!node->next) {
            getState()->last[pool] = node;
            break;
        }
    bv->head = 0;
}

// SbvAlloc (0x100d6820), in line here: a node from the pool's free list, or the first of ten new ones.
static __forceinline tagSBV *AllocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = tls_8.first[pool];
    WebState *state = &tls_8;
    if (node) {
        state->first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        state->first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        state->last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first)
            return node->firstBit == first ? node : 0;
    return 0;
}

static __forceinline bool TestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (!node)
        return false;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = AllocateNode(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetOrAddNode(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

// Read before the assertion, the marks go through a register.
static __forceinline unsigned char MarkOf(Tuple *t)
{
    unsigned char mark = t->mark;
    __assume(t != 0);
    return mark;
}

static __forceinline unsigned char StateOf(Tuple *t)
{
    unsigned char state = t->state;
    __assume(t != 0);
    return state;
}

// SsaMarkWeb (0x1008ea10) inlined for the root phi.
static __forceinline int MarkRoot(Tuple *phi, tagBV *visited)
{
    if (MarkOf(phi))
        return 1;
    if (StateOf(phi))
        return 0;
    if (TestBit(visited, phi->block->number))
        return 0;
    SetBit(visited, phi->block->number);
    for (Tuple *leaf = phi->src; leaf; leaf = leaf->next) {
        Tuple *def = leaf->link;
        if (!def) {
            phi->mark = 1;
            __assume(0);        // every operand has a definition here
        }
        if ((def->tag & 3) != 2)
            continue;
        def = def->link;
        if (def && def->opcode == 0x529 && SsaMarkWeb(def, visited)) {
            phi->mark = 1;
            return 1;
        }
    }
    return 0;
}

// @ 0x1008e770 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,39,40,34,35,36,37,38,41,42,43,44/51,45,50~,46,52,53,56,57,49,47,48~,54,55; lines docs/forced/1008e770.txt
void SsaMarkWebsOfUselessPhis(tagBLOCK *block, tagBV *bv)
{
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        if (t->opcode != 0x529) {
            if (t->kind == 0x1a)
                continue;
            break;
        }
        if (MarkOf(t))
            continue;
        ClearVisited(bv);
        if (MarkRoot(t, bv))
            t->mark = 1;
        else
            t->state = 1;
    }
    block->flags |= 1;
    for (tagARC *arc = block->outgoing; arc; arc = arc->next)
        if (!(arc->dest->flags & 1))
            SsaMarkWebsOfUselessPhis(arc->dest, bv);
}
