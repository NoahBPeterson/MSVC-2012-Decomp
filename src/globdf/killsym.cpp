// build: ltcg /O2
// GdfKillSym (globdf.obj): a write of a symbol kills the values of every symbol of its storage that it covers. Each of
// them goes into the two kill sets and out of the two live sets.
//
// The steps on the sparse bit vectors are the library's (src/bitvect), which the original has in line here. They are
// templates over the pass (0: kill and live, 1: the same for aliases) only to give the two copies their own counts.
typedef unsigned __int64 BitWord;

#pragma pack(push, 4)
struct tagSBV {
    unsigned firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;
    signed char pool;
};

struct SymbolInfo {
    char pad_0[0x20];
    unsigned flags;
};

struct SymList {
    int field_0;
    unsigned opcode;
};
struct tagSYM {
    char pad_0[4];
    SymbolInfo *info;
    int field_8;
    tagSYM *base;
    tagSYM *next;
    char pad_14[8];
    SymList *list;
    unsigned index;
    int size, offset;
};

void GdfKillSymList(tagSYM *);
char *getmem(unsigned pool, unsigned bytes);

// The thread's block.
struct ThreadBlock {
    char pad_0[0x450];
    tagSBV *first[47];                          // 0x450: the free nodes by pool
    tagSBV *last[47];                           // 0x50c
    char pad_5c8[0xdd54 - 0x5c8];
    tagBV *live, *kill, *aliasKill, *aliasLive; // 0xdd54
    char pad_dd64[0x13000 - 0xdd64];
};
__declspec(thread) ThreadBlock tls_0;

// The state is asked for anew at each use, as an accessor would.
static __forceinline ThreadBlock *State()
{
    ThreadBlock *state = &tls_0;
    __assume(state != 0);
    return state;
}

extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

// SbvAlloc: a refill reserves ten nodes and gives out the first.
template <int Pass>
static __forceinline tagSBV *AllocateNode(tagBV *v)
{
    int pool = v->pool;
    tagSBV *node = State()->first[pool];
    if (node) {
        State()->first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *end = node + 9;
        tagSBV *item = node + 1;
        State()->first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        State()->last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// SbvFreeNode: the node goes to the end of its pool's free list.
template <int Pass>
static __forceinline void FreeNode(tagBV *v, tagSBV *node)
{
    int pool = v->pool;
    tagSBV *prev = v->head;
    while (prev && prev->next != node)
        prev = prev->next;
    if (prev)
        prev->next = node->next;
    else
        v->head = node->next;
    node->next = 0;
    if (!State()->first[pool]) {
        State()->first[pool] = node;
        State()->last[pool] = node;
    } else {
        State()->last[pool]->next = node;
        State()->last[pool] = node;
    }
}

// SbvGetOrAddNode.
template <int Pass>
static __forceinline tagSBV *GetOrAddNode(tagBV *v, unsigned index)
{
    unsigned first = index & ~63u;
    tagSBV **link = &v->head;
    tagSBV *node;
    while ((node = *link) != 0) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
    }
    node = AllocateNode<Pass>(v);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

// SbvSetBit.
template <int Pass>
static __forceinline void SetBit(tagBV *v, unsigned index)
{
    GetOrAddNode<Pass>(v, index)->bits |= BIT_masks[index & 63];
}

// SbvClrBit.
template <int Pass>
static __forceinline void ClearBit(tagBV *v, unsigned index)
{
    unsigned first = index & ~63u;
    for (tagSBV *node = v->head; node; node = node->next) {
        if (node->firstBit >= first) {
            if (node->firstBit == first) {
                node->bits &= BIT_clear_masks[index & 63];
                if (!node->bits)
                    FreeNode<Pass>(v, node);
            }
            return;
        }
    }
}

static __forceinline bool IgnoreBase(tagSYM *base)
{
    return base->base->info && base->info && (base->info->flags & 0x400);
}

// @ 0x10179400 forced 0,1,2,3,4,5,6,7,8,9,10,42,43,44,45,46,29,30,31,32,33,34,35,36,11,12,47,66,51,65,48,52,49,58,13,14,20,21,22,23,24,15,16,17,18,19,25,26,27,28,40,41,37,38,39,50,53,54,55,56,57,64,59,60,61,62,63/67; frame align on; prio _s$1 0; prio _first$1 1; prio _sym$1 2; prio _node$1#1 28; prio _link$1#2 42; prio s345 58; prio _pool$1#2 60; counts entry=100000 fill L3#1=99955/45 L5#1=99991/2735 @11=2 @12=99991 L6#1=225/102501 L6#2=100749/1752 L14#1=2037/97956 L14#2=97956/0; lines docs/forced/10179400.txt
void GdfKillSym(tagSYM *sym)
{
    tagSYM *base = sym->base;
    if (IgnoreBase(base))
        return;
    for (tagSYM *s = sym->base; s; s = s->next) {
        if (sym->offset > s->offset || sym->offset + sym->size < s->offset + s->size)
            continue;
        unsigned index = s->index;
        SetBit<0>(tls_0.kill, index);
        ClearBit<0>(tls_0.live, index);
        SetBit<1>(tls_0.aliasKill, index);
        ClearBit<1>(tls_0.aliasLive, index);
    }
    if (sym->list && sym->list->opcode == 0x4fe)
        GdfKillSymList(sym);
}
