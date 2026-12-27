// build: ltcg
// Linear scan runs independently for each of the three machine register classes.
#include <string.h>

// TupleType from tuple.h. Its members are forced inline here: with a profile this build calls them otherwise.
class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYMBOL;
struct tagFUNC;

typedef unsigned __int64 BitWord;
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    int pool : 8;
    unsigned bitCount : 24;
};
extern const BitWord BIT_masks[], BIT_clear_masks[];
tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvClrBit(tagBV *, unsigned long);

struct tagLSRAINTERVAL;
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned char kind, flags;
    tagSYM *base;
    tagSYM *part;
    char pad_14[0xc];
    unsigned long number, size;
    int offset;
    tagSYM *freeNext;
    unsigned char alignment;
    tagSYM *next;
    unsigned index;
    tagLSRAINTERVAL *interval;
    tagSYM *nextGlobal;
    char pad_44[0x20];
};
struct tagBESYMTAB {
    char pad_0[0x2c];
    tagSYM *freeTemps, *freeFrame, *freeGlobals, *freeOther;
    tagSYM *dummy;
    tagBV *frameKeys, *globalKeys, *field_48;
};
struct Position { unsigned number : 29; unsigned flags : 3; };
struct Point { Position pos; unsigned char kind : 3; };
struct tagLSRAINTERVAL {
    union {
        tagSYM *sym;
        tagLSRAINTERVAL *nextKill;
    };
    Point start, end;
    unsigned long regId;
    int assigned;
    int count, capacity;
    Point *refs;
    struct Spill *spills;
    int field_2c;
};
typedef int (__fastcall *Compare)(tagLSRAINTERVAL **, int, int);
struct tagLSRAPRIQ {
    tagLSRAINTERVAL **items;
    int count, capacity;
    Compare compare;
};

struct LsraState {
    char pad_0[0xed28];
    tagLSRAINTERVAL *kills;
    int physicalDefs;
    char pad_ed30[0xc];
    int symbolCount;
    tagSYM *symbols;
    char pad_ed44[0x113ec - 0xed44];
    tagSYM *regs;                               // by register number
    char pad_113f0[0x1152c - 0x113f0];
    tagBESYMTAB *table;
};
struct ThreadState {
    char pad_0[8];
    LsraState state;
};
__declspec(thread) ThreadState tls_0;           // defined here: the whole-program link knows its place

extern TupleType g_103fa330[];
char *getmem(unsigned, unsigned);
int __fastcall LsraSortStartPt(tagLSRAINTERVAL **, int, int);
int __fastcall LsraSortEndPt(tagLSRAINTERVAL **, int, int);
tagBV *LsraRegInitAvail(tagLSRAINTERVAL *);
tagSYM *SymAlloc(unsigned char);
void SSSetBESym(tagSYMBOL *, tagSYM *);
const unsigned long *NColMdGetRegOrder(tagSYM *);
__declspec(noreturn) void assert(const unsigned short *, int);

