// build: /O2
// Build the instruction scheduling dependency graph (dag.obj).
#include "accessors.h"      // CHECKED_READ
extern "C" void *__cdecl memset(void *, int, unsigned);
extern "C" unsigned char __cdecl _BitScanForward(unsigned long *, unsigned long);
#pragma intrinsic(_BitScanForward)

// The original loads these fields again for each test, also where two tests of one operand follow each other.
CHECKED_READ(kind)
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

extern __declspec(thread) DagState tls_0;
extern unsigned g_103e706c, g_103e7070;
extern short g_1000648c[];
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

static __forceinline int HasMemory(Tuple *op)
{
    for (; op; op = op->next)
        if (op->kind == 6 || op->kind == 2)
            return 1;
    return 0;
}

static __forceinline tagDAGNODE *AppendNode(tagDAGGRAPH *g, Tuple *t)
{
    tagDAGNODE *n = g->freeNodes;
    if (n) {
        g->freeNodes = n->next;
        memset(n, 0, g->nodeSize);
    } else {
        n = (tagDAGNODE *)getmem(g->pool, g->nodeSize);
    }
    n->prev = g->tail;
    if (!g->head)
        g->head = n;
    else
        g->tail->next = n;
    g->tail = n;
    n->atom = t;
    n->id = (unsigned short)tls_0.index++;
    if (t && (t->flags & 1)) {
        n->readsMemory = HasMemory(t->src);
        n->writesMemory = HasMemory(t->dst);
        n->unit = (unsigned short)tls_0.unit(t);
        n->latency = (unsigned char)tls_0.latency(n);
        n->flags &= ~0x10;
    } else {
        n->latency = 0;
    }
    n->predCount = 0;
    n->succCount = 0;
    n->field_28 = 0;
    n->field_20 = 0;
    if (tls_0.nodeFn)
        State()->nodeFn(n);
    ++tls_0.nNodes;
    return n;
}

static __forceinline tagDAGEDGE *NewEdge(tagDAGNODE *from, tagDAGNODE *to, unsigned mode)
{
    tagDAGGRAPH *g = tls_0.graph;
    tagDAGEDGE *e = g->freeEdges;
    if (e) {
        g->freeEdges = e->nextSucc;
        e->nextSucc = 0;
        e->nextPred = 0;
    } else {
        e = (tagDAGEDGE *)getmem(g->pool, g->edgeSize);
    }
    e->from = from;
    e->to = to;
    tagDAGEDGE *s = from->succs;
    if (!s) {
        from->succs = e;
    } else {
        for (tagDAGEDGE *next; (next = s->nextSucc) != 0; )
            s = next;
        s->nextSucc = e;
    }
    tagDAGEDGE *p = to->preds;
    if (!p) {
        to->preds = e;
    } else {
        for (tagDAGEDGE *next; (next = p->nextPred) != 0; )
            p = next;
        p->nextPred = e;
    }
    e->flags &= 0xa0;
    e->mode = mode;
    e->latency = 0;
    ++from->succCount;
    ++to->predCount;
    ++tls_0.nEdges;
    if (tls_0.edgeFn)
        State()->edgeFn(from, to, e, mode);
    return e;
}

static __forceinline tagDAGEDGE *FindEdge(tagDAGNODE *from, tagDAGNODE *to)
{
    tagDAGEDGE *e = to->preds;
    while (e && e->from != from)
        e = e->nextPred;
    return e;
}

// The compiler expands edge allocation at the common register checks only.
template<bool expand>
static __forceinline tagDAGEDGE *UpdateEdge(tagDAGNODE *from, tagDAGNODE *to, unsigned mode)
{
    tagDAGEDGE *e = FindEdge(from, to);
    if (e) {
        e->mode |= mode;
        return e;
    }
    return expand ? NewEdge(from, to, mode) : DagMakeDep(from, to, mode);
}

static __forceinline void FreeSymbols(tagDAGSYMLIST *&head)
{
    for (tagDAGSYMLIST *p = head, *next; p; p = next) {
        next = p->next;
        p->next = tls_0.freeSym;
        tls_0.freeSym = p;
    }
    head = 0;
}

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

