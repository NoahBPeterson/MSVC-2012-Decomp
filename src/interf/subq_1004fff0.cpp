// build: ltcg /Ob1
// ItfFuncInterf2 (interf.obj): walks a function's code once more after ItfSummarizeFuncInterf and records for its
// callers which globals it writes and reads, directly or through what it calls, and whether it always returns.
#include "accessors.h"

extern "C" void _ReadWriteBarrier(void);        // makes the line be read again after its first store
#pragma intrinsic(_ReadWriteBarrier)

struct tagSBV;
struct tagBV {
    tagSBV *first;
    unsigned char pool;             // 0x04
};
struct tagSBVNEXTPOS {
    void *node;
    unsigned bits[2];
};
enum tagMEMPOOL { MEMPOOL_SUMMARY = 5, MEMPOOL_LOCAL = 8 };
struct tagSSRTREE;
struct tagBLOCK;
struct tagSYM;
class Tuple;
struct tagSYMBOL;

class BottomUpInformation {
    tagSSRTREE *ipKilledGlobs;      // 0x00
    tagSSRTREE *ipRefdGlobs;        // 0x04
    tagSSRTREE *ipKilledSafeGlobs;  // 0x08
    tagSSRTREE *ipRefdSafeGlobs;    // 0x0c
    char field_10[0x39 - 0x10];
    unsigned char ipNoUnknownKills : 1;     // 0x39
    unsigned char ipNoUnknownRefs : 1;
    unsigned char ipSafeGlobalNotKilled : 1;
    unsigned char ipSafeGlobalNotRefd : 1;
    unsigned char : 1;
    unsigned char ipHasOnlyCanCseIntrinsics : 1;
    unsigned char ipPogoWillReturn : 1;
    unsigned char ipNoGlobalStateMods : 1;
    unsigned char ipNoGlobalStateRefs : 1;  // 0x3a
    unsigned char : 7;
    unsigned char : 1;                      // 0x3b
    unsigned char hasInfiniteLoop : 1;
    unsigned char : 6;

    bool CanWriteRealValue();
public:
    tagSSRTREE *get_ipKilledGlobs();
    tagSSRTREE *get_ipRefdGlobs();
    tagSSRTREE *get_ipKilledSafeGlobs();
    tagSSRTREE *get_ipRefdSafeGlobs();
    tagBV *get_ipNotGlobalParamsBv();
    tagBV *get_ipReturnedParamsBv();
    tagBV *get_ipKillDerefParamsBv();
    tagBV *get_ipRefDerefParamsBv();
    bool get_ipNoUnknownKills();
    bool get_ipNoUnknownRefs();
    bool get_ipSafeGlobalNotKilled();
    bool get_ipSafeGlobalNotRefd();
    bool get_ipHasOnlyCanCseIntrinsics();
    bool get_ipPogoWillReturn();
    bool get_ipNoGlobalStateMods();
    bool get_ipNoGlobalStateRefs();
    bool get_hasInfiniteLoop();
    void set_ipKilledGlobs(tagSSRTREE *tree) { if (CanWriteRealValue()) ipKilledGlobs = tree; }
    void set_ipRefdGlobs(tagSSRTREE *tree) { if (CanWriteRealValue()) ipRefdGlobs = tree; }
    void set_ipKilledSafeGlobs(tagSSRTREE *tree) { if (CanWriteRealValue()) ipKilledSafeGlobs = tree; }
    void set_ipRefdSafeGlobs(tagSSRTREE *tree) { if (CanWriteRealValue()) ipRefdSafeGlobs = tree; }
    void set_ipNoUnknownKills(bool value);
    void set_ipNoUnknownRefs(bool value);
    void set_ipSafeGlobalNotKilled(bool value);
    void set_ipSafeGlobalNotRefd(bool value);
    void set_ipHasOnlyCanCseIntrinsics(bool value);
    void set_ipPogoWillReturn(bool value);
    void set_ipNoGlobalStateMods(bool value);
    void set_ipNoGlobalStateRefs(bool value);
    void set_hasInfiniteLoop(bool value);
};

