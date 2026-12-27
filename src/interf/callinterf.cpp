// build: ltcg
// What a call may read and write (interf.obj): ItfBuildCallInterf works out the summary of the call, and
// ItfBuildOneSideCallInterf adds the symbol sets for one side of it.
#include "accessors.h"

CHECKED_READ(definition)
CHECKED_READ(info)
CHECKED_READ(kind)
CHECKED_READ(members)
CHECKED_READ(next)
CHECKED_READ(root)
CHECKED_READ(src)
CHECKED_READ(sym)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;
};
enum tagMEMPOOL { SummaryPool = 8, ArgumentPool = 9 };
struct tagBLOCK;
struct tagSYMBOL;
struct tagSSRTREE;
struct tagSYM;

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[0x16];
    tagSYM *sym;
    char field_28[8];
    Tuple *src, *dst;
    char field_38[9];
    unsigned char field_41;

    static tagSYMBOL *GetCallFeSym(Tuple *call);
    static Tuple *AppendSrcSymSet(Tuple *tuple, unsigned pas);
    static Tuple *AppendDstSymSet(Tuple *tuple, unsigned pas);
};
enum { SymOperand = 1, IndirOperand = 2, AddressOperand = 3, CallTuple = 0xe, IndirectCallTuple = 0x12 };

struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    char field_8[3];
    unsigned char flags;
    tagSYM *root;
    char field_10[8];
    Tuple *definition;
    char field_1c[0x1c];
    tagPAS *members;
};

class BottomUpInformation {
public:
    tagBV *get_ipRefDerefParamsBv();
    tagBV *get_ipKillDerefParamsBv();
    tagBV *get_ipNotGlobalParamsBv();
    tagBV *get_ipReturnedParamsBv();
    tagSSRTREE *get_ipRefdGlobs();
    tagSSRTREE *get_ipKilledGlobs();
    tagSSRTREE *get_ipRefdSafeGlobs();
    tagSSRTREE *get_ipKilledSafeGlobs();
    bool get_ipNoUnknownKills();
    bool get_ipNoUnknownRefs();
    bool get_ipSafeGlobalNotKilled();
    bool get_ipSafeGlobalNotRefd();
};
struct CallInfo {
    char field_0[0x50];
    BottomUpInformation summary;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned char flags;
    char field_21[0x13];
    unsigned char kind;
    char field_35[6];
    union {
        unsigned field_3b;
        struct { unsigned bits_3b : 15, external : 1; };
    };
    char field_3f[4];
    union { unsigned char field_43; unsigned char thisPointer : 1; };
    char field_44[0x14];
    CallInfo *info;
    unsigned char field_5c;
};
#pragma pack(pop)
struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;
};

struct VectorPools {
    tagSBV *first[47], *last[47];
    tagBV *vectors[47];
};
struct ThreadState {
    char field_0[0x448];
    VectorPools pools;
    char field_67c[0xdcc4 - 0x67c];
    tagFUNC *function;
    char field_dcc8[0x30];
    int withoutSummaries;
    char field_dcfc[0x20];
    tagSYMBOL *functionSymbol;
    char field_dd20[0xf08];
    tagSYM *globals, *safeGlobals;
    int field_ec30;
    unsigned safePas;
    char field_ec38[0x50];
    unsigned side;
};
struct ThreadBlock { char field_0[8]; ThreadState state; };
__declspec(thread) ThreadBlock tls_0;

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7a98;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7a94;

