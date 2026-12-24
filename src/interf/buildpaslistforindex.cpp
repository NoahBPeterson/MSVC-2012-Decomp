// build: ltcg /O2
// BuildPASListForIndex: the PAS indices that a PAS index interferes with, as one bit set per index (interf.obj).

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;
    signed char pool;                       // 0x04: the memory pool of the set
};

enum tagMEMPOOL { PERMANENT = 0 };

struct tagSYM;

struct ThreadState {
    char field_0[0x448];
    tagSBV *freeNodes[47];                  // 0x448: free sparse nodes by pool
    tagSBV *lastNodes[47];                  // 0x504: last node of each pool
    char field_5c0[0xebbc - 0x5c0];
    unsigned count;                         // 0xebbc: highest PAS index
    tagBV **pasLists;                       // 0xebc0: sparse set per PAS index
    char field_ebc4[0xebec - 0xebc4];
    tagSYM **pasIndexSyms;                  // 0xebec: the symbol of a PAS index
    tagBV *pasBits;                         // 0xebf0: PAS indices with a set
    char field_ebf4[0xec24 - 0xebf4];
    unsigned firstIndirect;                 // 0xec24
    char field_ec28[0xec40 - 0xec28];
    unsigned pasCount;                      // 0xec40
    char field_ec44[0xec60 - 0xec44];
    unsigned globalStart;                   // 0xec60
};
struct ThreadBlock { char field_0[8]; ThreadState state; };
__declspec(thread) ThreadBlock tls_0;

// The compiler's state of this thread; the address of a variable is never null.
static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

extern const unsigned __int64 BIT_masks[];

tagSBV *SbvAlloc(tagBV *bv);
tagBV *BvAllocPbv(tagMEMPOOL pool);
char *getmem(unsigned pool, unsigned size);
int ItfPasInterf(unsigned a, unsigned b);

// SbvTestBit in line.
static __forceinline int TestBit(tagBV *bv, unsigned index)
{
    unsigned base = index & ~63u;
    tagSBV *node = bv->head;
    while (node) {
        if (node->firstBit >= base) {
            if (node->firstBit == base)
                return (node->bits & BIT_masks[index & 63]) != 0;
            break;
        }
        node = node->next;
    }
    return 0;
}

// SbvAlloc in line: a refill reserves ten nodes and gives out the first.
static __forceinline tagSBV *AllocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = State()->freeNodes[pool];
    if (node) {
        State()->freeNodes[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        State()->freeNodes[pool] = item;
        while (item < node + 9) {
            item->next = item + 1;
            ++item;
        }
        tagSBV *end = node + 9;
        State()->lastNodes[pool] = end;
        end->next = 0;
    }
    node->next = 0;
    node->bits = 0;
    return node;
}

// SbvSetBit in line. The word of the bit is added if it is missing; Site 2 has the allocation in line as well.
template <int Site>
static __forceinline void SetBit(tagBV *bv, unsigned index)
{
    unsigned base = index & ~63u;
    tagSBV **link = &bv->head;
    tagSBV *node;
    while ((node = *link) != 0) {
        if (node->firstBit >= base)
            break;
        link = &node->next;
    }
    if (!node || node->firstBit != base) {
        node = Site == 2 ? AllocateNode(bv) : SbvAlloc(bv);
        node->firstBit = base;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[index & 63];
}

static __forceinline tagBV *NewSet()
{
    tagBV *set = BvAllocPbv(PERMANENT);
    set->pool = PERMANENT;
    return set;
}

// @ 0x100de1f0 forced 0,1,2,43,44,42,3,4,5,6,7,13,14,8,9,15,16,10,11,12,17,18,19,20,21,22,23,24,25,26,27,28,29,30,34,35,36,37,31,32,33,38,39,40,41,45,46,47,48,49; counts entry=30798 fill @33=28738 @34=858382 L8#1=887120/0 L10#1=245968/641152 L12#2=94398/70793 L15#2=33426/97855 L15#3=0/97855 L17#1=69680/56897 L19#1=51119/18561; prio _link$1#2 34; prio _limit$1 47; prio _state$1 48; prio _index$1 48; prio t934 49; prio _set$1#1 51; reg t934#2 esi; prio _count$1 47; reg _state$1#4 edx; reg _state$1#7 ecx; ftail L0#2 off; ftail L22#4 off; tailmerge L0,L0#2 on; order 9 2 < 1; lines docs/forced/100de1f0.txt
void BuildPASListForIndex(unsigned index, unsigned next)
{
    unsigned count = State()->count;
    unsigned limit = State()->pasCount;
    if (!State()->pasLists[index])
        State()->pasLists[index] = NewSet();
    SetBit<0>(State()->pasLists[index], index);
    for (unsigned i = next; i <= count; i++) {
        if (i == index)
            continue;
        if (!TestBit(State()->pasBits, i))
            continue;
        if (i < limit && !State()->pasIndexSyms[i])
            continue;
        if (State()->globalStart <= index && index < State()->firstIndirect &&
            State()->globalStart <= i && i < State()->firstIndirect)
            continue;
        if (!ItfPasInterf(index, i))
            continue;
        if (!State()->pasLists[i])
            State()->pasLists[i] = NewSet();
        SetBit<1>(State()->pasLists[index], i);
        SetBit<2>(State()->pasLists[i], index);
    }
}
