// build: ltcg
// Build the instruction scheduling dependency graph (dag.obj).
#include "accessors.h"      // CHECKED_READ
extern "C" void *__cdecl memset(void *, int, unsigned);
extern "C" unsigned char __cdecl _BitScanForward(unsigned long *, unsigned long);
#pragma intrinsic(_BitScanForward)

// The original loads these fields again for each test, also where two tests of one operand follow each other.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<class T> static __forceinline unsigned char Read_plainKind(T *p)
{
    __assume(p != 0);
    return p->kind;
}
// Tuple::get_kind, expanded in place: the byte is read here, and nothing that was read before the call is trusted after it.
template<class T> static __forceinline unsigned char Read_kind(T *p)
{
    unsigned char kind = p->kind;
    _ReadWriteBarrier();
    return kind;
}
CHECKED_READ(sym)
CHECKED_READ(reg)
CHECKED_READ(next)

struct tagBV;
struct StackSlot {
    char fill_0[0x18];
    int base;
};

struct tagSYM {
    unsigned typeBits;
    StackSlot *slot;
    unsigned char kind, flags;
    char fill_a[2];
    tagSYM *root;
    char fill_10[0x10];
    unsigned number;
    int width, offset, stackOffset;
    char fill_30[0x34];
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char fill_e[0xe];
    unsigned operandFlags;
    unsigned field_20;
    union { tagSYM *sym; tagBV *bv; };
    union { tagSYM *reg; int field_28; };
    unsigned field_2c;
    Tuple *src, *dst;

    unsigned char get_kind();
    static int __fastcall CmpIval(Tuple *, __int64);
    static int __fastcall IsAnnotation(Tuple *);
    static int __fastcall HasVolatileSrc(Tuple *);
    static int __fastcall HasVolatileDst(Tuple *);
};

struct tagDAGEDGE;

struct tagDAGNODE {
    tagDAGNODE *next, *prev;
    tagDAGEDGE *preds, *succs;
    char fill_10[0xc];
    Tuple *atom;
    unsigned field_20;
    unsigned short predCount, succCount, field_28;
    char fill_2a[0x10];
    unsigned short id;
    unsigned char latency, field_3d;
    unsigned short unit;
    union {
        unsigned char flags;
        struct {
            unsigned char field_40 : 2;
            unsigned char readsMemory : 1;
            unsigned char writesMemory : 1;
        };
    };
};

struct tagDAGEDGE {
    tagDAGEDGE *nextSucc, *nextPred;
    tagDAGNODE *from, *to;
    unsigned mode;
    unsigned short latency;
    unsigned char flags;
};

struct tagDAGGRAPH {
    tagDAGNODE *head, *tail;
    char fill_8[8];
    unsigned pool, nodeSize, edgeSize;
    tagDAGNODE *freeNodes;
    tagDAGEDGE *freeEdges;
    unsigned nodeCount, edgeCount;
};

struct tagDAGSYMLIST {
    tagSYM *sym;
    tagDAGNODE *node;
    tagDAGSYMLIST *next;
};

struct tagDAGMEMREFLIST {
    Tuple *operand;
    tagDAGNODE *node;
    tagDAGMEMREFLIST *next;
};

struct MemQueue {
    tagDAGMEMREFLIST *head, *tail;
};

struct Globals {
    char fill_0[0x398];
    unsigned char flags;
};

struct RegConfig {
    char fill_0[0x58];
    unsigned number;
};

// The sparse vector has 64-bit masks on four-byte boundaries. The x86
// iterator scans one 32-bit half at a time.
#pragma pack(push, 4)
union BitPair {
    struct { unsigned long low, high; };
    unsigned __int64 whole;
};

struct SparseBlock {
    unsigned long firstBit;
    BitPair bits;
    SparseBlock *next;
};
#pragma pack(pop)

struct DagState {
    char fill_0[0x684];
    tagDAGSYMLIST *freeSym;                     // 0x684
    tagDAGMEMREFLIST *freeMem;
    char fill_68c[0x850 - 0x68c];
    Globals *global;
    char fill_854[0xb9b4 - 0x854];
    SparseBlock *cursor;                        // 0xb9b4
    BitPair bits;
    char fill_b9c0[0xda30 - 0xb9c0];
    tagDAGGRAPH *graph;                         // 0xda30
    tagDAGNODE *entry, *exit, *control, *lastVolatile;
    unsigned index, nNodes, nEdges;
    void (__fastcall *nodeFn)(tagDAGNODE *);
    void (__fastcall *edgeFn)(tagDAGNODE *, tagDAGNODE *, tagDAGEDGE *, unsigned);
    tagDAGSYMLIST *refs, *refTail, *defs, *defTail;
    MemQueue reads, writes;
    int (__fastcall *unit)(Tuple *);
    int (__fastcall *latency)(tagDAGNODE *);
    char fill_da80[0xdccc - 0xda80];
    RegConfig *config;
    char fill_dcd0[0xebdc - 0xdcd0];
    int overlay;
    char fill_ebe0[0x113f4 - 0xebe0];
    tagSYM *regs;                               // 0x113f4
    char fill_113f8[0x11c48 - 0x113f8];
    short cpu;                                   // 0x11c48
};

