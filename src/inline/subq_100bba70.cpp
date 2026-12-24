// build: ltcg /Ob1
// GetInlineCandidates (inline.obj): walks a function's code and lists the calls that may be put in line, with what
// surrounds each. On the way it counts the instructions and brings trees that would be live across a statement end to
// their uses.
// InDPStubProcessing has its body here because GetInlineCandidates relies on the registers that it leaves alone.
#include "accessors.h"

extern "C" void _ReadWriteBarrier(void);        // makes the line be read again after its first store
#pragma intrinsic(_ReadWriteBarrier)
struct tagTUPLELIST;
struct tagSYM;
class Tuple;

struct tagSYMBOL {
    char field_0[0x28];
    unsigned long number;           // 0x28
    char field_2c[0x5c - 0x2c];
    unsigned flags;                 // 0x5c: 0x2000 may be inlined inside a __try, 0x20000000 a function call operator
};

struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;              // 0x04
    char field_8[4];
    tagSYM *base;                   // 0x0c
    char field_10[8];
    Tuple *definition;              // 0x18: the single definition of an expression temporary
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // 0x1c
    char field_20[0xbe - 0x20];
    short loopDepth;                // 0xbe
    char field_c0[0xd0 - 0xc0];
    __int64 count;                  // 0xd0: how often the profile saw it run
};
struct Pragma {
    char field_0[0x35];
    unsigned char kind;             // 0x35
};
struct Region {
    char field_0[0x20];
    int label;                      // 0x20
};
struct RegionEnd {
    int label;                      // 0x00
    char field_4[0xc];
    Region *region;                 // 0x10
};

class Tuple {
public:
    char field_0[4];
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char field_e[0x18 - 0xe];
    Tuple *prev;                    // 0x18
    char field_1c[4];
    unsigned short line;            // 0x20
    char field_22[2];
    union {
        tagSYM *sym;                // 0x24
        tagSYMBOL *symbol;
        unsigned short stackDepth;  // of an instruction
    };
    union {
        __int64 value;              // 0x28, of a constant
        tagBLOCK *block;
        int inlineDepth;
        struct {
            int field_28;
            Pragma *pragma;         // 0x2c
        };
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    char field_38[4];
    union {
        Tuple *asmOperands;         // 0x3c
        RegionEnd *regionEnd;
    };
    char field_40[8];
    unsigned char callFlags;        // 0x48