// Callees with their bodies: the whole-program link has to see that none of them keeps the address of a queue or of the
// cursor.
__declspec(noinline) void __fastcall LsraPriQResize(tagLSRAPRIQ *q)
{
    unsigned capacity = q->capacity;
    capacity *= 2;
    char *grown = getmem(8, capacity * sizeof(tagLSRAINTERVAL *));
    q->capacity = capacity;
    memcpy(grown, q->items, q->count * sizeof(tagLSRAINTERVAL *));
    q->items = (tagLSRAINTERVAL **)grown;
}
__declspec(noinline) tagLSRAINTERVAL *__fastcall LsraPriQPeekTop(tagLSRAPRIQ *q)
{
    if (q->count)
        return q->items[0];
    return 0;
}
__declspec(noinline) void __fastcall LsraPriQDownHeap(tagLSRAPRIQ *q, int i)
{
    while (i + 1 <= q->count / 2) {
        int child = 2 * i + 1;
        if (child + 1 < q->count && q->compare(q->items, child + 1, child) < 0)
            ++child;
        if (q->compare(q->items, i, child) < 0)
            break;
        tagLSRAINTERVAL *item = q->items[i];
        q->items[i] = q->items[child];
        q->items[child] = item;
        i = child;
    }
}
__declspec(noinline) tagLSRAINTERVAL *__fastcall LsraPriQGetTop(tagLSRAPRIQ *q)
{
    if (q->count) {
        tagLSRAINTERVAL *top = q->items[0];
        q->items[0] = q->items[--q->count];
        LsraPriQDownHeap(q, 0);
        return top;
    }
    return 0;
}
__declspec(noinline) unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = bv->head;
        if (pos->node)
            pos->remaining = pos->node->bits;
        else
            pos->remaining = 0;
    } else if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    return pos->node ? pos->node->firstBit : ~0UL;
}
// Stand-ins, not the original bodies: the real ones spill an interval and change both queues.
__declspec(noinline) void __fastcall LsraSpillAtInterval(tagLSRAPRIQ *active, tagLSRAINTERVAL *iv, tagLSRAPRIQ *pending)
{
    active->items[active->count++] = iv;
    pending->items[pending->count++] = iv;
}
__declspec(noinline) void __fastcall LsraSpillConflictingInterval(tagLSRAPRIQ *active, tagLSRAINTERVAL *iv,
                                                                  tagLSRAPRIQ *pending)
{
    --active->count;
    pending->items[pending->count++] = iv;
}
// Not in the original: a second caller, so that the link does not specialize the callees above for this one.
void __fastcall OtherCaller(tagLSRAPRIQ *a, tagLSRAINTERVAL *iv, tagLSRAPRIQ *b, tagBV *bv)
{
    tagSBVNEXTPOS pos;
    LsraPriQResize(b);
    LsraSpillAtInterval(b, LsraPriQGetTop(a), a);
    LsraSpillConflictingInterval(b, LsraPriQPeekTop(a), a);
    LsraPriQDownHeap(a, SbvNextEx(bv, &pos));
}

// The comparisons of sortpoints.cpp.
static __forceinline int ComparePoints(Point a, Point b)
{
    if (a.pos.number == b.pos.number && a.kind != b.kind) {
        if (a.kind == 3 || a.kind == 2 || b.kind == 4 || b.kind == 5)
            return 1;
        if (b.kind == 3 || b.kind == 2 || a.kind == 4 || a.kind == 5)
            return -1;
        return 0;
    }
    return (int)a.pos.number - (int)b.pos.number;
}

// Starts are compared with the operands' kinds the other way round: a definition point goes last.
static __forceinline int CompareStarts(Point x, Point y)
{
    if (x.pos.number == y.pos.number && x.kind != y.kind) {
        if (x.kind == 2 || x.kind == 3)
            return 1;
        if (y.kind == 2 || y.kind == 3)
            return -1;
        if (y.kind == 4 || y.kind == 5)
            return 1;
        if (x.kind == 4 || x.kind == 5)
            return -1;
        return 0;
    }
    return (int)x.pos.number - (int)y.pos.number;
}

// The profile put the usual comparison in front of each call through the queue's pointer: `pending` is always sorted by
// start, `active` by end. The heap functions below write that test out, `q->compare == Function() ? Order(..) : call`,
// because their results are tested at once: a helper around it would keep the early returns as values.
template<bool byEnd> struct Sort;
template<> struct Sort<false> {
    static __forceinline Compare Function() { return LsraSortStartPt; }
    static __forceinline int Order(tagLSRAINTERVAL **queue, int i, int j)
    {
        tagLSRAINTERVAL *a = queue[i];
        tagLSRAINTERVAL *b = queue[j];
        if (a) {
            if (b) {
                int order = CompareStarts(a->start, b->start);
                if (order)
                    return order;
                return ComparePoints(a->end, b->end);
            }
            return -1;
        }
        return 1;
    }
};
template<> struct Sort<true> {
    static __forceinline Compare Function() { return LsraSortEndPt; }
    static __forceinline int Order(tagLSRAINTERVAL **queue, int i, int j)
    {
        tagLSRAINTERVAL *a = queue[i];
        tagLSRAINTERVAL *b = queue[j];
        if (a) {
            if (b) {
                int order = ComparePoints(a->end, b->end);
                if (order)
                    return order;
                return ComparePoints(b->start, a->start);
            }
            return -1;
        }
        return 1;
    }
};