__declspec(thread) DagState tls_0;
extern unsigned g_103e706c, g_103e7070;
extern const short g_1000648c[2];
extern const unsigned __int64 BIT_clear_masks[];

char *__fastcall getmem(unsigned, unsigned);
tagDAGEDGE *__fastcall DagMakeDep(tagDAGNODE *, tagDAGNODE *, unsigned);
tagDAGEDGE *__fastcall DagMakeOrUpdateDep(tagDAGNODE *, tagDAGNODE *, unsigned);
// Its flag argument is unused in this build. The original callers leave edx live.
void __fastcall DagMakeControlPoint(tagDAGNODE *, int);
void __fastcall DagMakeAntiOutputDeps(tagDAGNODE *, Tuple *, Tuple *);
void __fastcall DagMakeVolatileDep(tagDAGNODE *);
void __fastcall DagChkSymDefs(tagSYM *, tagDAGNODE *, unsigned, Tuple *);
void __fastcall DagChkSymRefs(tagSYM *, tagDAGNODE *, unsigned, Tuple *);
void __fastcall DagChkRegsetDefs(tagBV *, tagDAGNODE *, unsigned, Tuple *);
void __fastcall DagChkMemrefDefs(Tuple *, tagDAGNODE *, unsigned, Tuple *);
void __fastcall DagAddSymRef(tagSYM *, tagDAGNODE *);
void __fastcall DagAddSymDef(tagSYM *, tagDAGNODE *);
void __fastcall DagAddRegsetRef(tagBV *, tagDAGNODE *);
tagDAGSYMLIST *__fastcall DagGetSymListNode();
int __fastcall StkIsOverlayedWithAddrTakenSyms(tagSYM *);
int __fastcall GrgIsDummyGlobreg(tagSYM *);
tagSYM *__fastcall get_local_base_reg(Tuple *, long *);
int __fastcall ItfPartialInterf(Tuple *, Tuple *);
int __fastcall ItfTotalInterf(Tuple *, Tuple *);
int __fastcall ItfInterfVolatileFilter(Tuple *, Tuple *, Tuple *, Tuple *,
                                      int (__fastcall *)(Tuple *, Tuple *));
int __fastcall ItfSymsTotalInterf(tagSYM *, tagSYM *);
int __fastcall SchmdAgiStall(tagDAGEDGE *, tagSYM *);
int __fastcall SchAtomCCFlagStall(tagDAGEDGE *, tagSYM *);
int __fastcall SchAtomLoadToUseStall(tagDAGEDGE *, tagSYM *);
unsigned long __fastcall SbvNext(tagBV *);

enum Dependency {
    RegFlow = 1, RegAnti = 2, RegOutput = 4,
    MemFlow = 0x20, MemAnti = 0x40, MemOutput = 0x80,
    Control = 0x80000
};

// The thread's state through a checked accessor: the original tests a field (a callback, a free list, the
// register table) and then loads it again for the use.
static __forceinline DagState *State()
{
    DagState *state = &tls_0;
    __assume(state != 0);
    return state;
}

// ofDst: the list that is searched, the sources or the destinations of an instruction.
template<bool ofDst>
static __forceinline int HasMemory(Tuple *op)
{
    for (; op; op = op->next)
        if (op->kind == 6 || op->kind == 2)
            return 1;
    return 0;
}

// An empty node, from the graph's free list or from its pool.
static __forceinline tagDAGNODE *TakeNode(tagDAGGRAPH *g)
{
    tagDAGNODE *n = g->freeNodes;
    if (!n) {
        n = (tagDAGNODE *)getmem(g->pool, g->nodeSize);
    } else {
        g->freeNodes = n->next;
        memset(n, 0, g->nodeSize);
    }
    return n;
}