typedef Tuple *(*AppendSet)(Tuple *, unsigned);
void ItfAddRestrictUserVarDerefSideEffect(Tuple *, tagBV *, unsigned, tagBLOCK *);
void ItfBuildNoAliasCallInterf(Tuple *, tagBV *, unsigned, tagBLOCK *);
unsigned ItfSrcPtrInterf(Tuple *, tagBV *, unsigned, tagBLOCK *);
int WpaTupIsNoAliasCall(Tuple *);
int ItfArgIsStructurePassedByValue(Tuple *);
void ProcessOprGoingGlobal(Tuple *, tagBV *);
int SSGetIsBottomUpSafe(tagSYMBOL *);
int MscNumFormalParameters(tagSYMBOL *);
int ItfAppendPasFromSsrTree(tagSSRTREE *, tagSYM *, Tuple *, AppendSet);
unsigned ItfIntrinArgInterf(Tuple *, tagBV *, unsigned, tagBLOCK *);
unsigned IndirPasAux(tagSYM *, tagBV *, unsigned, tagBLOCK *, int *);
unsigned SSGetPASIndex(tagSYMBOL *);
int SsrTreeFindSymInTree(tagSSRTREE *, tagSYMBOL *);
tagBV *BvAllocPbv(tagMEMPOOL);
void BvFreePbv(tagBV *);
tagSBV *SbvGetOrAddNode(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvCopy(tagBV *, tagBV *);

// As in src/bitvect/storage.cpp, so that the link sees which registers it leaves alone.
__declspec(noinline) void SbvFreeList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if (tls_0.state.pools.first[pool])
            tls_0.state.pools.last[pool]->next = bv->head;
        else
            tls_0.state.pools.first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                tls_0.state.pools.last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

// A bit test whose value is the masked bit, as `and` leaves it (the original does not use `test` here).
static __forceinline int IsSymbolOperand(Tuple *operand)
{
    int mask = 1 << Read_kind(operand);
    mask &= 1 << SymOperand | 1 << IndirOperand;
    return mask;
}

static __forceinline int IsArgument(Tuple *operand)
{
    if (!IsSymbolOperand(operand) || !operand->sym->definition)
        return false;
    Tuple *def = Read_definition(Read_sym(operand));
    return def->opcode == 0x50d || def->opcode == 0x524;
}

// The same test with plain reads, for the arguments of a call whose effects are known.
static __forceinline bool IsPlainArgument(Tuple *operand)
{
    return ((1 << operand->kind) & 6) && operand->sym->definition &&
           (operand->sym->definition->opcode == 0x50d || operand->sym->definition->opcode == 0x524);
}

static __forceinline void AddBit(tagBV *set, unsigned long bit)
{
    tagSBV *word = SbvGetOrAddNode(set, bit);
    word->bits |= BIT_masks[bit & 63];
}

static __forceinline bool IsPointer(Tuple *operand)
{
    return (operand->sym->flags & 0x20) != 0;
}

static __forceinline BottomUpInformation *Summary(tagSYMBOL *callee)
{
    CallInfo *info = Read_info(callee);
    __assume(info != 0);
    return &info->summary;
}

static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = pool;
    return set;
}

static __forceinline int IsThis(tagSYMBOL *symbol)
{
    int flag = symbol->field_43;
    flag &= 1;
    return flag;
}

// The address of the `this` parameter.
static __forceinline bool IsSpecialArgument(Tuple *arg)
{
    if (!IsSymbolOperand(arg) || !Read_definition(arg->sym) || Read_definition(Read_sym(arg))->opcode != 0x50d)
        return false;
    Tuple *src = Read_definition(Read_sym(arg))->src;
    if (Read_kind(src) != AddressOperand || !src->sym->root->root->symbol)
        return false;
    return IsThis(src->sym->root->symbol) != 0;
}

// As SbvTestBit, but inline: the nodes are sorted by their first bit.
static __forceinline tagSBV *FindNode(tagBV *set, unsigned base)
{
    for (tagSBV *node = set->head; node; node = node->next) {
        if (node->firstBit >= base) {
            if (node->firstBit != base)
                return 0;
            return node;
        }
    }
    return 0;
}

static __forceinline bool Contains(tagBV *set, unsigned bit)
{
    tagSBV *word = FindNode(set, bit & ~63u);
    return word && (word->bits & BIT_masks[bit & 63]) != 0;
}