    static void Free(Tuple *);
};

struct tagBLOCKS {
    tagBLOCK *first;
};
struct tagFUNC {
    tagSYMBOL *symbol;              // 0x00
    int field_4;
    tagBLOCKS *blocks;              // 0x08
    char field_c[0x48 - 0xc];
    int baseLine;                   // 0x48
    char field_4c[0xe4 - 0x4c];
    unsigned flags;                 // 0xe4
};

struct tagCANDIDATES {
    tagCANDIDATES *next;            // 0x00
    Tuple *call;                    // 0x04
    int inlineDepth;                // 0x08
    int field_c;
    __int64 count;                  // 0x10
    unsigned char callsOfCallee;    // 0x18
    char field_19[3];
    unsigned inHandler : 1;         // 0x1c
    unsigned inTry : 1;
    unsigned inLoop : 1;
    unsigned inCatch : 1;
    unsigned onlyPartly : 1;
    unsigned : 27;
};

// How often a callee that is marked in the hash table is called.
struct CalleeCount {
    CalleeCount *next;
    tagSYMBOL *callee;              // 0x04
    unsigned char calls;            // 0x08
};

struct SymbolEntry {
    SymbolEntry *next;
    tagSYMBOL *symbol;              // 0x04
    int field_8;
    unsigned char flags;            // 0x0c: 1 when its calls are counted
};

struct DpContext {
    char field_0[0x5c];
    unsigned field_5c;
};

struct ThreadState {
    char field_0[0x858];
    SymbolEntry *symbols[0x400];    // 0x858
    char field_1858[0xdcb0 - 0x1858];
    int absoluteLine;               // 0xdcb0
    char field_dcb4[8];
    int line;                       // 0xdcbc
    char field_dcc0[0xdd24 - 0xdcc0];
    DpContext *dpContext;           // 0xdd24
    char field_dd28[0xeae0 - 0xdd28];
    int instrCount;                 // 0xeae0
    char field_eae4[0x11598 - 0xeae4];
    int field_11598;                // the stub has an error
    char field_1159c[0x123f4 - 0x1159c];
    int hasMetadata;                // 0x123f4
};
// Defined here, not extern: the linked image then has it at offset 0, as the original has.
__declspec(thread) ThreadState tls_0;

char *getmem(unsigned, unsigned);
int InlIsNormalCall(Tuple *);
int InlCallTupleIsCandidate(Tuple *, tagFUNC *, int, int, int);
void WarnForFailedInline(tagSYMBOL *, Tuple *);
void FlagAsmAliasedVars(Tuple *);
int WrnUpdateMarklist(tagTUPLELIST **, Tuple *, Tuple *);
Tuple *SduMoveExpr(Tuple *);
bool SSGetEEAlwaysPartialInline(tagSYMBOL *);
void SetVLineToDPCallSite();
wchar_t *GetDPCallSiteInfoStr();
wchar_t *und_namew(tagSYMBOL *, int);
void __cdecl error(int, ...);
__declspec(noreturn) void assert(const wchar_t *, int);
extern "C" int sub_102349a0(tagSYMBOL *);       // a function call operator?

// Is a stub for a data-parallel region being compiled? (src/p2dpc/stubprocessing.cpp)
__declspec(noinline) int InDPStubProcessing()
{
    DpContext *ctx = tls_0.dpContext;
    if (ctx && (ctx->field_5c & 0x8000000))
        return 1;
    return 0;
}

static __forceinline Tuple *Read_next(Tuple *t) { return *(Tuple *volatile *)&t->next; }
static __forceinline unsigned char Read_kind(Tuple *t) { unsigned char kind = t->kind; __assume(kind != 0xff); return kind; }
static __forceinline Tuple *Read_src(Tuple *t) { return *(Tuple *volatile *)&t->src; }
CHECKED_READ(value)
CHECKED_READ(definition)
CHECKED_READ(sym)

static __forceinline unsigned char KindOf(Pragma *p) { unsigned char kind = p->kind; __assume(p != 0); return kind; }
static __forceinline unsigned short LineOf(Tuple *t) { unsigned short line = t->line; __assume(t != 0); return line; }
static __forceinline void SetLine(Tuple *t, tagFUNC *func)
{
    tls_0.line = t->line;
    _ReadWriteBarrier();
    if (LineOf(t))
        tls_0.absoluteLine = LineOf(t) + func->baseLine;
}

static __forceinline tagSYMBOL *CalleeOf(Tuple *call)
{
    Tuple *target = call->src;
    if (target->kind == 4)
        return target->symbol;
    return target->sym->base->symbol;
}

static __forceinline int IsRegister(Tuple *t)
{
    int mask = (1 << t->kind) & 6;              // kept in a variable: c2 then tests it with `and`, as the original does
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsExprTemp(Tuple *t) { return IsRegister(t) && t->sym->definition != 0; }

static __forceinline SymbolEntry *FindEntry(tagSYMBOL *symbol)
{
    SymbolEntry *e;
    for (e = tls_0.symbols[symbol->number & 0x3ff]; e; e = e->next)
        if (e->symbol == symbol)
            break;
    return e;
}
static __forceinline int CountBit(SymbolEntry *e)
{
    int bit = e->flags & 1;
    if (!bit)
        return 0;
    return bit;
}
static __forceinline bool CountsCalls(tagSYMBOL *symbol)
{
    SymbolEntry *e = FindEntry(symbol);
    return e && CountBit(e);
}

static __forceinline CalleeCount *FindCount(CalleeCount *list, tagSYMBOL *callee)
{
    CalleeCount *n;
    for (n = list; n; n = n->next)
        if (n->callee == callee)
            break;
    return n;
}

// Adding or subtracting 0, or multiplying or dividing by 1.
static __forceinline bool IsIdentity(Tuple *t)
{
    Tuple *a = t->src;
    bool zero1 = a && Read_kind(a) == 7 && a->value == 0;
    bool one1 = a && Read_kind(a) == 7 && a->value == 1;
    bool zero2 = Read_next(a) && Read_kind(Read_next(a)) == 7 && Read_next(a)->value == 0;
    bool one2 = Read_next(a) && Read_kind(Read_next(a)) == 7 && Read_next(a)->value == 1;
    bool add = t->opcode == 0x52c && (zero1 || zero2);
    bool sub = t->opcode == 0x52d && zero2;
    bool mul = t->opcode == 0x52e && (one1 || one2);
    bool div = t->opcode == 0x534 && one2;
    return add || sub || mul || div;
}

// 1 for anything but 0. The first comes out as a setne and the second as a branch.
static __forceinline unsigned AsBit(int x)
{
    if (x)
        return 1;
    return 0;
}
static __forceinline unsigned AsFlag(int x)
{
    unsigned flag;
    if (x) {
        flag = 1;
        _ReadWriteBarrier();
    } else {
        flag = 0;
    }
    return flag;
}

#pragma optimize("t", on)      // the profile made the original one of the functions compiled for speed
// @ 0x100bba70 open 92% regalloc: whole body, and the logic agrees with the original's branch by branch. Counts measured with the recorded profile plus frame align on give 96%; what is left then: the original keeps the hash table's address in esi over the last loop, two bools of IsIdentity in the bytes at esp+0xe and 0xf (ours has three) and its frame is 0x4c, not 0x54
tagCANDIDATES *GetInlineCandidates(tagFUNC *func, int *count, int inlineFlag, int useCounts, tagTUPLELIST **marks)
{
    tagCANDIDATES *first = 0, *last = 0;
    CalleeCount *callees = 0;
    int inTry = 0, inHandler = 0, inCatch = 0;
    int stack = 0, moving = 0, inlineDepth = 0, loopDepth = 0, instrs = 0;
    __int64 blockCount = -1;

    *count = 0;
    for (Tuple *t = func->blocks->first->first, *next; t; t = next) {
        SetLine(t, func);
        next = t->next;
        if (!(t->flags & 1)) {
            unsigned char kind = t->kind;
            if (kind == 0x16) {
                if (t->opcode == 0x59a) {
                    inlineDepth = t->inlineDepth;
                    WrnUpdateMarklist(marks, t, 0);
                    t->prev->next = t->next;
                    t->next->prev = t->prev;
                    Tuple::Free(t);
                }
            } else if (kind == 0x1a) {
                if (KindOf(t->pragma) == 0x54) {
                    for (;;) {
                        Tuple *p = next;
                        next = p->next;
                        if (p->opcode == 0x580)
                            break;
                    }
                }
            } else if (kind == 0x19) {
                if (t->block && useCounts) {
                    blockCount = t->block->count;
                    loopDepth = t->block->loopDepth;
                }
            }
            continue;
        }

        switch (t->opcode) {
        case 0x52c: case 0x52d: case 0x52e: case 0x530: case 0x531: case 0x532: case 0x533: case 0x534:
        case 0x535: case 0x536: case 0x537: case 0x538: case 0x53d: case 0x53f: case 0x540: case 0x541:
        case 0x542: case 0x543: case 0x544:
            if (IsIdentity(t))
                break;
        default:
            ++instrs;
            break;
        }

        for (Tuple *o = Read_src(t); o; o = o->next)
            if (IsExprTemp(o))
                --stack;
        int before = stack;
        int defines = 0;
        for (Tuple *o = t->dst; o; o = o->next)
            if (IsExprTemp(o)) {
                ++stack;
                defines = 1;
            }
        if (!defines) {
            if (moving) {
                Tuple *root = t;
                if (t->kind == 0x11) {
                    Tuple *a = Read_src(t);
                    if (Read_next(a) && IsRegister(Read_next(a)) && Read_sym(Read_next(a))->definition)
                        root = Read_definition(Read_sym(Read_next(a)));
                }
                SduMoveExpr(root);
                if (stack == 0)
                    moving = 0;
            } else if (stack > 0) {
                moving = 1;
            }
        }
        t->stackDepth = (unsigned short)before;

        unsigned char kind = t->kind;
        if (kind == 0xe) {
            SetLine(t, func);
            if (!InlIsNormalCall(t)) {
                if (InDPStubProcessing()) {
                    if (tls_0.hasMetadata)
                        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\inline.c", 0x16ca);
                    Tuple *target = t->src;
                    tagSYMBOL *callee = target->kind == 4 ? target->symbol : target->sym->symbol;
                    int atCallSite;
                    if (tls_0.dpContext == (DpContext *)func->symbol
                        && ((callee->flags & 0x20000000) || sub_102349a0(callee))) {
                        atCallSite = 1;
                        SetVLineToDPCallSite();
                    } else {
                        atCallSite = 0;
                    }
                    wchar_t *name = und_namew(callee, 1);
                    error(0x618, name, GetDPCallSiteInfoStr());
                    tls_0.field_11598 = 1;
                    if (atCallSite)
                        SetLine(t, func);
                }
                continue;
            }
            if (t->callFlags & 1)
                continue;
            tagSYMBOL *callee = CalleeOf(t);
            int candidate = InlCallTupleIsCandidate(t, func, inlineFlag, inlineDepth, 0);
            int partly;
            if (!candidate && SSGetEEAlwaysPartialInline(callee))
                partly = 1;
            else
                partly = 0;
            if (!candidate && !partly) {
                WarnForFailedInline(callee, t);
                continue;
            }
            tagCANDIDATES *c = (tagCANDIDATES *)getmem(8, sizeof(tagCANDIDATES));
            c->call = t;
            t->stackDepth = 0;
            c->inlineDepth = inlineDepth;
            c->inHandler = AsFlag(inHandler);
            c->inLoop = AsFlag(loopDepth);
            c->inCatch = AsFlag(inCatch);
            c->onlyPartly = partly;
            c->callsOfCallee = 1;
            unsigned insideTry;
            if (inTry && (!(func->flags & 0x20) || inlineFlag) && !(callee->flags & 0x2000))
                insideTry = 1;
            else
                insideTry = 0;
            c->inTry = insideTry;
            c->count = blockCount == -1 ? 0 : blockCount;
            if (last)
                last->next = c;
            else
                first = c;
            last = c;
            ++*count;
            if (CountsCalls(callee)) {
                CalleeCount *n;
                for (n = callees; n; n = n->next)
                    if (n->callee == callee) {
                        if (n->calls < 0xff)
                            ++n->calls;
                        break;
                    }
                if (!n) {
                    n = (CalleeCount *)getmem(8, sizeof(CalleeCount));
                    n->callee = callee;
                    n->calls = 1;
                    n->next = callees;
                    callees = n;
                }
            }
        } else if (kind == 0x15) {
            if (t->opcode == 0x555)
                FlagAsmAliasedVars(t->asmOperands);
        } else if (kind == 0x14) {
            unsigned op = t->opcode;                          // tested before the table, as in the original
            if (op < 0x57d) {
                __assume(t != 0);
                if (op >= 0x576)
                    continue;
            }
            switch (t->opcode) {
            case 0x56d: case 0x57d:
                ++inTry;
                break;
            case 0x57e:
                if (t->regionEnd->label != t->regionEnd->region->label)
                    break;
            case 0x56f: case 0x573:
                ++inHandler;
                --inTry;
                if (t->opcode == 0x56f)
                    ++inCatch;
                break;
            case 0x570: case 0x575: case 0x57f:
                --inHandler;
                if (t->opcode == 0x570)
                    --inCatch;
                break;
            case 0x586:
                ++inHandler;
                --inTry;
                break;
            }
        }
    }

    if (tls_0.instrCount == -1)
        tls_0.instrCount = instrs;
    for (tagCANDIDATES *c = first; c; c = c->next) {
        tagSYMBOL *callee = CalleeOf(c->call);
        if (CountsCalls(callee)) {
            for (CalleeCount *n = callees; n; n = n->next)
                if (n->callee == callee) {
                    c->callsOfCallee = n->calls;
                    break;
                }
        }
    }
    return first;
}