// The node goes to the end of the graph, for the instruction t or, without one, for the region's entry or exit.
// This and FINISH_NODE are macros: each of the three places has its own odds that the graph is empty and that a
// callback is set.
#define LINK_NODE(g, n, t) \
    (n)->prev = (g)->tail; \
    if (!(g)->head) \
        (g)->head = (n); \
    else \
        (g)->tail->next = (n); \
    (g)->tail = (n); \
    (n)->atom = (t); \
    (n)->id = (unsigned short)tls_0.index++

// The end of a node's construction.
#define FINISH_NODE(n, state) \
    (n)->predCount = 0; \
    (n)->succCount = 0; \
    (n)->field_28 = 0; \
    (n)->field_20 = 0; \
    if (tls_0.nodeFn) \
        (state)->nodeFn(n); \
    ++tls_0.nNodes

// A stand-in for the body in controlpoint.cpp. The whole-program build needs to see that `flag` is never read:
// it then leaves the argument out of every call.
__declspec(noinline) void __fastcall DagMakeControlPoint(tagDAGNODE *node, int flag)
{
    (void)flag;
    DagMakeOrUpdateDep(tls_0.control, node, Control);
    tls_0.control = node;
    node->flags |= 0x20;
}

// The whole-program build needs the bodies of these two: it then knows which registers they leave alone.
__declspec(noinline) unsigned char Tuple::get_kind()
{
    unsigned char k = kind;
    _ReadWriteBarrier();
    return k;
}

// closing: the edge closes an open path at a control point, so from has no successor yet.
template<unsigned mode, bool closing>
static __forceinline tagDAGEDGE *NewEdge(tagDAGNODE *from, tagDAGNODE *to)
{
    tagDAGGRAPH *g = tls_0.graph;
    tagDAGEDGE *e = g->freeEdges;
    if (!e) {
        e = (tagDAGEDGE *)getmem(g->pool, g->edgeSize);
    } else {
        g->freeEdges = e->nextSucc;
        e->nextSucc = 0;
        e->nextPred = 0;
    }
    e->from = from;
    e->to = to;
    tagDAGEDGE *s = from->succs;
    if (!s) {
        from->succs = e;
    } else {
        tagDAGEDGE *cur;
        for (cur = s; cur->nextSucc != 0; cur = cur->nextSucc)
            ;
        cur->nextSucc = e;
    }
    tagDAGEDGE *p = to->preds;
    if (!p) {
        to->preds = e;
    } else {
        for (; p->nextPred != 0; p = p->nextPred)
            ;
        p->nextPred = e;
    }
    e->flags &= 0xa0;
    e->mode = mode;
    e->latency = 0;
    ++from->succCount;
    ++to->predCount;
    ++tls_0.nEdges;
    if (tls_0.edgeFn)
        (mode == Control && !closing ? &tls_0 : State())->edgeFn(from, to, e, mode);
    return e;
}

// The edge from `from` to `to`, if there is one. mode and ofSet only tell the uses apart: each has a profile of its own.
template<unsigned mode, bool ofSet>
static __forceinline tagDAGEDGE *FindEdge(tagDAGNODE *from, tagDAGNODE *to)
{
    tagDAGEDGE *e = to->preds;
    while (e && e->from != from)
        e = e->nextPred;
    return e;
}

// A macro, for the same reason as the tests below.
#define FREE_SYMBOLS(head) \
    for (tagDAGSYMLIST *q = head, *next; q; q = next) { \
        next = q->next; \
        q->next = tls_0.freeSym; \
        tls_0.freeSym = q; \
    } \
    head = 0

static __forceinline void FreeMemoryRefs(MemQueue &q)
{
    MemQueue copy = q;
    if (copy.head) {
        copy.tail->next = tls_0.freeMem;
        tls_0.freeMem = copy.head;
    }
    q.tail = 0;
    q.head = 0;
}

// A constant result can remove a flow dependency but still needs anti/output edges.
static __forceinline bool IndependentOfSources(Tuple *t)
{
    int differs;
    switch (t->opcode) {
    case 0x16d: {
        Tuple *s = t->src;
        if (s->kind != 1 || Read_kind(Read_next(s)) != 7)
            return false;
        differs = Tuple::CmpIval(Read_next(s), -1);
        break;
    }
    case 0x2b5: case 0x2b6: case 0x2b7: case 0x3e8: case 0x3e9: {
        Tuple *s = t->src;
        if (s->kind != 1 || Read_kind(Read_next(s)) != 1 || s->reg != Read_next(s)->reg)
            return false;
        differs = GrgIsDummyGlobreg(s->reg);
        break;
    }
    default:
        return false;
    }
    return !differs;
}

// The number of an operand's register, and that of the register the configuration sets apart.
static __forceinline unsigned RegisterNumber(tagSYM *reg) { return reg->number; }
static __forceinline unsigned ConfigNumber() { return State()->config->number; }