static __forceinline unsigned ArgumentPas(Tuple *source, tagBV *defs, unsigned pas, tagBLOCK *block)
{
    if (Read_kind(source) == AddressOperand)
        return SSGetPASIndex(Read_root(source->sym)->symbol);
    if (Read_kind(source) == IndirOperand || source->kind == SymOperand)
        return IndirPasAux(Read_sym(source), defs, pas, block, 0);
    return pas;
}

// @ 0x100d1330 forced 0,1,2,3,4,6,7,5,8,9,10,16,17,18,35,57,11,12,13,14,15,32,33,23,24,38,39,40,27,25,28,29,19,20,21,30,31,36,37,56~,26,22,58,41,42,43,44,61,62,63,69,70,71,72,45,46,50,51,52,53,55,47,48,49,59,64,65,73,74,66,67,68,75,54~,60,34; speed off; frame align pad; counts entry=10000000 fill L2#1=20000/9980000 L2#2=9960040/19960 L4#1=2300879/7699121 L6#1=7699121/42267379 L10#2=35593/17760937 L25#1=2559177/7440823 L26#1=7366385/74438 L28#1=2554060/5117 @143=2557 @144=2560 L31#2=1707/1706 L33#1=1280/1280 L35#1=1599/1599 L15#1=2296277/4602 L17#1=2300879/6033945 L20#1=3315919/74215 L15#2=9/4593 L33#2=1918/1919 @141=853 @142=853; reg s847 ecx; reg _safeSym$1 ecx
__declspec(noinline) void ItfBuildOneSideCallInterf(int known, AppendSet append, Tuple *call, tagSYMBOL *, Tuple *arg,
                                                    unsigned callPas, tagBV *params, tagBV *defs, unsigned pas,
                                                    tagBLOCK *block, tagSSRTREE *globals, int allSafe, tagSSRTREE *safe)
{
    unsigned index = call->kind == CallTuple && (call->field_41 & 8) ? 1 : 0;
    unsigned ordinal = index;
    if (!known) {
        append(call, callPas);
        for (; arg; arg = arg->next) {
            if (!IsArgument(arg))
                continue;
            tagSYM *sym = Read_sym(arg);
            if (IsSpecialArgument(arg) || (params && Contains(params, ordinal)))
                append(call, ArgumentPas(Read_definition(sym)->src, defs, pas, block));
            ++ordinal;
        }
    } else {
        if (globals && !ItfAppendPasFromSsrTree(globals, tls_0.state.globals, call, append))
            append(call, SSGetPASIndex(g_103e7a94.value));
        for (; arg; arg = arg->next) {
            if (!IsPlainArgument(arg))
                continue;
            if (SbvTestBit(params, index))
                append(call, ItfIntrinArgInterf(arg, defs, pas, block));
            ++index;
        }
    }
    if (allSafe) {
        if (State()->safeGlobals->members)
            append(call, tls_0.state.safePas);
    } else if (safe) {
        tagSYM *safeSym = State()->safeGlobals;
        tagPAS *member = Read_members(safeSym);
        while (member && SsrTreeFindSymInTree(safe, member->sym->symbol))
            member = member->next;
        if (!member && safeSym->members)
            append(call, State()->safePas);
        else if (!ItfAppendPasFromSsrTree(safe, safeSym, call, append))
            append(call, SSGetPASIndex(g_103e7a98.value));
    }
}

static __forceinline int IsExternal(tagSYMBOL *symbol)
{
    int bits = symbol->field_3b >> 15;
    bits &= 1;
    return bits;
}

