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
typedef unsigned short WCHAR;                   // the original's names say unsigned short, not wchar_t
WCHAR *GetDPCallSiteInfoStr();
WCHAR *und_namew(tagSYMBOL *, int);
void __cdecl error(int, ...);
__declspec(noreturn) void assert(const WCHAR *, int);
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
// The same with the table's address worked out once, for the loop over the candidates.
static __forceinline SymbolEntry *FindEntry(tagSYMBOL *symbol, SymbolEntry **table)
{
    SymbolEntry *e;
    for (e = table[symbol->number & 0x3ff]; e; e = e->next)
        if (e->symbol == symbol)
            break;
    return e;
}
static __forceinline bool CountsCalls(tagSYMBOL *symbol, SymbolEntry **table)
{
    SymbolEntry *e = FindEntry(symbol, table);
    return e && CountBit(e);
}

// Adding or subtracting 0, or multiplying or dividing by 1. The barriers have no code: they keep c2 from jumping past the
// compares whose outcome an earlier one decides, which the original makes all the same.
static __forceinline bool IsIdentity(Tuple *t, unsigned what)
{
    Tuple *a = t->src;
    bool zero1 = a && Read_kind(a) == 7 && a->value == 0;
    bool one1 = a && Read_kind(a) == 7 && a->value == 1;
    bool zero2 = Read_next(a) && Read_kind(Read_next(a)) == 7 && Read_next(a)->value == 0;
    bool one2 = Read_next(a) && Read_kind(Read_next(a)) == 7 && Read_next(a)->value == 1;
    bool add = what == 0x52c && (zero1 || zero2);
    _ReadWriteBarrier();
    bool sub = what == 0x52d && zero2;
    _ReadWriteBarrier();
    bool mul = what == 0x52e && (one1 || one2);
    _ReadWriteBarrier();
    bool div = what == 0x534 && one2;
    return add || sub || mul || div;
}

// 1 for anything but 0, with a branch.
static __forceinline unsigned AsFlag(int x)
{
    unsigned flag;
    if (x)
        flag = 1;
    else
        flag = 0;
    return flag;
}

#pragma optimize("t", on)      // the profile made the original one of the functions compiled for speed
// @ 0x100bba70 forced 0,1,2,3,4,48,49,50,51,52,53,54,5,36,37,38,39,40,41,42,43,44~,55,56,57,58,59,60,61,62,63,64,65,66,67,68,114,115,116,117,118,119,120,121,122,69,70,71,84,170,45,46,47,148,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35~,72,73,75,76,77,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,191,192,195,196,74,127,128,129,130,152,153,158,78,79,80,81,82,126,83,109,110,139,111,112,113,168,85,123,154,155,156,157,162,163,164,174,124,125,167,132,136,137,138,149,150,151,134,135,169,140,171,145,146,147,161,159,160,175,131,141,142,143,144,172,203,204,207,133,173,193,194,197,205,206/176,177,178,179,180,181,182,183,184,185,186,187,188,189,190,198,199,200,165,166,201,202; lines docs/forced/100bba70.txt
tagCANDIDATES *GetInlineCandidates(tagFUNC *func, int *count, int inlineFlag, int useCounts, tagTUPLELIST **marks)
{
    int stack = 0, inHandler = 0, inTry = 0, loopDepth = 0, inCatch = 0, moving = 0;
    tagCANDIDATES *last = 0;
    *count = 0;
    Tuple *t = func->blocks->first->first, *next;
    CalleeCount *callees = 0;
    int inlineDepth = 0;
    __int64 blockCount = -1;
    int instrs = 0;
    tagCANDIDATES *first = 0;

    for (; t; t = next) {
        SetLine(t, func);
        next = t->next;
        if (!(t->flags & 1)) {
            unsigned char kind = t->kind;
            if (kind == 0x16) {
                if (t->opcode == 0x59a) {
                    inlineDepth = t->inlineDepth;
                    WrnUpdateMarklist(marks, t, 0);
                    t->prev->next = t->next;
                    Tuple *prev = *(Tuple *volatile *)&t->prev;     // read again
                    t->next->prev = prev;
                    Tuple::Free(t);
                }
            } else if (kind == 0x1a) {
                if (KindOf(t->pragma) == 0x54) {
                    Tuple *p;
                    do {
                        p = next;
                        next = p->next;
                    } while (p->opcode != 0x580);
                }
            } else if (kind == 0x19) {
                if (t->block && useCounts) {
                    blockCount = t->block->count;
                    loopDepth = t->block->loopDepth;
                }
            }
            continue;
        }

        unsigned what = t->opcode;
        switch (what) {
        case 0x52c: case 0x52d: case 0x52e: case 0x530: case 0x531: case 0x532: case 0x533: case 0x534:
        case 0x535: case 0x536: case 0x537: case 0x538: case 0x53d: case 0x53f: case 0x540: case 0x541:
        case 0x542: case 0x543: case 0x544:
            if (IsIdentity(t, what))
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
                if (t->kind == 0x11) {
                    Tuple *a = Read_src(t);
                    if (Read_next(a)) {
                        Tuple *value = Read_next(a);
                        if (IsExprTemp(value))
                            SduMoveExpr(Read_definition(value->sym));
                    }
                } else {
                    SduMoveExpr(t);
                }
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
                        assert((const WCHAR *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\inline.c", 0x16ca);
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
                    WCHAR *name = und_namew(callee, 1);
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
            c->callsOfCallee = 1;
            c->onlyPartly = partly;

            unsigned insideTry;
            if (inTry && (!(func->flags & 0x20) || inlineFlag) && !(callee->flags & 0x2000))
                insideTry = 1;
            else
                insideTry = 0;
            c->inTry = insideTry;
            c->count = blockCount == -1 ? 0 : blockCount;
            tagCANDIDATES *previous = last;
            last = c;
            if (previous)
                previous->next = c;
            else
                first = c;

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
        } else if (kind == 0x15 && t->opcode == 0x555) {
            FlagAsmAliasedVars(t->asmOperands);
        } else if (_ReadWriteBarrier(), kind == 0x14) {         // (compared after a 0x15 with another opcode too)
            switch ((unsigned)t->opcode) {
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
        SymbolEntry **table = tls_0.symbols;
        tagSYMBOL *callee = CalleeOf(c->call);
        if (CountsCalls(callee, table)) {
            for (CalleeCount *n = callees; n; n = n->next)
                if (n->callee == callee) {
                    c->callsOfCallee = n->calls;
                    break;
                }
        }
    }
    return first;
}