// Macros: each use of these tests has its own profile.
#define DEFINES_SPECIAL_REGISTER(dst) \
    ((dst) && (dst)->kind == 1 && (dst)->reg && (dst)->reg->kind == 1 && \
     State()->config->number && RegisterNumber(Read_reg(dst)) == ConfigNumber())
#define ON_STACK(s) ((s)->kind == 3 || (s)->kind == 4 || (s)->kind == 5 || (s)->kind == 6)

// The symbol of an operand in memory is a local variable, a parameter or a spill slot.
#define TRACK_BY_SYMBOL(op, sym) \
    (IS_LOCAL(op) && !((sym)->flags & 2) && \
     (!tls_0.overlay || !StkIsOverlayedWithAddrTakenSyms(sym)))
#define IS_LOCAL(op) (Read_sym(op)->kind == 3 || Read_sym(op)->kind == 4 || Read_sym(op)->kind == 5)

// Where a symbol lies in the frame, seen from its root. The arguments only tell the uses apart, as in FindEdge.
template<unsigned mode, bool ofSet, bool second>
static __forceinline int StackPosition(tagSYM *s)
{
    int base = s->kind == 3 ? s->root->stackOffset : s->root->slot->base;
    return base + (s->offset - s->root->offset);
}

// b lies inside a. The body belongs to syminterf.cpp.
__declspec(noinline) int __fastcall ItfSymsTotalInterf(tagSYM *a, tagSYM *b)
{
    if (a->root == b->root)
        return a->offset <= b->offset && a->width + a->offset >= b->width + b->offset;
    if (!tls_0.overlay)
        return 0;
    unsigned char kindA = a->kind;
    if (kindA != 4 && kindA != 3 && kindA != 5 && kindA != 6)
        return 0;
    unsigned char kindB = b->kind;
    if (kindB != 4 && kindB != 5 && kindB != 3 && kindB != 6)
        return 0;
    int offsetA = StackPosition<0, false, false>(a);
    int offsetB = StackPosition<0, false, true>(b);
    return offsetA <= offsetB && b->width + offsetB <= a->width + offsetA;
}

// Only overlaid locals can alias across different symbol roots.
template<unsigned mode, bool ofSet>
static __forceinline bool Intersects(tagSYM *a, tagSYM *b)
{
    if (a->root == b->root)
        return a == b || (a->offset < b->width + b->offset && b->offset < a->width + a->offset);
    if (!tls_0.overlay || !ON_STACK(a) || !ON_STACK(b))
        return false;
    int loA = StackPosition<mode, ofSet, false>(a);
    int loB = StackPosition<mode, ofSet, true>(b);
    return loA < b->width + loB && loB < a->width + loA;
}

static __forceinline tagSYM *ConditionCodes()
{
    return &State()->regs[0x161];
}

// The bodies of this one and of Tuple::get_kind and ItfSymsTotalInterf belong to other files of the unit's build;
// the whole-program build reads from them which registers each leaves alone.
__declspec(noinline) int __fastcall SchAtomCCFlagStall(tagDAGEDGE *e, tagSYM *reg)
{
    return reg->root == ConditionCodes() && e->to->atom->kind != 0x11;
}

// Can a later definition overwrite the condition codes before the next use?
static __forceinline bool PseudoCCDef(Tuple *d, Tuple *t, Tuple *last)
{
    if (d->reg != ConditionCodes() || d->sym != ConditionCodes())
        return false;
    for (Tuple *q = t->next; q && q != last->next && (q->flags & 1) && Read_kind(q) != 0x11;
         q = q->next) {
        for (Tuple *s = q->src; s; s = s->next)
            if (Read_kind(s) == 1 && s->reg->root == ConditionCodes())
                return false;
        for (Tuple *w = q->dst; w; w = w->next)
            if (Read_kind(w) == 1 && w->reg->root == ConditionCodes())
                return true;
    }
    return false;
}

template<bool ofSet>
static __forceinline void CheckRegOutput(tagSYM *reg, tagDAGNODE *n, Tuple *t)
{
    for (tagDAGSYMLIST *p = tls_0.defs; p; p = p->next) {
        if (!Intersects<RegOutput, ofSet>(p->sym, reg))
            continue;
        tagDAGNODE *from = p->node;
        tagDAGEDGE *e = FindEdge<RegOutput, ofSet>(from, n);
        if (e)
            e->mode |= RegOutput;
        else
            e = DagMakeDep(from, n, RegOutput);
        int delay = g_1000648c[tls_0.cpu];
        if (delay > e->latency)
            e->latency = (unsigned short)delay;
        if (reg->root == ConditionCodes())
            continue;
        if ((reg->typeBits == g_103e706c || reg->typeBits == g_103e7070) &&
            (t->kind == 0x11 || t->kind == 0xf))
            break;
        if (ItfSymsTotalInterf(p->sym, reg))
            break;
    }
}