static __forceinline void Init(tagLSRAPRIQ *q, Compare compare)
{
    int capacity = tls_0.state.physicalDefs + tls_0.state.symbolCount + 1;
    q->items = (tagLSRAINTERVAL **)getmem(8, capacity * sizeof(tagLSRAINTERVAL *));
    q->capacity = capacity;
    q->compare = compare;
}

static __forceinline void Reset(tagLSRAPRIQ *q)
{
    q->count = 0;
    memset(q->items, 0, q->capacity * sizeof(tagLSRAINTERVAL *));
}

// LsraPriQAdd and LsraPriQUpHeap from priqadd.cpp and upheap.cpp.
template<bool byEnd>
static __forceinline void UpHeap(tagLSRAPRIQ *q, int i)
{
    while (i) {
        int parent = (i - 1) / 2;
        if ((q->compare == Sort<byEnd>::Function() ? Sort<byEnd>::Order(q->items, parent, i)
                : q->compare(q->items, parent, i)) < 0)
            break;
        tagLSRAINTERVAL *item = q->items[parent];
        q->items[parent] = q->items[i];
        q->items[i] = item;
        i = parent;
    }
}
template<bool byEnd>
static __forceinline void Add(tagLSRAPRIQ *q, tagLSRAINTERVAL *item)
{
    if (q->capacity == q->count)
        LsraPriQResize(q);
    q->items[q->count] = item;
    UpHeap<byEnd>(q, q->count++);
}

// LsraPriQGetTop and LsraPriQDownHeap (above) with the comparison known.
template<bool byEnd>
static __forceinline void DownHeap(tagLSRAPRIQ *q, int i)
{
    while (i + 1 <= q->count / 2) {
        int child = 2 * i + 1;
        int right = child + 1;
        if (right < q->count
            && (q->compare == Sort<byEnd>::Function() ? Sort<byEnd>::Order(q->items, right, child)
                : q->compare(q->items, right, child)) < 0)
            child = right;
        if ((q->compare == Sort<byEnd>::Function() ? Sort<byEnd>::Order(q->items, i, child)
                : q->compare(q->items, i, child)) < 0)
            break;
        tagLSRAINTERVAL *item = q->items[i];
        q->items[i] = q->items[child];
        q->items[child] = item;
        i = child;
    }
}
template<bool byEnd>
static __forceinline tagLSRAINTERVAL *GetTop(tagLSRAPRIQ *q)
{
    if (q->count) {
        tagLSRAINTERVAL *top = q->items[0];
        q->items[0] = q->items[--q->count];
        DownHeap<byEnd>(q, 0);
        return top;
    }
    return 0;
}

// The register class of a type: 0 integer, 1 floating point, 2 vector. The two uses, for a symbol and for a physical
// register, have different hot cases in the profile, hence one copy for each.
template<bool physical>
static __forceinline int RegClass(TupleType type)
{
    switch (type.BaseType()) {
    case 1: case 2: case 3: case 6:
        return 0;
    case 5: case 12: case 13: case 14:
        return 1;
    case 15:
        return 2;
    default:
        // Only register types occur here. The other switch entries have no target.
        __assume(0);
    }
}

// The operations on the sparse bit vectors from bitvect/storage.h.
static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}
static __forceinline tagSBV *GetOrAdd(tagBV *bv, unsigned long bit)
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
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}
static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetOrAdd(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}
static __forceinline void ClrBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (node) {
        node->bits &= BIT_clear_masks[bit & 63];
        if (!node->bits)
            SbvFreeNode(bv, node);
    }
}
static __forceinline unsigned char TestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}
static __forceinline unsigned char TestAndClrBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (!node)
        return 0;
    BitWord old = node->bits;
    BitWord mask = BIT_masks[bit & 63];
    node->bits = old & ~mask;
    if (!node->bits)
        SbvFreeNode(bv, node);
    return (old & mask) != 0;
}