static __forceinline void CheckControl(tagDAGNODE *n, Tuple *t)
{
    switch (t->kind) {
    case 0xf: case 0x11: case 0x13: case 0x14:
    case 0x17: case 0x18: case 0x19: case 0x1a:
        if ((t->kind == 0x14 && t->opcode == 0x58f) || t->opcode == 0x577)
            break;
        // Close every outstanding path, then clear the dependency histories.
        for (tagDAGNODE *p = tls_0.control; p; p = p->next) {
            if (!p->succs && p != n)
                NewEdge(p, n, Control);
        }
        if (n->atom && Read_kind(n->atom) == 0x1a &&
            tls_0.control->atom && Read_kind(tls_0.control->atom) == 0x1a)
            DagMakeOrUpdateDep(tls_0.control, n, Control);
        tls_0.control = n;
        n->flags |= 0x20;
        FreeSymbols(tls_0.refs);
        FreeSymbols(tls_0.defs);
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
}

static __forceinline bool DefinesSpecialRegister(Tuple *dst)
{
    return dst && dst->kind == 1 && dst->reg && dst->reg->kind == 1 &&
           State()->config->number && Read_reg(dst)->number == State()->config->number;
}

// A constant result can remove a flow dependency but still needs anti/output edges.
static __forceinline bool IndependentOfSources(Tuple *t)
{
    switch (t->opcode) {
    case 0x16d: {
        Tuple *s = t->src;
        return s->kind == 1 && Read_kind(Read_next(s)) == 7 && !Tuple::CmpIval(Read_next(s), -1);
    }
    case 0x2b5: case 0x2b6: case 0x2b7: case 0x3e8: case 0x3e9: {
        Tuple *s = t->src;
        return s->kind == 1 && Read_kind(Read_next(s)) == 1 && s->reg == Read_next(s)->reg &&
               !GrgIsDummyGlobreg(s->reg);
    }
    }
    return false;
}

static __forceinline bool OnStack(tagSYM *s)
{
    return s->kind == 3 || s->kind == 4 || s->kind == 5 || s->kind == 6;
}

// The symbol of an operand in memory is a local variable, a parameter or a spill slot.
static __forceinline bool IsLocalOperand(Tuple *op)
{
    return Read_sym(op)->kind == 3 || Read_sym(op)->kind == 4 || Read_sym(op)->kind == 5;
}

static __forceinline bool TrackBySymbol(Tuple *op)
{
    return IsLocalOperand(op) && !(Read_sym(op)->flags & 2) &&
           (!tls_0.overlay || !StkIsOverlayedWithAddrTakenSyms(Read_sym(op)));
}

static __forceinline int StackPosition(tagSYM *s)
{
    int base = s->kind == 3 ? s->root->stackOffset : s->root->slot->base;
    return base + (s->offset - s->root->offset);
}

// Only overlaid locals can alias across different symbol roots.
static __forceinline bool Intersects(tagSYM *a, tagSYM *b)
{
    if (a->root == b->root)
        return a == b || (a->offset < b->width + b->offset && b->offset < a->width + a->offset);
    if (!tls_0.overlay || !OnStack(a) || !OnStack(b))
        return false;
    int loA = StackPosition(a);
    int loB = StackPosition(b);
    return loA < b->width + loB && loB < a->width + loA;
}

static __forceinline void CheckRegFlow(tagSYM *reg, tagDAGNODE *n, Tuple *t)
{
    for (tagDAGSYMLIST *p = tls_0.defs; p; p = p->next) {
        if (!Intersects(p->sym, reg))
            continue;
        tagDAGEDGE *e = UpdateEdge<true>(p->node, n, RegFlow);
        tagDAGNODE *from = e->from;
        int delay = from->latency;
        if (tls_0.global->flags & 0x40) {
            int loadStall = SchAtomLoadToUseStall(e, reg);
            delay += SchAtomCCFlagStall(e, reg) + loadStall;
        }
        delay += SchmdAgiStall(e, reg);
        if (from->atom->opcode == 0x517)
            e->latency = 0;
        else if (delay > e->latency)
            e->latency = (unsigned short)delay;
        if ((reg->typeBits == g_103e706c || reg->typeBits == g_103e7070) &&
            (t->get_kind() == 0x11 || t->get_kind() == 0xf))
            break;
        if (ItfSymsTotalInterf(p->sym, reg))
            break;
    }
}

static __forceinline tagSYM *ConditionCodes()
{
    return &State()->regs[0x161];
}

// Can a later definition overwrite the condition codes before the next use?
static __forceinline bool PseudoCCDef(Tuple *d, Tuple *t, Tuple *last)
{
    if (d->reg != ConditionCodes() || d->sym != ConditionCodes())
        return false;
    for (Tuple *q = t->next; q && q != last->next && (q->flags & 1) && q->kind != 0x11;
         q = q->next) {
        for (Tuple *s = q->src; s; s = s->next)
            if (s->kind == 1 && s->reg->root == ConditionCodes())
                return false;
        for (Tuple *w = q->dst; w; w = w->next)
            if (w->kind == 1 && w->reg->root == ConditionCodes())
                return true;
    }
    return false;
}

static __forceinline void CheckRegOutput(tagSYM *reg, tagDAGNODE *n, Tuple *t)
{
    for (tagDAGSYMLIST *p = tls_0.defs; p; p = p->next) {
        if (!Intersects(p->sym, reg))
            continue;
        tagDAGEDGE *e = UpdateEdge<false>(p->node, n, RegOutput);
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

template<bool expand>
static __forceinline void CheckRegAnti(tagSYM *reg, tagDAGNODE *n)
{
    for (tagDAGSYMLIST *p = tls_0.refs; p; p = p->next)
        if (Intersects(p->sym, reg))
            UpdateEdge<expand>(p->node, n, RegAnti);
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
        tls_0.bits = tls_0.cursor->bits;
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

static __forceinline int PartialInterference(Tuple *a, Tuple *prev, Tuple *b, Tuple *t)
{
    if (Read_kind(a) == 11 && (a->operandFlags & 0x100) &&
        (Read_kind(b) != 11 || !(b->operandFlags & 0x100))) {
        if (!Tuple::HasVolatileSrc(prev))
            return 0;
    } else if (Read_kind(b) == 11 && (b->operandFlags & 0x100) &&
               (Read_kind(a) != 11 || !(a->operandFlags & 0x100))) {
        if (!Tuple::HasVolatileDst(t))
            return 0;
    }
    return ItfPartialInterf(a, b);
}

static __forceinline void CheckMemFlow(Tuple *s, tagDAGNODE *n, Tuple *t)
{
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
        else if (PartialInterference(a, p->node->atom, s, t))
            UpdateEdge<false>(p->node, n, MemFlow);
    }
}

static __forceinline void CheckMemAnti(Tuple *d, tagDAGNODE *n, Tuple *t)
{
    for (tagDAGMEMREFLIST *p = tls_0.reads.head; p; p = p->next) {
        Tuple *a = p->operand;
        if (((d->operandFlags & 0x2000) && (a->kind != 6 || a->field_28 != 3)) ||
            PartialInterference(a, p->node->atom, d, t))
            UpdateEdge<false>(p->node, n, MemAnti);
    }
}

static __forceinline void CheckSources(tagDAGNODE *n, Tuple *t)
{
    for (Tuple *s = t->src; s; s = s->next) {
        if (s->kind == 1 && s->reg && s->reg->kind != 2) {
            CheckRegFlow(s->reg, n, t);
            continue;
        }
        switch (s->kind) {
        case 1: // no real register, use the symbol instead
        case 2: {
            if (TrackBySymbol(s)) {
                DagChkSymDefs(s->sym, n, MemFlow, t);
                break;
            }
            // fall through
        }
        case 6: case 11:
            CheckMemFlow(s, n, t);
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
}

static __forceinline void CheckDestinations(tagDAGNODE *n, Tuple *t, Tuple *last)
{
    for (Tuple *d = t->dst; d; d = d->next) {
        if (d->kind == 1 && d->reg && d->reg->kind != 2) {
            if (!PseudoCCDef(d, t, last))
                CheckRegOutput(d->reg, n, t);
            CheckRegAnti<true>(d->reg, n);
            continue;
        }
        switch (d->kind) {
        case 1: // no real register, use the symbol instead
        case 2: {
            if (TrackBySymbol(d)) {
                DagChkSymDefs(d->sym, n, MemOutput, t);
                DagChkSymRefs(d->sym, n, MemAnti, t);
                break;
            }
            // fall through
        }
        case 6: case 11:
            DagChkMemrefDefs(d, n, MemOutput, t);
            CheckMemAnti(d, n, t);
            break;
        case 10:
            for (unsigned long i = SbvNext(d->bv); i != ~0UL; i = NextBit())
                CheckRegOutput(&tls_0.regs[i], n, t);
            for (unsigned long i = SbvNext(d->bv); i != ~0UL; i = NextBit())
                CheckRegAnti<false>(&tls_0.regs[i], n);
            break;
        case 3: case 4: case 5: case 7: case 8:
            break;
        default:
            // The table has no range guard and slot 9 is empty.
            __assume(0);
        }
    }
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
    if (!q.tail)
        q.tail = p;
}

// Even a destination reads its address register. Record these accesses only
// after both checks so the current instruction cannot depend on itself.
template<bool writing>
static __forceinline void RecordOperands(Tuple *op, tagDAGNODE *n, int &isVolatile)
{
    for (; op; op = op->next) {
        if (op->kind == 1 && op->reg && op->reg->kind != 2) {
            AddRegister(writing ? tls_0.defs : tls_0.refs, op->reg, n);
            continue;
        }
        switch (op->kind) {
        case 1: // no real register, use the symbol instead
        case 2: {
            isVolatile |= (op->operandFlags >> 8) & 1;
            if (IsLocalOperand(op) || Read_sym(op)->kind == 6) {
                tagSYM *base = get_local_base_reg(op, 0);
                if (base) {
                    if (writing) {
                        DagAddSymRef(base, n);
                    } else {
                        tagDAGSYMLIST *p = DagGetSymListNode();
                        p->next = tls_0.refs;
                        tls_0.refs = p;
                        p->node = n;
                        p->sym = base;
                    }
                }
            }
            if (TrackBySymbol(op)) {
                if (writing)
                    DagAddSymDef(op->sym, n);
                else
                    DagAddSymRef(op->sym, n);
                break;
            }
            // fall through
        }
        case 6:
            isVolatile |= (op->operandFlags >> 8) & 1;
            // fall through
        case 11:
            AddMemoryRef(writing ? tls_0.writes : tls_0.reads, op, n);
            break;
        case 10:
            if (writing) {
                for (unsigned long i = SbvNext(op->bv); i != ~0UL; i = NextBit())
                    AddRegister(tls_0.defs, &tls_0.regs[i], n);
            } else {
                DagAddRegsetRef(op->bv, n);
            }
            break;
        case 3: case 4: case 5: case 7: case 8:
            break;
        default:
            // The table has no range guard and slot 9 is empty.
            __assume(0);
        }
    }
}

// @ 0x100e29e0 open 90% layout: the original keeps the thread block in esi throughout, tests operand kind 1 ahead of each kind switch, and has the overlay tests and callbacks in a cold section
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
    tls_0.entry = AppendNode(graph, 0);
    tls_0.control = tls_0.entry;
    tls_0.entry->flags |= 0x20;
    tls_0.lastVolatile = 0;

    for (Tuple *t = first; t != last->next; t = t->next) {
        tagDAGNODE *n = AppendNode(tls_0.graph, t);
        CheckControl(n, t);
        if (t->opcode == 0x51b ||
            ((t->flags & 1) && (DefinesSpecialRegister(t->dst) ||
             t->opcode == 0xfa || t->opcode == 0x1f || t->opcode == 0x29a))) {
            DagMakeControlPoint(n, 0);
            continue;
        }
        if (!(t->flags & 1))
            continue;

        if (IndependentOfSources(t)) {
            DagMakeAntiOutputDeps(n, t, last);
        } else {
            CheckSources(n, t);
            CheckDestinations(n, t, last);
        }
        switch (t->opcode) {
        case 0x18: case 0x3eb: case 0x4f0: case 0x4f2: case 0x4f3:
            DagMakeControlPoint(n, 0);
            break;
        }

        int isVolatile = 0;
        RecordOperands<false>(t->src, n, isVolatile);
        RecordOperands<true>(t->dst, n, isVolatile);
        if (!n->preds)
            NewEdge(tls_0.control, n, Control);
        if (isVolatile)
            DagMakeVolatileDep(n);
    }

    tls_0.exit = AppendNode(tls_0.graph, 0);
    DagMakeControlPoint(tls_0.exit, 0);
    tls_0.graph->head = tls_0.entry;
    tls_0.graph->tail = tls_0.exit;
    tls_0.graph->nodeCount = tls_0.nNodes;
    tls_0.graph->edgeCount = tls_0.nEdges;
}