template<bool ofSet>
static __forceinline void CheckRegAnti(tagSYM *reg, tagDAGNODE *n)
{
    for (tagDAGSYMLIST *p = tls_0.refs; p; p = p->next) {
        if (!Intersects<RegAnti, ofSet>(p->sym, reg))
            continue;
        tagDAGNODE *from = p->node;
        tagDAGEDGE *e = FindEdge<RegAnti, ofSet>(from, n);
        if (e)
            e->mode |= RegAnti;
        else
            e = ofSet ? DagMakeDep(from, n, RegAnti) : NewEdge<RegAnti, false>(from, n);
    }
}

// SbvNext initializes the cursor. Subsequent iterations consume its cached bits.
static __forceinline unsigned long NextBit()
{
    if (!(tls_0.bits.low | tls_0.bits.high)) {
        if (!tls_0.cursor)
            return ~0UL;
        tls_0.cursor = State()->cursor->next;
        if (!tls_0.cursor)
            return ~0UL;
        tls_0.bits = State()->cursor->bits;
    }
    unsigned long word = tls_0.bits.low;
    unsigned long add;
    if (word) {
        add = 0;
    } else {
        add = 32;
        word = tls_0.bits.high;
    }
    unsigned long next;
    unsigned long bit;
    if (_BitScanForward(&bit, word)) {
        bit += add;
        next = tls_0.cursor->firstBit + bit;
        tls_0.bits.whole &= BIT_clear_masks[next & 63];
    } else {
        next = ~0UL;
    }
    return next;
}

template<unsigned mode>
static __forceinline int PartialInterference(Tuple *a, Tuple *prev, Tuple *b, Tuple *t)
{
    if (Read_plainKind(a) == 11 && (a->operandFlags & 0x100) &&
        (Read_plainKind(b) != 11 || !(b->operandFlags & 0x100))) {
        if (!Tuple::HasVolatileSrc(prev))
            return 0;
    } else if (Read_plainKind(b) == 11 && (b->operandFlags & 0x100) &&
               (Read_plainKind(a) != 11 || !(a->operandFlags & 0x100))) {
        if (!Tuple::HasVolatileDst(t))
            return 0;
    }
    return ItfPartialInterf(a, b);
}

static __forceinline void AddRegister(tagDAGSYMLIST *&head, tagSYM *reg, tagDAGNODE *n)
{
    tagDAGSYMLIST *p;
    if (State()->freeSym) {
        p = State()->freeSym;
        tls_0.freeSym = p->next;
    } else {
        p = (tagDAGSYMLIST *)getmem(5, sizeof(*p));
    }
    p->next = 0;
    p->next = head;
    head = p;
    p->node = n;
    p->sym = reg;
}

static __forceinline void AddMemoryRef(MemQueue &q, Tuple *op, tagDAGNODE *n)
{
    tagDAGMEMREFLIST *p;
    if (State()->freeMem) {
        p = State()->freeMem;
        tls_0.freeMem = p->next;
    } else {
        p = (tagDAGMEMREFLIST *)getmem(5, sizeof(*p));
    }
    p->next = 0;
    p->node = n;
    p->operand = op;
    p->next = q.head;
    q.head = p;
    _ReadWriteBarrier();
    if (!q.tail)
        q.tail = p;
}