struct FuncSummary {
    char field_0[0x50];
    BottomUpInformation bottomUp;   // 0x50
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20: 0x2000 for one that others may use at any time
    char field_24[4];
    unsigned long number;           // 0x28
    char field_2c[0x37 - 0x2c];
    Tuple *label;                   // 0x37, of a label
    unsigned type : 5;              // 0x3b
    unsigned : 10;
    unsigned hasSummary : 1;
    unsigned : 16;
    char field_3f[0x58 - 0x3f];
    FuncSummary *summary;           // 0x58
    unsigned field_5c;              // 0x5c: 0x20000 for one that may do anything
    char field_60[0xaa - 0x60];
    tagSYMBOL *field_aa;            // 0xaa
};
#pragma pack(pop)

struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;              // 0x04
    unsigned char kind;             // 0x08
    char field_9[3];
    tagSYM *base;                   // 0x0c
};

// The memory locations that belong to one number.
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;                    // 0x04
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char field_e[0x1c - 0xe];
    unsigned operandFlags;          // 0x1c: 0x100 volatile
    unsigned short line;            // 0x20
    char field_22[2];
    union {
        tagSYM *sym;                // 0x24
        tagSYMBOL *symbol;
        unsigned setIndex;          // of an operand of kind 0xb
    };
    unsigned pas;                   // 0x28
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;
    Tuple *condSetterList;          // 0x3c
    char field_40[8];
    unsigned short intrinNum;       // 0x48

    static tagSYMBOL *GetCallFeSym(Tuple *);
    static Tuple *FindPrevLabelOrInstr(Tuple *);
    static unsigned char QuerySideEffectHelper(Tuple *, unsigned char);
    static void RemoveDst(Tuple *, Tuple *);
    static void RemoveSrc(Tuple *, Tuple *);
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // 0x1c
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

struct tagINTR_INFO {
    unsigned __int64 flags;
    char field_8[0x10];
};
extern const tagINTR_INFO Intrin_attrs[];

// A call of the function by itself.
struct RecursiveCall {
    RecursiveCall *next;
    Tuple *call;
};

struct ModuleState {
    char field_0[0x38];
    int field_38;                   // 0x38
};
struct ThreadState {
    char field_0[0xdcb0];
    int fileLine;                   // 0xdcb0: the current line, from the start of the file
    char field_dcb4[8];
    int line;                       // 0xdcbc: from the start of the function
    char field_dcc0[0xdd00 - 0xdcc0];
    int field_dd00;
    char field_dd04[0xebcc - 0xdd04];
    int field_ebcc;
    char field_ebd0[0xec34 - 0xebd0];
    ModuleState *field_ec34;
    char field_ec38[0xecd0 - 0xec38];
    tagBV **paramPas;               // 0xecd0: what each parameter leads to
    int paramCount;                 // 0xecd4
    char field_ecd8[0x1073c - 0xecd8];
    int field_1073c;
};
// Defined here, not extern: the linked image then has it at offset 0, as the original has.
__declspec(thread) ThreadState tls_0;