// Only a callee whose code was seen first has a summary; one from another module has to be safe as well.
// `checkSafe > 0` says the same as `checkSafe`: written alike, the compiler folds the last test into the one before.
static __forceinline bool HasSummary(Tuple *call, tagSYMBOL *callee)
{
    if (!CGnodes.value || tls_0.state.withoutSummaries || !callee || callee == tls_0.state.functionSymbol || callee->kind != 4)
        return false;
    unsigned checkSafe = IsExternal(callee);
    return (!checkSafe || (callee->field_5c & 2)) && callee->info && (checkSafe || !WpaTupIsNoAliasCall(call)) &&
           (!(checkSafe > 0) || SSGetIsBottomUpSafe(callee)) && Summary(callee)->get_ipRefDerefParamsBv();
}

// @ 0x100d0d40 forced 0,1,2,17,18,19,56,57,58,83,90,91,84,85,92,98,99,95,96,97,3,4,104,5,6,7,8,9,10,37,38,41,42,43,62,63,39,40,11,12,13,24,50,51,52,66,67,68,25,14,15,26,27,16,28,29,30,31,32,33,34,53,54,55,82,71,73,77,79,76,35,36,20,44,22,23,45,46,47,59,60,61,86,87,48,49,100,101,103,102,64,65,69,70,74,75,78~,107,108,109,110,111,105,106,113,81~,72,80,21/112,93,94~,114,115,88,89; speed off; frame align pad; counts entry=10000000 fill L6#1=10000000/0 L29#1=9955337/44663 L29#5=9977028/19994 L29#4=19954/9957074 L32#1=4944171/5055829 L32#2=5045717/10112 @275=10970 @276=5473931 L54#2=19876/9918031 @273=5473931 @274=10043204 L62#1=4939172/5050716 L66#1=5050716/8953273 L124#1=4939172/5050716 L124#2=10101/5040615 L37#2=439184/4504987 L38#1=9010/4495977 L38#2=4495977/0 L39#1=4504987/0 @195=9010 @196=4495977 L48#1=11154492/22354 L48#3=4580901/6584768 L48#4=5244414/1340354 @193=4495977 @194=11388522 L85#1=4929294/9878 L93#1=4929294/9878 L17#1=4880229/9780 L48#5=1095980/244374 L29#2=29775/14888 L48#2=11177/11177 @447=4939 @448=4939 L99#1=1235/1235 @445=4939 @446=4940 L19#1=4890/4890 L100#1=309/309 L105#1=309/309
void ItfBuildCallInterf(Tuple *call, tagBV *defs, unsigned pas, tagSYM *, tagBLOCK *block)
{
    int fixed = 0;
    int variadic = 0;
    tagSYMBOL *callee;
    Tuple *args;
    if (call->kind == IndirectCallTuple) {
        callee = (tagSYMBOL *)call->src->next->next->sym->definition->src->sym;
        args = Read_next(call->src->next)->next;
    } else {
        callee = Tuple::GetCallFeSym(call);
        args = call->src;
    }

    int useSummary;
    if (HasSummary(call, callee)) {
        useSummary = 1;
        if (callee->flags & 0x40) {
            variadic = 1;
            if (IsExternal(callee))
                fixed = MscNumFormalParameters(callee) - 1;
        } else {
            variadic = 0;
        }
    } else {
        useSummary = 0;
    }

    if ((!callee && call->src->kind == IndirOperand && IsPointer(call->src)) ||
        call->src->opcode == 0x4fc || call->src->opcode == 0x500)
        Tuple::AppendSrcSymSet(call, ItfSrcPtrInterf(call->src, defs, pas, block));

    if (!useSummary && WpaTupIsNoAliasCall(call)) {
        ItfBuildNoAliasCallInterf(call, defs, pas, block);
        return;
    }

    if (useSummary && Summary(callee)->get_ipNotGlobalParamsBv()) {
        int index = call->kind == CallTuple && (call->field_41 & 8) ? 1 : 0;
        if (call->kind == IndirectCallTuple) {
            ProcessOprGoingGlobal(Read_src(call->src->sym->definition), defs);
            ProcessOprGoingGlobal(Read_src(call->src->next->sym->definition), defs);
        }
        for (Tuple *arg = args; arg; arg = arg->next) {
            if (!IsArgument(arg))
                continue;
            if (variadic && index >= fixed)
                ProcessOprGoingGlobal(Read_src(Read_sym(arg)->definition), defs);
            else if (!SbvTestBit(Summary(callee)->get_ipNotGlobalParamsBv(), index) ||
                     (call->dst && SbvTestBit(Summary(callee)->get_ipReturnedParamsBv(), index)))
                ProcessOprGoingGlobal(Read_src(arg->sym->definition), defs);
            ++index;
        }
    } else {
        for (Tuple *passed = call->src; passed; passed = passed->next) {
            if (IsArgument(passed) && !ItfArgIsStructurePassedByValue(passed))
                ProcessOprGoingGlobal(Read_src(passed->sym->definition), defs);
        }
    }

    int knownRefs, knownKills, safeNotRefd, safeNotKilled;
    tagBV *refs, *kills;
    tagSSRTREE *refGlobals, *killGlobals, *safeRefs, *safeKills;
    if (useSummary) {
        knownKills = Summary(callee)->get_ipNoUnknownKills() != 0;
        knownRefs = Summary(callee)->get_ipNoUnknownRefs() != 0;
        refs = Summary(callee)->get_ipRefDerefParamsBv();
        kills = Summary(callee)->get_ipKillDerefParamsBv();
        refGlobals = Summary(callee)->get_ipRefdGlobs();
        killGlobals = Summary(callee)->get_ipKilledGlobs();
        safeNotKilled = Summary(callee)->get_ipSafeGlobalNotKilled();
        if (State()->function->flags & 0x800) {
            safeNotRefd = 0;
            safeRefs = 0;
        } else {
            safeNotRefd = Summary(callee)->get_ipSafeGlobalNotRefd();
            safeRefs = Summary(callee)->get_ipRefdSafeGlobs();
        }
        safeKills = Summary(callee)->get_ipKilledSafeGlobs();
        if (variadic) {
            int position = 0;
            for (Tuple *extra = args; extra; extra = extra->next) {
                if (!IsArgument(extra))
                    continue;
                // Each qualifying argument starts from the original summary.
                if (position >= fixed && IsPointer(extra)) {
                    if (refs) {
                        refs = NewSet(SummaryPool);
                        SbvCopy(refs, Summary(callee)->get_ipRefDerefParamsBv());
                        SbvSetBit(refs, position);
                    }
                    if (kills) {
                        kills = NewSet(SummaryPool);
                        SbvCopy(kills, Summary(callee)->get_ipKillDerefParamsBv());
                        SbvSetBit(kills, position);
                    }
                }
                ++position;
            }
        }
    } else {
        knownRefs = knownKills = 0;
        refs = NewSet(ArgumentPool);
        unsigned char ordinal = 0;
        for (Tuple *actual = call->src->next; actual; actual = actual->next) {
            if (!IsArgument(actual))
                continue;
            if (IsPointer(actual))
                AddBit(refs, ordinal);
            ++ordinal;
        }
        kills = refs;
        killGlobals = refGlobals = 0;
        safeNotRefd = safeNotKilled = 0;
        safeKills = safeRefs = 0;
    }

    State()->side = 2;
    ItfBuildOneSideCallInterf(knownRefs, Tuple::AppendSrcSymSet, call, callee, args, pas,
                              refs, defs, pas, block, refGlobals, !safeNotRefd, safeRefs);
    State()->side = 1;
    ItfBuildOneSideCallInterf(knownKills, Tuple::AppendDstSymSet, call, callee, args, pas,
                              kills, defs, pas, block, killGlobals, !safeNotKilled, safeKills);
    State()->side = 3;
    ItfAddRestrictUserVarDerefSideEffect(call, defs, pas, block);
    if (!useSummary && refs) {
        SbvFreeList(refs);
        BvFreePbv(refs);
    }
}