// Even a destination reads its address register. Record these accesses only
// after both checks so the current instruction cannot depend on itself.
// @ 0x100e29e0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,486,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,379,49,51,546,52,53,54,55,56,57,58,59,60,61,62,63,64,65,50,66,67,68,69,70,71,72,231,73,74,75,76,77,78,79,80,191,81,82,83,84,85,86,87,88,253,89,90,321,91,92,93,94,95,454,96,97,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,342,114,115,116,117,118,98,119,120,121,122,123,124,125,126,139,127,128,129,130,131,132,133,134,135,136,137,392,138,140,591,141,142,143,144,145,146,147,273,272,148,149,150,151,152,153,155,156,157,158,159,160,161,163,164,165,166,595,167,168,411,169,170,171,172,173,174,175,176,177,178,179,180,579,181,182,183,184,185,186,187,188,189,582,190,192,193,194,195,196,197,198,199,200,201,202,203,204,205,206,207,208,209,210,211,212,213,214,215,216,217,218,219,220,221,222,223,224,225,226,227,228,229,230,232,233,234,529,240,235,236,237,238,239,241,242,243,244,245,246,247,248,249,250,251,252,254,255,256,257,258,259,260,261,262,263,264,265,266,267,268,269,270,271,274,275,276,277,278,279,280,281,302,282,283,284,285,286,287,288,290,291,558,292,293,294,295,296,297,298,299,300,561,301,303,304,289,306,307,308,309,310,311,312,313,419,314,315,316,317,318,319,320,322,323,324,325,326,570,327,328,329,330,331,332,333,334,335,336,337,338,339,340,341,343,344,345,346,305,347,362,348,349,350,351,352,353,354,355,357,439,358,359,360,361,364,443,365,366,367,368,446,369,370,371,372,373,374,375,376,363,377,378,380,381,382,383,384,385,386,388,389,505,390,391,393,395,394,396,397,398,399,400,401,402,405,406,407,408,409,517,410~,412,413,414,416,415,417,418,420,421,477,422,423,424,481,425,426,427,428,484,429,430,431,432,433,434,435,436,404,437,438,440,441,442,444,445,465,447,448,449,450,451,452,453~,455,403,456,457,458,459,460,461,462,464,466,467,469,468~,470,471,472,473,475,476,478,479,480,482,483,485,487,488,489,490,491,493,494,495,496,497,498,500,502,503,504,506,499,509,507,501,510,508,511,512,513,514,515,516,518,519,520,521,522,523,524,525,526,527,528,530/531,532,533,534,535,536,537,474,538,539,540,541,542,543,544,545,547,548,549,492,550,551,552,553,554,555,556,557,559,560,387,562,563,564,565,566,567,568,569,463,571,572,573,574,575,576,577,578,580,581,356,583,584,585,586,587,588,589,590,154,592,593,594,596,597,598,599,162,600,601,602; lines docs/forced/100e29e0.txt
void __fastcall DagBuildGraph(tagDAGGRAPH *graph, Tuple *first, Tuple *last)
{
    tls_0.graph = graph;
    tls_0.defs = 0;
    tls_0.defTail = 0;
    tls_0.refs = 0;
    tls_0.refTail = 0;
    tls_0.index = 0;
    tls_0.nNodes = 0;
    tls_0.nEdges = 0;
    tagDAGGRAPH *dag = tls_0.graph;
    tagDAGNODE *entry = TakeNode(dag);
    LINK_NODE(dag, entry, 0);
    entry->latency = 0;
    FINISH_NODE(entry, State());
    tls_0.entry = entry;
    tls_0.control = State()->entry;
    tls_0.entry->flags |= 0x20;
    tls_0.lastVolatile = 0;

    for (Tuple *t = first; t != last->next; t = t->next) {
        tagDAGGRAPH *g = tls_0.graph;
        tagDAGNODE *n = TakeNode(g);
        LINK_NODE(g, n, t);
        if (t && (t->flags & 1)) {
            n->readsMemory = HasMemory<false>(t->src);
            n->writesMemory = HasMemory<true>(t->dst);
            n->unit = (unsigned short)tls_0.unit(t);
            n->latency = (unsigned char)tls_0.latency(n);
            n->flags &= ~0x10;
        } else {
            n->latency = 0;
        }
        FINISH_NODE(n, State());
        switch (t->kind) {
        case 0xf: case 0x11: case 0x13: case 0x14:
        case 0x17: case 0x18: case 0x19: case 0x1a:
            if ((t->kind == 0x14 && t->opcode == 0x58f) || t->opcode == 0x577)
                break;
            // Close every outstanding path, then clear the dependency histories.
            for (tagDAGNODE *p = tls_0.control; p; p = p->next) {
                if (!p->succs && p != n)
                    NewEdge<Control, true>(p, n);
            }
            if (n->atom && Read_kind(n->atom) == 0x1a &&
                tls_0.control->atom && Read_kind(tls_0.control->atom) == 0x1a)
                DagMakeOrUpdateDep(tls_0.control, n, Control);
            tls_0.control = n;
            n->flags |= 0x20;
            FREE_SYMBOLS(tls_0.refs);
            FREE_SYMBOLS(tls_0.defs);
            FreeMemoryRefs(tls_0.reads);
            FreeMemoryRefs(tls_0.writes);
            break;
        case 0x15:
            DagMakeControlPoint(n, 0);
            break;
        case 0x16:
            if (t->opcode != 0x59e || Tuple::IsAnnotation(t))
                DagMakeControlPoint(n, 0);
            break;
        }
        if (t->opcode == 0x51b ||
            ((t->flags & 1) && (DEFINES_SPECIAL_REGISTER(t->dst) ||
             t->opcode == 0xfa || t->opcode == 0x1f || t->opcode == 0x29a))) {
            DagMakeControlPoint(n, 0);
            continue;
        }
        if (!(t->flags & 1))
            continue;

        if (IndependentOfSources(t)) {
            DagMakeAntiOutputDeps(n, t, last);
        } else {
            for (Tuple *s = t->src; s; s = s->next) {
                switch (s->kind) {
                case 1:
                    if (s->reg && s->reg->kind != 2) {
                        tagSYM *reg = s->reg;
                        for (tagDAGSYMLIST *p = tls_0.defs; p; p = p->next) {
                            if (!Intersects<RegFlow, false>(p->sym, reg))
                                continue;
                            tagDAGNODE *from = p->node;
                            tagDAGEDGE *e = FindEdge<RegFlow, false>(from, n);
                            if (e)
                                e->mode |= RegFlow;
                            else
                                e = NewEdge<RegFlow, false>(from, n);
                            tagDAGNODE *producer = e->from;
                            int delay = producer->latency;
                            if (tls_0.global->flags & 0x40) {
                                int loadStall = SchAtomLoadToUseStall(e, reg);
                                int flagStall = SchAtomCCFlagStall(e, reg) + delay;
                                delay = flagStall + loadStall;
                            }
                            delay += SchmdAgiStall(e, reg);
                            if (producer->atom->opcode == 0x517)
                                e->latency = 0;
                            else if (delay > e->latency)
                                e->latency = (unsigned short)delay;
                            if ((reg->typeBits == g_103e706c || reg->typeBits == g_103e7070) &&
                                (t->get_kind() == 0x11 || t->get_kind() == 0xf))
                                break;
                            if (ItfSymsTotalInterf(p->sym, reg))
                                break;
                        }
                        break;
                    }
                    // no real register, use the symbol instead: fall through
                case 2: {
                    tagSYM *sym = s->sym;
                    if (TRACK_BY_SYMBOL(s, sym)) {
                        DagChkSymDefs(sym, n, MemFlow, t);
                        break;
                    }
                    // fall through
                }
                case 6: case 11:
                    for (tagDAGMEMREFLIST *p = tls_0.writes.head; p; p = p->next) {
                        if (s->get_kind() == 6 && s->field_28 == 2)
                            break;
                        if (s->get_kind() == 2 &&
                            ItfInterfVolatileFilter(p->operand, p->node->atom, s, t, ItfTotalInterf)) {
                            DagMakeOrUpdateDep(p->node, n, MemFlow);
                            break;
                        }
                        Tuple *a = p->operand;
                        if ((a->operandFlags & 0x2000) && (s->get_kind() != 6 || s->field_28 != 3))
                            DagMakeOrUpdateDep(p->node, n, MemFlow);
                        else if (PartialInterference<MemFlow>(a, p->node->atom, s, t)) {
                            tagDAGNODE *from = p->node;
                            tagDAGEDGE *e = FindEdge<MemFlow, false>(from, n);
                            if (e)
                                e->mode |= MemFlow;
                            else
                                DagMakeDep(from, n, MemFlow);
                        }
                    }
                    break;
                case 10:
                    DagChkRegsetDefs(s->bv, n, RegFlow, t);
                    break;
                case 3: case 4: case 5: case 7: case 8:
                    break;
                default:
                    // The table has no range guard and slot 9 is empty.
                    __assume(0);
                }
            }
            for (Tuple *d = t->dst; d; d = d->next) {
                switch (Read_kind(d)) {
                case 1: {
                    tagSYM *reg = d->reg;
                    if (reg && reg->kind != 2) {
                        if (!PseudoCCDef(d, t, last))
                            CheckRegOutput<false>(reg, n, t);
                        CheckRegAnti<false>(d->reg, n);
                        break;
                    }
                }
                    // no real register, use the symbol instead: fall through
                case 2: {
                    tagSYM *sym = d->sym;
                    if (TRACK_BY_SYMBOL(d, sym)) {
                        DagChkSymDefs(sym, n, MemOutput, t);
                        DagChkSymRefs(d->sym, n, MemAnti, t);
                        break;
                    }
                    // fall through
                }
                case 6: case 11:
                    DagChkMemrefDefs(d, n, MemOutput, t);
                    for (tagDAGMEMREFLIST *p = tls_0.reads.head; p; p = p->next) {
                        if (((d->operandFlags & 0x2000) && (p->operand->kind != 6 || p->operand->field_28 != 3)) ||
                            PartialInterference<MemOutput>(p->operand, p->node->atom, d, t)) {
                            tagDAGNODE *from = p->node;
                            tagDAGEDGE *e = FindEdge<MemAnti, false>(from, n);
                            if (e)
                                e->mode |= MemAnti;
                            else
                                DagMakeDep(from, n, MemAnti);
                        }
                    }
                    break;
                case 10:
                    for (unsigned long i = SbvNext(d->bv); i != ~0UL; i = NextBit())
                        CheckRegOutput<true>(&tls_0.regs[i], n, t);
                    for (unsigned long i = SbvNext(d->bv); i != ~0UL; i = NextBit())
                        CheckRegAnti<true>(&tls_0.regs[i], n);
                    break;
                case 3: case 4: case 5: case 7: case 8:
                    break;
                default:
                    // The table has no range guard and slot 9 is empty.
                    __assume(0);
                }
            }
        }
        switch (t->opcode) {
        case 0x18: case 0x4f0:
            DagMakeControlPoint(n, 0);
            break;
        case 0x3eb:
            DagMakeControlPoint(n, 0);
            break;
        case 0x4f2: case 0x4f3:
            DagMakeControlPoint(n, 0);
            break;
        }

        int isVolatile = 0;
        for (Tuple *op = t->src; op; op = op->next) {
            switch (op->kind) {
            case 1:
                if (op->reg && op->reg->kind != 2) {
                    AddRegister(tls_0.refs, op->reg, n);
                    break;
                }
                // no real register, use the symbol instead: fall through
            case 2: {
                isVolatile |= (op->operandFlags >> 8) & 1;
                if (ON_STACK(Read_sym(op))) {
                    tagSYM *base = get_local_base_reg(op, 0);
                    if (base) {
                        tagDAGSYMLIST *p = DagGetSymListNode();
                        p->next = tls_0.refs;
                        tls_0.refs = p;
                        p->node = n;
                        p->sym = base;
                    }
                }
                tagSYM *sym = op->sym;
                if (TRACK_BY_SYMBOL(op, sym)) {
                    DagAddSymRef(sym, n);
                    break;
                }
                // fall through
            }
            case 6:
                isVolatile |= (op->operandFlags >> 8) & 1;
                // fall through
            case 11:
                AddMemoryRef(tls_0.reads, op, n);
                break;
            case 10:
                DagAddRegsetRef(op->bv, n);
                break;
            case 3: case 4: case 5: case 7: case 8:
                break;
            default:
                // The table has no range guard and slot 9 is empty.
                __assume(0);
            }
        }
        for (Tuple *op = t->dst; op; op = op->next) {
            switch (op->kind) {
            case 1:
                if (op->reg && op->reg->kind != 2) {
                    AddRegister(tls_0.defs, op->reg, n);
                    break;
                }
                // no real register, use the symbol instead: fall through
            case 2: {
                isVolatile |= (op->operandFlags >> 8) & 1;
                if (ON_STACK(Read_sym(op))) {
                    tagSYM *base = get_local_base_reg(op, 0);
                    if (base)
                        DagAddSymRef(base, n);
                }
                tagSYM *sym = op->sym;
                if (TRACK_BY_SYMBOL(op, sym)) {
                    DagAddSymDef(sym, n);
                    break;
                }
                // fall through
            }
            case 6:
                isVolatile |= (op->operandFlags >> 8) & 1;
                // fall through
            case 11:
                AddMemoryRef(tls_0.writes, op, n);
                break;
            case 10:
                for (unsigned long i = SbvNext(op->bv); i != ~0UL; i = NextBit())
                    AddRegister(tls_0.defs, &tls_0.regs[i], n);
                break;
            case 3: case 4: case 5: case 7: case 8:
                break;
            default:
                // The table has no range guard and slot 9 is empty.
                __assume(0);
            }
        }
        if (!n->preds)
            NewEdge<Control, false>(tls_0.control, n);
        if (isVolatile)
            DagMakeVolatileDep(n);
    }

    tagDAGGRAPH *g = tls_0.graph;
    tagDAGNODE *exitNode = TakeNode(g);
    LINK_NODE(g, exitNode, 0);
    exitNode->latency = 0;
    FINISH_NODE(exitNode, &tls_0);
    tls_0.exit = exitNode;
    DagMakeControlPoint(tls_0.exit, 0);
    tls_0.graph->head = tls_0.entry;
    tls_0.graph->tail = tls_0.exit;
    tls_0.graph->nodeCount = tls_0.nNodes;
    tls_0.graph->edgeCount = tls_0.nEdges;
}