char *getmem(unsigned, unsigned);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
void SbvOr(tagBV *, tagBV *);
unsigned char SbvAnyCommon(tagBV *, tagBV *);
unsigned long SbvCount(tagBV *);
unsigned long SbvChunkCount(tagBV *);
void SbvCopy(tagBV *, tagBV *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void SbvFree(tagBV *);
unsigned ItfGetRealIndex(unsigned);
int ItfIsAggregatePasIndex(unsigned);
tagBV *ItfGetAggregatePasIndexComponents(unsigned);
tagPAS *ItfGetPas(unsigned);
int MscWantToCSEIntrin(Tuple *);
void SsrTreePopulateBvSyms(tagSSRTREE *, tagBV *);
int SsrTreeFindSymInTree(tagSSRTREE *, tagSYMBOL *);
int SsrTreeFindTreeInTree(tagSSRTREE *, tagSSRTREE *);
int SsrTreeFindAddTreeInTreeBv(tagBV *, tagSSRTREE *);

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagCALLGRAPHNODE;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

// The bodies of the setters, from src/gs/realvalue.cpp and src/interf/bottomup.cpp and bottomupflags.cpp: with them
// c2 knows which arguments are read, and how a bool is passed.
__declspec(noinline) bool BottomUpInformation::CanWriteRealValue()
{
    return CGnodes.value != 0 && tls_0.field_dd00 == 0;
}
__declspec(noinline) void BottomUpInformation::set_ipNoGlobalStateMods(bool value)
{
    if (CanWriteRealValue())
        ipNoGlobalStateMods = value;
}
__declspec(noinline) void BottomUpInformation::set_ipNoGlobalStateRefs(bool value)
{
    if (CanWriteRealValue())
        ipNoGlobalStateRefs = value;
}
__declspec(noinline) void BottomUpInformation::set_ipNoUnknownKills(bool value)
{
    if (CanWriteRealValue())
        ipNoUnknownKills = value;
}
__declspec(noinline) void BottomUpInformation::set_ipNoUnknownRefs(bool value)
{
    if (CanWriteRealValue())
        ipNoUnknownRefs = value;
}
__declspec(noinline) void BottomUpInformation::set_ipSafeGlobalNotKilled(bool value)
{
    if (CanWriteRealValue())
        ipSafeGlobalNotKilled = value;
}
__declspec(noinline) void BottomUpInformation::set_ipSafeGlobalNotRefd(bool value)
{
    if (CanWriteRealValue())
        ipSafeGlobalNotRefd = value;
}
__declspec(noinline) void BottomUpInformation::set_ipHasOnlyCanCseIntrinsics(bool value)
{
    if (CanWriteRealValue())
        ipHasOnlyCanCseIntrinsics = value;
}
__declspec(noinline) void BottomUpInformation::set_ipPogoWillReturn(bool)
{
    if (CanWriteRealValue())
        ipPogoWillReturn = 1;
}
__declspec(noinline) void BottomUpInformation::set_hasInfiniteLoop(bool)
{
    if (CanWriteRealValue())
        hasInfiniteLoop = 1;
}

static __forceinline tagBV *NewBv(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = pool;
    return bv;
}

// The same for the functions below, from src/misc/tree_insert.cpp, tree_compression.cpp and intrinsics.cpp: none
// reads its last argument.
struct tagSSRTREE {
    tagSSRTREE *next;
    union { tagBV *symbols; tagSSRTREE *child; };
};
extern AccessControlled<int, ValidateNoWorkerWrite> GenFiber;

__declspec(noinline) tagSSRTREE *SsrTreeAddSymToTree(tagSSRTREE *tree, tagBV *all, tagSYMBOL *sym, tagMEMPOOL)
{
    if (!tree)
        tree = (tagSSRTREE *)getmem(MEMPOOL_SUMMARY, sizeof(tagSSRTREE));
    else if (SsrTreeFindSymInTree(tree, sym))
        return tree;
    if (!tree->symbols)
        tree->symbols = NewBv(MEMPOOL_SUMMARY);
    SbvSetBit(tree->symbols, sym->number);
    if (all)
        SbvSetBit(all, sym->number);
    return tree;
}

__declspec(noinline) tagSSRTREE *SsrTreeAddTreeToTree(tagSSRTREE *tree, tagBV *all, tagSSRTREE *child, tagMEMPOOL)
{
    if (!child)
        return tree;
    if (!tree) {
        tree = (tagSSRTREE *)getmem(MEMPOOL_SUMMARY, sizeof(tagSSRTREE));
        if (all)
            SsrTreePopulateBvSyms(child, all);
    } else if (all ? SsrTreeFindAddTreeInTreeBv(all, child) : SsrTreeFindTreeInTree(tree, child)) {
        return tree;
    }
    tagSSRTREE *link = (tagSSRTREE *)getmem(MEMPOOL_SUMMARY, sizeof(tagSSRTREE));
    link->next = tree->next;
    tree->next = link;
    link->child = child;
    return tree;
}

__declspec(noinline) tagSSRTREE *SsrTreeCompressTree(tagSSRTREE *tree, tagBV *all, tagMEMPOOL)
{
    if (!tree)
        return 0;
    tagSSRTREE *link = tree->next;
    if (!link)
        return tree;
    tagBV *symbols = tree->symbols;
    if ((!symbols || !SbvCount(symbols)) && !link->next)
        return link->child;
    if (SbvChunkCount(all) <= 2) {
        if (!symbols)
            tree->symbols = NewBv(MEMPOOL_SUMMARY);
        SbvCopy(tree->symbols, all);
        tree->next = 0;
    }
    return tree;
}

__declspec(noinline) int MscCanCSEIntrin(unsigned short op, Tuple *)
{
    switch (op) {
    case 0x140:
        return !GenFiber.value;
    case 0x17b:
        return 0;
    default:
        return 0;
    }
}

CHECKED_READ(symbol)
CHECKED_READ(flags)
CHECKED_READ(base)
CHECKED_READ(kind)
static __forceinline unsigned short LineOf(Tuple *t) { unsigned short line = t->line; __assume(t != 0); return line; }
static __forceinline unsigned short IntrinOf(Tuple *t) { unsigned short number = t->intrinNum; __assume(t != 0); return number; }
static __forceinline unsigned HasSummary(tagSYMBOL *s) { unsigned v = s->hasSummary; __assume(s != 0); return v; }

static __forceinline BottomUpInformation *Info(tagSYMBOL *symbol) { return &symbol->summary->bottomUp; }
static __forceinline BottomUpInformation *Known(tagSYMBOL *symbol)
{
    FuncSummary *summary = symbol->summary;
    __assume(summary != 0);
    return &summary->bottomUp;
}

// Whether a callee's use of this global can be left out of what blocks an optimisation of the caller.
static __forceinline bool IsSafeGlobal(tagSYMBOL *symbol)
{
    return !(symbol->flags & 0x2000) && tls_0.field_ec34->field_38 != 0;
}

// Whether control may stay at this instruction for ever: a jump to the label right before it, or a call that does.
static __forceinline bool IsInfiniteLoop(Tuple *t)
{
    unsigned char kind = t->kind;
    if (kind == 0x11) {
        if (t->condSetterList == 0 && t->opcode != 0x54d
            && (t->opcode <= 0x5bb || t->opcode >= 0x71d || t->opcode == 0x627 || t->opcode == 0x63f
                || t->opcode == 0x6ae || t->opcode == 0x6af)) {
            Tuple *label = t->src->symbol->label;
            if (Tuple::FindPrevLabelOrInstr(t) == label)
                return true;
        }
    }
    _ReadWriteBarrier();                                // the original tests the kind again after the first case
    if (kind == 0xe) {
        tagSYMBOL *callee = Tuple::GetCallFeSym(t);
        if (callee && HasSummary(callee) && callee->summary && Info(callee)->get_hasInfiniteLoop())
            return true;
    }
    return false;
}

// @ 0x1004fff0 open 93% regalloc: the frame has the original's size now; with `reg t1964 esi; reg t1965 edi; reg _summary$1 eax` what is left besides the block order is a few zeros in a register where the original has an immediate (tests of the flags in memory, the four flags cleared together), two addresses made with lea instead of add, and three bools widened where the original does not
void ItfFuncInterf2(tagFUNC *func)
{
    int infinite = 0;
    if (!tls_0.field_ebcc)
        return;
    int willReturn = 1;
    if (Read_flags(func) & 0x4a00000) {
        _ReadWriteBarrier();                            // keeps the branch
        willReturn = 0;
    }

    tagSYMBOL *symbol = func->symbol;
    int unknownKills = !Known(symbol)->get_ipNoUnknownKills();
    int unknownRefs = !Known(symbol)->get_ipNoUnknownRefs();
    int globalMods = !Known(symbol)->get_ipNoGlobalStateMods();
    int globalRefs = !Known(symbol)->get_ipNoGlobalStateRefs();
    tagSSRTREE *killTree = Known(symbol)->get_ipKilledGlobs();
    tagSSRTREE *refTree = Known(symbol)->get_ipRefdGlobs();
    int safeKills = 1, safeRefs = 1;
    tagSSRTREE *safeKillTree = 0, *safeRefTree = 0;
    int otherIntrinsics = 0;

    tagBV *killPas = NewBv(MEMPOOL_LOCAL);
    tagBV *refPas = NewBv(MEMPOOL_LOCAL);
    tagBV *killSyms = NewBv(MEMPOOL_LOCAL);
    tagBV *refSyms = NewBv(MEMPOOL_LOCAL);
    SsrTreePopulateBvSyms(killTree, killSyms);
    SsrTreePopulateBvSyms(refTree, refSyms);
    tagBV *safeKillSyms = NewBv(MEMPOOL_LOCAL);
    tagBV *safeRefSyms = NewBv(MEMPOOL_LOCAL);
    RecursiveCall *calls = 0;

    tagSYMBOL *callee;
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        tls_0.line = t->line;
        _ReadWriteBarrier();
        if (LineOf(t))
            tls_0.fileLine = LineOf(t) + func->baseLine;
        if (t->opcode == 0x58d) {
            do
                t = t->next;
            while (t->opcode != 0x58d);
            continue;
        }

        if (t->opcode == 0x555 || t->opcode == 0x584
            || (Read_kind(t) == 0x12 && IntrinOf(t) != 0x97 && IntrinOf(t) != 0xad && IntrinOf(t) != 0xac
                && IntrinOf(t) != 0x96 && Tuple::QuerySideEffectHelper(t, 1))) {
            unknownKills = 1;
            unknownRefs = 1;
        }

        if (Read_kind(t) == 0xe) {
            callee = Tuple::GetCallFeSym(t);
            if (callee == symbol || (tls_0.field_1073c == 1 && callee && callee == symbol->field_aa)) {
                RecursiveCall *call = (RecursiveCall *)getmem(MEMPOOL_LOCAL, sizeof(RecursiveCall));
                call->call = t;
                call->next = calls;
                calls = call;
                continue;
            }
            if (callee && HasSummary(callee)) {
                if (!Known(callee)->get_ipSafeGlobalNotKilled())
                    safeKills = 0;
                if (!Known(callee)->get_ipSafeGlobalNotRefd())
                    safeRefs = 0;
                if (!Known(callee)->get_ipNoGlobalStateMods())
                    globalMods = 1;
                if (!Known(callee)->get_ipNoGlobalStateRefs())
                    globalRefs = 1;
                if (!unknownKills && Known(callee)->get_ipKilledGlobs())
                    killTree = SsrTreeAddTreeToTree(killTree, killSyms, Info(callee)->get_ipKilledGlobs(), MEMPOOL_SUMMARY);
                if (!unknownRefs && Known(callee)->get_ipRefdGlobs())
                    refTree = SsrTreeAddTreeToTree(refTree, refSyms, Info(callee)->get_ipRefdGlobs(), MEMPOOL_SUMMARY);
                if (safeKills && Known(callee)->get_ipKilledSafeGlobs())
                    safeKillTree = SsrTreeAddTreeToTree(safeKillTree, safeKillSyms,
                                                        Info(callee)->get_ipKilledSafeGlobs(), MEMPOOL_SUMMARY);
                if (safeRefs && Known(callee)->get_ipRefdSafeGlobs())
                    safeRefTree = SsrTreeAddTreeToTree(safeRefTree, safeRefSyms,
                                                       Info(callee)->get_ipRefdSafeGlobs(), MEMPOOL_SUMMARY);
                if (callee->field_5c & 0x20000) {
                    unknownKills = 1;
                    unknownRefs = 1;
                }
                if (!Info(callee)->get_ipHasOnlyCanCseIntrinsics())
                    otherIntrinsics = 1;
            } else {
                safeKills = 0;
                safeRefs = 0;
                unknownRefs = 1;
                unknownKills = 1;
            }
        } else if (t->opcode == 0x555
                   || (t->kind == 0x12 && (Intrin_attrs[t->intrinNum].flags & 0x200200000ui64))) {
            safeKills = 0;
            safeRefs = 0;
            safeKillTree = 0;
            safeRefTree = 0;
        } else if (t->kind == 0x12) {
            if ((!(Intrin_attrs[t->intrinNum].flags & 0x40) && !MscCanCSEIntrin(t->intrinNum, t))
                || !MscWantToCSEIntrin(t))
                otherIntrinsics = 1;
        }

        if (tls_0.field_1073c == 1 && willReturn) {
            if (t->kind == 0xe) {
                if (!callee || !HasSummary(callee) || !Known(callee)->get_ipPogoWillReturn())
                    willReturn = 0;
            } else if (t->kind == 0x12 && IntrinOf(t) == 0xdb) {
                willReturn = 0;
            }
        }

        if (!globalMods || !unknownKills || safeKills) {
            for (Tuple *o = t->dst; o; o = o->next) {
                if (o->kind == 6 || o->kind == 0xb) {
                    unsigned pas;
                    if (o->kind == 6) {
                        pas = o->pas;
                        if (o->operandFlags & 0x100) {
                            safeKills = 0;
                            safeRefs = 0;
                            safeKillTree = 0;
                            unknownKills = 1;
                            safeRefTree = 0;
                        }
                    } else {
                        pas = o->setIndex;
                    }
                    unsigned real = ItfGetRealIndex(pas);
                    SbvSetBit(killPas, real);
                    if (ItfIsAggregatePasIndex(real)) {
                        tagBV *parts = ItfGetAggregatePasIndexComponents(real);
                        if (parts)
                            SbvOr(killPas, parts);
                    }
                    if (safeKills || !unknownKills) {
                        for (tagPAS *p = ItfGetPas(pas); p; p = p->next) {
                            if (p->sym->kind == 7 || p->sym->kind == 8) {
                                tagSYMBOL *global = p->sym->symbol;
                                if (IsSafeGlobal(global)) {
                                    if (safeKills)
                                        safeKillTree = SsrTreeAddSymToTree(safeKillTree, safeKillSyms, global, MEMPOOL_SUMMARY);
                                } else if (!unknownKills) {
                                    killTree = SsrTreeAddSymToTree(killTree, killSyms, global, MEMPOOL_SUMMARY);
                                }
                            }
                        }
                    }
                } else if (o->kind == 2) {
                    if (o->operandFlags & 0x100) {
                        unknownKills = 1;
                        safeKills = 0;
                        safeRefs = 0;
                        safeKillTree = 0;
                        safeRefTree = 0;
                    }
                    if ((o->sym->kind == 7 || o->sym->kind == 8) && Read_symbol(Read_base(o->sym))) {
                        tagSYMBOL *global = Read_symbol(Read_base(o->sym));
                        if (IsSafeGlobal(global)) {
                            if (safeKills)
                                safeKillTree = SsrTreeAddSymToTree(safeKillTree, safeKillSyms, global, MEMPOOL_SUMMARY);
                        } else if (!unknownKills) {
                            killTree = SsrTreeAddSymToTree(killTree, killSyms, global, MEMPOOL_SUMMARY);
                        }
                    }
                }
            }
        }

        if (!unknownRefs || !globalRefs || safeRefs) {
            for (Tuple *o = t->src; o; o = o->next) {
                if (o->kind == 6 || o->kind == 0xb) {
                    unsigned pas;
                    if (o->kind == 6) {
                        pas = o->pas;
                        if (o->operandFlags & 0x100) {
                            globalMods = 1;
                            safeKills = 0;
                            safeRefs = 0;
                            safeKillTree = 0;
                            safeRefTree = 0;
                        }
                    } else {
                        pas = o->setIndex;
                    }
                    unsigned real = ItfGetRealIndex(pas);
                    SbvSetBit(refPas, real);
                    if (ItfIsAggregatePasIndex(real)) {
                        tagBV *parts = ItfGetAggregatePasIndexComponents(real);
                        if (parts)
                            SbvOr(refPas, parts);
                    }
                    if (safeRefs || !unknownRefs) {
                        for (tagPAS *p = ItfGetPas(pas); p; p = p->next) {
                            if (p->sym->kind == 7 || p->sym->kind == 8) {
                                tagSYMBOL *global = p->sym->symbol;
                                if (IsSafeGlobal(global)) {
                                    if (safeRefs)
                                        safeRefTree = SsrTreeAddSymToTree(safeRefTree, safeRefSyms, global, MEMPOOL_SUMMARY);
                                } else if (!unknownRefs) {
                                    refTree = SsrTreeAddSymToTree(refTree, refSyms, global, MEMPOOL_SUMMARY);
                                }
                            }
                        }
                    }
                } else if (o->kind == 2) {
                    if (o->operandFlags & 0x100) {
                        globalMods = 1;
                        safeKills = 0;
                        safeRefs = 0;
                        safeKillTree = 0;
                        safeRefTree = 0;
                    }
                    if ((o->sym->kind == 7 || o->sym->kind == 8) && Read_symbol(Read_base(o->sym))) {
                        tagSYMBOL *global = Read_symbol(Read_base(o->sym));
                        if (IsSafeGlobal(global)) {
                            if (safeRefs)
                                safeRefTree = SsrTreeAddSymToTree(safeRefTree, safeRefSyms, global, MEMPOOL_SUMMARY);
                        } else if (!unknownRefs) {
                            refTree = SsrTreeAddSymToTree(refTree, refSyms, global, MEMPOOL_SUMMARY);
                        }
                    }
                }
            }
        }

        if (!infinite)
            infinite = IsInfiniteLoop(t);
    }

    if (tls_0.field_1073c == 1 && willReturn)
        Info(symbol)->set_ipPogoWillReturn(true);
    if (infinite)
        Info(symbol)->set_hasInfiniteLoop(true);

    killTree = SsrTreeCompressTree(killTree, killSyms, MEMPOOL_SUMMARY);
    refTree = SsrTreeCompressTree(refTree, refSyms, MEMPOOL_SUMMARY);
    safeKillTree = SsrTreeCompressTree(safeKillTree, safeKillSyms, MEMPOOL_SUMMARY);
    safeRefTree = SsrTreeCompressTree(safeRefTree, safeRefSyms, MEMPOOL_SUMMARY);
    // Locals: the original has each value before it asks CanWriteRealValue.
    tagSSRTREE *killed = unknownKills ? 0 : killTree;
    Info(symbol)->set_ipKilledGlobs(killed);
    tagSSRTREE *refd = unknownRefs ? 0 : refTree;
    Info(symbol)->set_ipRefdGlobs(refd);
    tagSSRTREE *killedSafe = safeKills ? safeKillTree : 0;
    Info(symbol)->set_ipKilledSafeGlobs(killedSafe);
    tagSSRTREE *refdSafe = safeRefs ? safeRefTree : 0;
    Info(symbol)->set_ipRefdSafeGlobs(refdSafe);
    if (!unknownKills && !globalMods && !killTree && !safeKillTree)
        Info(symbol)->set_ipNoGlobalStateMods(true);
    else
        Info(symbol)->set_ipNoGlobalStateMods(false);
    if (!unknownRefs && !globalRefs && !refTree && !safeRefTree)
        Info(symbol)->set_ipNoGlobalStateRefs(true);
    else
        Info(symbol)->set_ipNoGlobalStateRefs(false);
    Info(symbol)->set_ipNoUnknownKills(!unknownKills);
    Info(symbol)->set_ipNoUnknownRefs(!unknownRefs);
    Info(symbol)->set_ipSafeGlobalNotKilled(safeKills != 0);
    Info(symbol)->set_ipSafeGlobalNotRefd(safeRefs != 0);

    // A parameter whose memory no operand touches is not written or read through after all.
    if (!unknownKills && !globalMods) {
        tagBV *params = Known(symbol)->get_ipKillDerefParamsBv();
        tagSBVNEXTPOS pos;
        for (unsigned long i = SbvNextEx(params, &pos); i != (unsigned long)-1; i = SbvNextEx(0, &pos))
            if (!SbvAnyCommon(tls_0.paramPas[i], killPas))
                SbvClrBit(params, i);
    }
    if (!unknownRefs && !globalRefs) {
        tagBV *params = Known(symbol)->get_ipRefDerefParamsBv();
        tagSBVNEXTPOS pos;
        for (unsigned long i = SbvNextEx(params, &pos); i != (unsigned long)-1; i = SbvNextEx(0, &pos))
            if (!SbvAnyCommon(tls_0.paramPas[i], refPas))
                SbvClrBit(params, i);
    }
    SbvFree(killPas);
    SbvFree(refPas);
    for (int i = 0; i < tls_0.paramCount; ++i)
        SbvFree(tls_0.paramPas[i]);

    // Nothing is written, or read: the calls of the function by itself need no sets of locations for that.
    if (!unknownKills && !globalMods && !killTree && !Known(symbol)->get_ipKillDerefParamsBv()->first && !safeKillTree) {
        for (RecursiveCall *c = calls; c; c = c->next) {
            Tuple *call = c->call;
            for (Tuple *o = call->dst, *next; o; o = next) {
                next = o->next;
                if (o->kind == 0xb)
                    Tuple::RemoveDst(call, o);
            }
        }
    }
    if (!unknownRefs && !globalRefs && !refTree && !Known(symbol)->get_ipRefDerefParamsBv()->first && !safeRefTree) {
        for (RecursiveCall *c = calls; c; c = c->next) {
            Tuple *call = c->call;
            for (Tuple *o = call->src, *next; o; o = next) {
                next = o->next;
                if (o->kind == 0xb)
                    Tuple::RemoveSrc(call, o);
            }
        }
    }
    if (!otherIntrinsics)
        Info(symbol)->set_ipHasOnlyCanCseIntrinsics(true);
    SbvFree(killSyms);
    SbvFree(refSyms);
    SbvFree(safeKillSyms);
    SbvFree(safeRefSyms);
    tls_0.line = 0;
    // The results are not used; they were probably printed or asserted on.
    Info(symbol)->get_ipKillDerefParamsBv();
    Info(symbol)->get_ipRefDerefParamsBv();
    Info(symbol)->get_ipReturnedParamsBv();
    Info(symbol)->get_ipNotGlobalParamsBv();
}
