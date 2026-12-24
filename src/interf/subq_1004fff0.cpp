// build: ltcg /Ob1
// ItfFuncInterf2 (interf.obj): walks a function's code once more after ItfSummarizeFuncInterf and records for its
// callers which globals it writes and reads, directly or through what it calls, and whether it always returns.
#include "accessors.h"

extern "C" void _ReadWriteBarrier(void);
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
    __forceinline void set_ipKilledGlobs(tagSSRTREE *tree) { if (CanWriteRealValue()) ipKilledGlobs = tree; }
    __forceinline void set_ipRefdGlobs(tagSSRTREE *tree) { if (CanWriteRealValue()) ipRefdGlobs = tree; }
    __forceinline void set_ipKilledSafeGlobs(tagSSRTREE *tree) { if (CanWriteRealValue()) ipKilledSafeGlobs = tree; }
    __forceinline void set_ipRefdSafeGlobs(tagSSRTREE *tree) { if (CanWriteRealValue()) ipRefdSafeGlobs = tree; }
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
    unsigned opcode;                // 0x08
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
// c2 knows which arguments are read, and how a bool is passed. set_ipHasOnlyCanCseIntrinsics is only declared: other
// files call it too, and with its body and the one call here, always with true, c2 would drop the argument.
// set_ipPogoWillReturn and set_hasInfiniteLoop have no other caller: there c2 does so in the original too, and their
// code in bottomup.cpp only sets the bit.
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
__declspec(noinline) void BottomUpInformation::set_ipPogoWillReturn(bool value)
{
    if (CanWriteRealValue())
        ipPogoWillReturn = value;
}
__declspec(noinline) void BottomUpInformation::set_hasInfiniteLoop(bool value)
{
    if (CanWriteRealValue())
        hasInfiniteLoop = value;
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

CHECKED_READ(kind)
static __forceinline unsigned short LineOf(Tuple *t) { unsigned short line = t->line; __assume(t != 0); return line; }
static __forceinline unsigned short IntrinOf(Tuple *t) { unsigned short number = t->intrinNum; __assume(t != 0); return number; }
static __forceinline unsigned HasSummary(tagSYMBOL *s) { unsigned v = s->hasSummary; __assume(s != 0); return v; }

// The information in a symbol's summary, which must be there.
static __forceinline BottomUpInformation *Info(tagSYMBOL *symbol)
{
    FuncSummary *summary = symbol->summary;
    __assume(summary != 0);
    return &summary->bottomUp;
}

// Sets the current line. The barrier keeps the store in its place: the original reads the instruction's line again
// after it, and loads nothing before it.
static __forceinline void SetLine(int line)
{
    tls_0.line = line;
    _ReadWriteBarrier();
}

// Whether a callee's use of this global can be left out of what blocks an optimisation of the caller.
static __forceinline bool IsSafeGlobal(tagSYMBOL *symbol)
{
    return !(symbol->flags & 0x2000) && tls_0.field_ec34->field_38 != 0;
}

// Whether control may stay at this instruction for ever: a jump to the label right before it, or a call that does.
static __forceinline bool IsInfiniteLoop(Tuple *t)
{
    // The first test reads the kind for itself: so the second one is still made after the first case, as in the original.
    unsigned char kind = t->kind;
    if (Read_kind(t) == 0x11) {
        if (t->condSetterList == 0 && t->opcode != 0x54d
            && (t->opcode <= 0x5bb || t->opcode >= 0x71d || t->opcode == 0x627 || t->opcode == 0x63f
                || t->opcode == 0x6ae || t->opcode == 0x6af)) {
            Tuple *label = t->src->symbol->label;
            if (Tuple::FindPrevLabelOrInstr(t) == label)
                return true;
        }
    }
    if (kind == 0xe) {
        tagSYMBOL *callee = Tuple::GetCallFeSym(t);
        if (callee && HasSummary(callee) && callee->summary && Info(callee)->get_hasInfiniteLoop())
            return true;
    }
    return false;
}

// @ 0x1004fff0 forced 0,1,2,20,21,22,23,24,25,26,27,28,29,30,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,43,44,45,46,47,48,49,36,37,38,39,40,41,42,50,51,52,53,162,163,216,217,218,54,55,56,57,58,122,123,124,125,145,146,147,148,149,150,151,152,153,154,155,127,128,129,142,143,144,184,69,70,71,72,172,173,219,220,221,242,126,59,60,61,62,63,64,65,66,67,68,73,74,75,76,77,78,79,80,81,82,83,88,89,94,95,98,101,141,140,102,111,108,112,118,119,120,121,130,131,132,133,134,135,136,137,138,139,84,85,86,87,96,97,166,167,169,170,103,104,105,106,107,227,228,229,230,231,109,110,90,91,92,93,99,100,196,197,198,199,200,113,114,115,116,117,232,171,156,157,158,159,160,161,31,32,33,34,35,178,179,180,205,206,185,186,187,207,176,177,181,182,164,165,201,188,189,245,190,191,246,3,4,183,174,175,211,212,213,209,210,168,239,240,241,208,222,223,224,225,226,203,204,243,195,214,215,244,202,193,194,192,247,248/249,250,251,252,253,254,255,256,257,258,259,260,261,262,263,264,265,266,267,268,269,270,271,272,273,233,234,235,236,237,238; speed off; counts entry=100000 fill L3#1=99800/200 L6#1=4754/95046 L6#2=0/95046 L6#3=95046/0 L32#1=99800/2894372 L33#1=1672316/1222056 L38#1=1672316/0 L47#1=3345/1668971 L47#2=3338/1665633 L47#3=1657129/8504 L47#5=1913/6515 L47#6=852/5663 L47#7=11/5652 L52#1=1590088/82228 L54#1=1388/80840 L54#2=80840/0 L61#1=571/80269 L61#2=53779/26490 L70#1=25729/761 L70#2=723/38 L72#1=26205/285 L72#2=247/38 L74#1=24683/1807 L74#2=1803/4 L77#1=24683/1807 L77#2=1803/4 L80#1=26490/0 L93#1=3180/1586908 L93#2=1578385/8523 L93#3=8333/190 L98#1=17/8316 L100#2=3365/7 L100#3=3661/1290 L104#1=1670928/0 L113#1=182580/1488348 L113#2=126766/1361582 L113#3=896185/465397 L114#1=774743/605456 L115#1=65969/539487 L115#2=535037/4450 L119#1=65978/0 L131#1=70266/153 L133#1=1/152 L136#1=68841/1578 L136#2=1575/3 L137#1=68844/70023 L138#1=2415/67608 L138#2=67473/135 L143#1=1725/823 L149#1=385413/149624 L151#1=148046/1578 L158#1=4450/145174 L158#2=144884/290 L158#3=9/4731 L161#1=40/1 L163#1=2183/2507 L171#1=190035/1480893 L171#2=2962/1477931 L171#3=896014/581917 L172#1=774914/1394285 L173#1=163414/1230871 L173#2=1227365/3506 L175#1=3506/163414 L177#1=163094/327 L189#1=166586/334 L194#1=166586/334 L194#2=191/143 L195#1=166729/171416 L196#1=3696/167720 L196#2=167385/335 L201#1=2761/1266 L207#1=725862/501503 L209#1=500500/1003 L216#1=4726/496777 L216#2=495783/994 L216#3=2/992 L221#1=2962/2104 L229#1=3342/1667586 L233#1=99800/0 L235#1=99800/0 L246#1=43511/56289 L246#2=14643/41646 L246#3=513/41133 L246#4=82/41051 L250#1=49671/50129 L250#2=21109/29020 L250#3=76/28944 L250#4=58/28886 L260#1=43509/56291 L260#2=14643/41648 L263#1=41648/6086 L267#1=49672/50128 L267#2=21109/29019 L270#1=29019/1369 L276#1=193514/113702 L280#2=14643/41647 L280#3=513/41134 L280#4=2853/38281 L280#5=77/38204 L281#1=38204/153 L290#1=49671/50129 L290#2=21109/29020 L290#3=76/28944 L290#4=58/28886 L290#5=58/28828 L291#1=28828/116 L300#1=7264/92536; lines docs/forced/1004fff0.txt
void ItfFuncInterf2(tagFUNC *func)
{
    int infinite = 0;
    if (!tls_0.field_ebcc)
        return;
    int willReturn = 1;                                 // unless one of three flags is set, each with a test of its own
    if ((func->flags & 0x4000000) || (func->flags & 0x800000) || (func->flags & 0x200000)) {
        willReturn = 0;
    }

    tagSYMBOL *symbol = func->symbol;
    int unknownKills = !Info(symbol)->get_ipNoUnknownKills();
    int unknownRefs = !Info(symbol)->get_ipNoUnknownRefs();
    int globalMods = !Info(symbol)->get_ipNoGlobalStateMods();
    int globalRefs = !Info(symbol)->get_ipNoGlobalStateRefs();
    tagSSRTREE *killTree = Info(symbol)->get_ipKilledGlobs();
    tagSSRTREE *refTree = Info(symbol)->get_ipRefdGlobs();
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
        SetLine(t->line);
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
                if (!Info(callee)->get_ipSafeGlobalNotKilled())
                    safeKills = 0;
                if (!Info(callee)->get_ipSafeGlobalNotRefd())
                    safeRefs = 0;
                if (!Info(callee)->get_ipNoGlobalStateMods())
                    globalMods = 1;
                if (!Info(callee)->get_ipNoGlobalStateRefs())
                    globalRefs = 1;
                if (!unknownKills && Info(callee)->get_ipKilledGlobs())
                    killTree = SsrTreeAddTreeToTree(killTree, killSyms, Info(callee)->get_ipKilledGlobs(), MEMPOOL_SUMMARY);
                if (!unknownRefs && Info(callee)->get_ipRefdGlobs())
                    refTree = SsrTreeAddTreeToTree(refTree, refSyms, Info(callee)->get_ipRefdGlobs(), MEMPOOL_SUMMARY);
                if (safeKills && Info(callee)->get_ipKilledSafeGlobs())
                    safeKillTree = SsrTreeAddTreeToTree(safeKillTree, safeKillSyms,
                                                        Info(callee)->get_ipKilledSafeGlobs(), MEMPOOL_SUMMARY);
                if (safeRefs && Info(callee)->get_ipRefdSafeGlobs())
                    safeRefTree = SsrTreeAddTreeToTree(safeRefTree, safeRefSyms,
                                                       Info(callee)->get_ipRefdSafeGlobs(), MEMPOOL_SUMMARY);
                if (callee->field_5c & 0x20000) {
                    unknownKills = 1;
                    unknownRefs = 1;
                }
                if (!Info(callee)->get_ipHasOnlyCanCseIntrinsics())
                    otherIntrinsics = 1;
            } else {
                unknownRefs = 1;
                unknownKills = 1;
                safeKills = 0;
                safeRefs = 0;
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
                if (!callee || !HasSummary(callee) || !Info(callee)->get_ipPogoWillReturn())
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
                    tagSYM *sym = o->sym;
                    if (o->operandFlags & 0x100) {
                        unknownKills = 1;
                        safeKills = 0;
                        safeRefs = 0;
                        safeKillTree = 0;
                        safeRefTree = 0;
                    }
                    if ((sym->kind == 7 || sym->kind == 8) && sym->base->symbol) {
                        tagSYMBOL *global = sym->base->symbol;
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
                    tagSYM *sym = o->sym;
                    if (o->operandFlags & 0x100) {
                        globalMods = 1;
                        safeKills = 0;
                        safeRefs = 0;
                        safeKillTree = 0;
                        safeRefTree = 0;
                    }
                    if (sym->kind == 7 || (sym->kind == 8 && sym->base->symbol)) {
                        tagSYMBOL *global = sym->base->symbol;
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
    Info(symbol)->set_ipKilledGlobs(unknownKills ? 0 : killTree);
    Info(symbol)->set_ipRefdGlobs(unknownRefs ? 0 : refTree);
    Info(symbol)->set_ipKilledSafeGlobs(safeKills ? safeKillTree : 0);
    Info(symbol)->set_ipRefdSafeGlobs(safeRefs ? safeRefTree : 0);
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
        tagBV *params = Info(symbol)->get_ipKillDerefParamsBv();
        tagSBVNEXTPOS pos;
        for (unsigned long i = SbvNextEx(params, &pos); i != (unsigned long)-1; i = SbvNextEx(0, &pos))
            if (!SbvAnyCommon(tls_0.paramPas[i], killPas))
                SbvClrBit(params, i);
    }
    if (!unknownRefs && !globalRefs) {
        tagBV *params = Info(symbol)->get_ipRefDerefParamsBv();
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
    if (!unknownKills && !globalMods && !killTree && !Info(symbol)->get_ipKillDerefParamsBv()->first && !safeKillTree) {
        for (RecursiveCall *c = calls; c; c = c->next) {
            Tuple *call = c->call;
            for (Tuple *o = call->dst, *next; o; o = next) {
                next = o->next;
                if (o->kind == 0xb)
                    Tuple::RemoveDst(call, o);
            }
        }
    }
    if (!unknownRefs && !globalRefs && !refTree && !Info(symbol)->get_ipRefDerefParamsBv()->first && !safeRefTree) {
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
        symbol->summary->bottomUp.set_ipHasOnlyCanCseIntrinsics(true);
    SbvFree(killSyms);
    SbvFree(refSyms);
    SbvFree(safeKillSyms);
    SbvFree(safeRefSyms);
    SetLine(0);
    // The results are not used; they were probably printed or asserted on. These last calls reach the summary without Info.
    symbol->summary->bottomUp.get_ipKillDerefParamsBv();
    symbol->summary->bottomUp.get_ipRefDerefParamsBv();
    symbol->summary->bottomUp.get_ipReturnedParamsBv();
    symbol->summary->bottomUp.get_ipNotGlobalParamsBv();
}