// Alignment is encoded as one plus the exponent.
static __forceinline unsigned char EncodeAlignment(unsigned bytes)
{
    unsigned bits = 0;
    while (bytes >>= 1)
        ++bits;
    unsigned char result = (unsigned char)bits;
    return ++result;
}
static __forceinline unsigned char RestrictAlignment(unsigned char alignment, TupleType type)
{
    if ((type.BaseType() == 6 || type.BaseType() == 7) && (1i64 << (unsigned char)(alignment - 1)) > 8)
        return EncodeAlignment(8);
    return alignment;
}
// SymMakeTmpReg (0x100a8bc0), inlined.
static __forceinline tagSYM *MakeTmpReg(TupleType type)
{
    tagSYM *sym = SymAlloc(3);
    sym->type = type;
    sym->size = type.bits & 0xfff;
    sym->kind = 3;
    sym->base = sym;
    unsigned char alignment = ((unsigned short)type.bits & 0xfff)
        ? EncodeAlignment((type.bits & 0xfff) * 2 - 1) : EncodeAlignment(8);
    sym->alignment = RestrictAlignment(alignment, type);
    return sym;
}

// SymFree from symfree_b39.cpp.
static __forceinline void FreeSym(tagSYM *s)
{
    tagSYMBOL *symbol = s->symbol;
    unsigned char kind = s->kind;
    if (symbol)
        SSSetBESym(symbol, 0);
    do {
        tagSYM *next = s->part;
        unsigned long number = s->number;
        s->kind = 16;
        switch (kind) {
        case 3:
            s->freeNext = tls_0.state.table->freeTemps;
            tls_0.state.table->freeTemps = s;
            break;
        case 4: case 5:
            SbvClrBit(tls_0.state.table->frameKeys, number);
            s->freeNext = tls_0.state.table->freeFrame;
            tls_0.state.table->freeFrame = s;
            break;
        case 7: case 8:
            SbvClrBit(tls_0.state.table->globalKeys, number);
            SbvClrBit(tls_0.state.table->field_48, number);
            s->freeNext = tls_0.state.table->freeGlobals;
            tls_0.state.table->freeGlobals = s;
            break;
        case 9: case 10: case 11:
            s->freeNext = tls_0.state.table->freeOther;
            tls_0.state.table->freeOther = s;
            break;
        default:
            __assume(0);
        }
        s = next;
    } while (s);
}

// Whether the interval at the top of the active queue ends before `iv` begins.
static __forceinline bool EndsBefore(tagLSRAINTERVAL *old, tagLSRAINTERVAL *iv)
{
    Point end = old->end;
    Point start = iv->start;
    if (start.pos.number > end.pos.number)
        return true;
    if (start.pos.number < end.pos.number)
        return false;
    return end.kind != 3 && start.kind != 5 && start.kind != 4;
}

// The first register in the order of temp that is still available. The caller gets its number; temp is given back.
static __forceinline unsigned long TakeRegister(tagBV *available, tagSYM *temp)
{
    for (const unsigned long *order = NColMdGetRegOrder(temp); *order; ++order) {
        unsigned long id = tls_0.state.regs[*order].base->number;
        if (TestAndClrBit(available, id)) {
            FreeSym(temp);
            return id;
        }
    }
    assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\linscnrg.c", 708);
}

// @ 0x1009d4b0 forced 0,1,2,3,4,5,6,25,26,27,28,29,30,31,32,39,40,41,42,34,35,36,37,38,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,73,74,75,76,77,78,79,80,81,116,117,118,119,120,121,122,123,83,124,125,84,85,86,87,88,89,90,91,92,96,97,98,99,105,106,107,108,101,112,113,102,103,104,186,187,7,8,9,10,16,17,18,19,12,14,15,13,197,198,208,209,20,21,22,23,24,46,47,48,49,50,204,205,43,44,45,51,251,115,161,162,193,194,163,164,195,196,109,110,111,93,94,95,67,68,69,70,71,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,151,152,153,154,155,156,157,158,148,149,150,126,127,128,129,130,131,165,166,167,168,169,170,171,172,173,174,175,176,177,178,179,180,181,182,183,184,188,191,192,319,189,190,160,203,199,200,210,211,201,202,212,213,206,207,226,227,72,214,215,236,237,216,219,220,221,222,231,241,250,252,159,147,257,258/262,242,243,244,247,248,249,263,264,265,266,267,268,269,270,271,11,272,232,233,238,239,240,245,246,273,274,275,276,277,278,279,280,281,33,282,283,284,285,286,287,288,289,290,253,291,292,293,294,295,296,297,298,299,254,300,301,302,303,304,305,306,307,308,255,309,310,311,312,313,314,315,316,317,256,318,320,321,322,323,324,325,326,327,328,329,330,331,332,259,333,334,335,336,337,338,339,340,341,342,343,344,345,346,347,348,349,350,260,351,352,353,354,355,356,357,358,359,261,82,228,229,230,360,361,362,363,364,365,366,367,368,114,217,218,223,224,225,234,235,369,370,371,372,373,374,375,376,377,100,185; lines docs/forced/1009d4b0.txt
void LsraProcessIntervals(tagFUNC *)
{
    tagLSRAPRIQ pending, active;
    Init(&pending, LsraSortStartPt);
    Init(&active, LsraSortEndPt);
    for (int cls = 0; cls < 3; ++cls) {
        Reset(&active);
        Reset(&pending);
        for (tagSYM *s = tls_0.state.symbols; s; s = s->next)
            if (RegClass<false>(s->type) == cls)
                Add<false>(&pending, s->interval);

        // A point kill uses the symbol slot as a link until its class is processed.
        tagLSRAINTERVAL **link = &tls_0.state.kills;
        for (tagLSRAINTERVAL *kill = *link; kill; ) {
            tagLSRAINTERVAL *next = kill->nextKill;
            if (RegClass<true>(tls_0.state.regs[kill->regId].type) == cls) {
                *link = next;
                kill->sym = 0;
                Add<false>(&pending, kill);
            } else {
                link = &kill->nextKill;
            }
            kill = next;
        }

        tagLSRAINTERVAL *first = LsraPriQPeekTop(&pending);
        if (!first)
            continue;
        tagBV *available = LsraRegInitAvail(first);
        for (tagLSRAINTERVAL *iv = LsraPriQGetTop(&pending); iv; iv = GetTop<false>(&pending)) {
            tagLSRAINTERVAL *old = active.count ? active.items[0] : 0;
            while (old && EndsBefore(old, iv)) {
                GetTop<true>(&active);
                SetBit(available, old->regId);
                old = LsraPriQPeekTop(&active);
            }

            if (iv->regId) {
                // Test the canonical register, then clear the interval's assigned register.
                if (!TestBit(available, tls_0.state.regs[iv->regId].base->number))
                    LsraSpillConflictingInterval(&active, iv, &pending);
                ClrBit(available, iv->regId);
                tls_0.state.regs[iv->regId].flags |= 0x10;
            } else {
                tagSBVNEXTPOS pos;
                if (SbvNextEx(available, &pos) == ~0UL) {
                    // The spill helper also inserts the new active interval.
                    LsraSpillAtInterval(&active, iv, &pending);
                    continue;
                }
                tagSYM *temp = MakeTmpReg(g_103fa330[RegClass<false>(iv->sym->type)]);
                unsigned long id = TakeRegister(available, temp);
                iv->regId = id;
                tls_0.state.regs[id].flags |= 0x10;
            }
            Add<true>(&active, iv);
        }
    }
}
