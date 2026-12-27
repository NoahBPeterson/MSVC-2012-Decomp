// build: ltcg
// The value-profile passes over a function: specialise operands for their usual value, split virtual calls,
// expand the switches kept until now.
struct tagSYM;
struct tagPROBEINFO;
struct tagPOGOVALUEPROBE;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *field_0;
    Tuple *next;                                    // 0x4
    unsigned long opcode;                           // 0x8
    unsigned char kind;                             // 0xc
    unsigned char flags;                            // 0xd
    unsigned char field_e[2];
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    int field_1c;
    unsigned short line;                            // 0x20
    unsigned short field_22;
    tagSYM *sym;                                    // 0x24
    union { tagPROBEINFO *probe; struct tagBLOCK *block; }; // 0x28
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeLabel(struct tagSYMBOL *);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void MoveAfter(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void RemoveSwitch(Tuple *);
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;                             // 0x8
    char field_9[0xf];
    Tuple *def;                                     // 0x18
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                   // 0x1c
    char field_20[0xb0];
    __int64 count;                                  // 0xd0
};
struct BlockList { tagBLOCK *head; };

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0xcf];
    unsigned id;                                    // 0xcf
};
#pragma pack(pop)

struct tagSYMBOL {
    int field_0;
    char *name;                                     // 0x4
    char field_8[0x50];
    tagCALLGRAPHNODE *node;                         // 0x58
    unsigned char flags_5c;                         // 0x5c
};

struct tagFUNC {
    tagSYMBOL *sym;                                 // 0x0
    int field_4;
    BlockList *blocks;                              // 0x8
    char field_c[0x3c];
    unsigned firstLine;                             // 0x48
};

struct tagPOGOFUNCTION {
    char field_0[0x1c];
    __int64 *callCounts;                            // 0x1c
    unsigned *callProbes;                           // 0x20
};

struct tagPROBEINFO {
    tagPOGOFUNCTION *function;                      // 0x0
    int type;                                       // 0x4
    unsigned first;                                 // 0x8
    int field_c;
    unsigned *count;                                // 0x10
    __int64 **values;                               // 0x14
    union { __int64 **counts; tagPROBEINFO *targets; int cost; }; // 0x18
    __int64 *totals;                                // 0x1c
    unsigned kind;                                  // 0x20
    int field_24;
    unsigned set;                                   // 0x28  which of the two value sets the chosen value is in
    unsigned index;                                 // 0x2c  and where
    __int64 ratio;                                  // 0x30  its share of the total, in 1/100000000
    char field_38[0x10];
    unsigned char slot;                             // 0x48
};

// A case taken out of a switch.
struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    __int64 low;                                    // 0x8
    __int64 high;                                   // 0x10
    Tuple *target;                                  // 0x18
    int field_1c;
    __int64 before;                                 // 0x20
    __int64 count;                                  // 0x28
    __int64 after;                                  // 0x30
    __int64 field_38;
    int field_40;
    unsigned isDefault : 1;                         // 0x44
    unsigned hasLow : 1;
    unsigned hasHigh : 1;
};

struct tagPOGOVALUEPROBE {
    tagPOGOVALUEPROBE *next;                        // 0x0
    Tuple *label;                                   // 0x4
    Tuple *probe;                                   // 0x8
    int valueId;
    int id;
    casenode_st *cases;                             // 0x14
    char field_18[0xc];
    int isDefaultOnly;                              // 0x24
    int isSwitch;                                   // 0x28
};

struct ProfileSummary {
    char field_0[0x48];
    __int64 totalCount;                             // 0x48
};

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};

class rwlock {
public:
    void Release();
};
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (held) lock->Release(); }
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
template<class T, rwlock *&Lock> class LockedAccess { public: T value; };

extern rwlock *LtcgNonICFCandidateLock;
extern LockedAccess<tagSYMLIST *, LtcgNonICFCandidateLock> LtcgNonICFCandidateList;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern ProfileSummary *g_103fa244;

// Part of the thread's state is an object of its own at 8.
struct PogoState {
    char field_0[0x1076c];
    int noCallCount;                                // 0x1076c
};
struct ThreadBlock {
    char field_0[8];
    union {
        PogoState state;                            // 0x8
        struct {
            char field_8[0xdca8];
            unsigned fileLine;                      // 0xdcb0
            int field_dcb4[2];
            unsigned line;                          // 0xdcbc
            int field_dcc0[4];
            tagFUNC *func;                          // 0xdcd0
            char field_dcd4[0xdd08 - 0xdcd4];
            int optimizeSpeed;                      // 0xdd08
            char field_dd0c[0xdd30 - 0xdd0c];
            int switchDepth;                        // 0xdd30
            char field_dd34[0x1073c - 0xdd34];
            int instrument;                         // 0x1073c  1: probes are put in, 2: the profile is used
            char field_10740[0xc];
            int rebuilding;                         // 0x1074c
            char field_10750[0x70];
            tagPOGOFUNCTION *pogoFunction;          // 0x107c0
            char field_107c4[0x2c];
            tagPOGOVALUEPROBE *valueProbes;         // 0x107f0
            int splitCall;                          // 0x107f4
            char field_107f8[0x108b0 - 0x107f8];
            int switchCost;                         // 0x108b0
            int field_108b4;
            tagPOGOVALUEPROBE *currentSwitch;       // 0x108b8
        };
    };
};
__declspec(thread) ThreadBlock tls_0;

enum POGOCALLPROBETYPES { POGOCALLPROBE_NONE };
void PogoInsertValueCheck(tagFUNC *, Tuple *, tagPROBEINFO *, unsigned, __int64, __int64, __int64);
void FgBuildFlowGraph(tagFUNC *, int);
void FgLoopRecog(tagFUNC *, int);
int PogoFgAnnotateFlowGraph(tagFUNC *);
void PogoSwQuickSortCounts(tagPROBEINFO *, long, long);
tagSYMBOL *PogoGetVCallSymbol(unsigned);
int PogoShouldSpeculativeInline(tagCALLGRAPHNODE *, __int64, tagSYMBOL *);
void PogoInsertVCallCheck(Tuple *, tagPROBEINFO *, tagSYMBOL *, __int64, __int64, int);
char *getmem(unsigned, unsigned);
int __cdecl PogoWriteLog(const char *, ...);
int PogoGetCallCount(Tuple *, POGOCALLPROBETYPES, __int64 *);
casenode_st *PogoSwUseProfileInfo(tagPOGOVALUEPROBE *, Tuple *);
Tuple *SwGenSwitch(casenode_st *, Tuple *);
tagSYMBOL *funcnewlabel(tagFUNC *);
void PogoAnnotateValueBranch(Tuple *, __int64, __int64);
void PogoProbedTupleMismatch(tagFUNC *);

// The function's own marked definition is in src/pogo/pogo.cpp. It is here because its caller below relies on ecx
// after the call.
__declspec(noinline) void PogoSetCallProbe(unsigned index)
{
    tls_0.pogoFunction->callProbes[index] |= 0x20000000;
}

static __forceinline int Instrument()
{
    ThreadBlock *block = &tls_0;
    int instrument = block->instrument;
    __assume(block != 0);
    return instrument;
}

static __forceinline unsigned short Read_line(Tuple *t)
{
    unsigned short line = t->line;
    __assume(line <= 0xffff);
    return line;
}

// The log line and the probes made next get the line of t.
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tls_0.line = Read_line(t);
    if (Read_line(t))
        tls_0.fileLine = Read_line(t) + func->firstLine;
}

// The kinds of a set that a tuple's kind is in.
static __forceinline int KindIn(unsigned char kind, int set)
{
    int mask = (1 << kind) & set;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline Tuple *DefOf(tagSYM *sym)
{
    __assume(sym != 0);
    return sym->def;
}

// Its marked definition is in src/pogomd/probe.cpp. It is here because the loop below relies on edx after the call.
__declspec(noinline) int PogoMdValueProfileOpcode(Tuple *t)
{
    unsigned op = t->opcode;
    return op >= 0x534 && op <= 0x536;
}

// @ 0x1021be70 forced conv ?FgBuildFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1; conv ?PogoInsertValueCheck@@YIXPAUtagFUNC@@PAVTuple@@PAUtagPROBEINFO@@I_J33@Z dead=2; shrinkwrap off; reg _changed$1 eax; reg _count$2#1 edi; reg ?g_103fa244@@3PAUProfileSummary@@A$1 ecx
void PogoOptimizeValueProbes(tagFUNC *func)
{
    int changed = 0;
    tagBLOCK *head = func->blocks->head;
    Tuple *t = head->first;
    __int64 count = head->count;
    for (; t; t = t->next) {
        if (t->kind == 0x19 && t->block)
            count = t->block->count;
        if (!(t->flags & 1))
            continue;
        tagPROBEINFO *info = t->probe;
        if (!info || info->type != 0x14 || t->kind == 0x13 || !PogoMdValueProfileOpcode(t))
            continue;
        t->probe = 0;
        __int64 taken = (info->ratio * count / 10000000 + 5) / 10;
        if (tls_0.optimizeSpeed && taken >= g_103fa244->totalCount / 50) {
            PogoInsertValueCheck(func, t, info, info->set, info->values[info->set][info->index], taken, count);
            changed = 1;
        }
    }
    if (changed) {
        tls_0.rebuilding = 1;
        FgBuildFlowGraph(func, 0);
        FgLoopRecog(func, 0);
        tls_0.rebuilding = 0;
        PogoFgAnnotateFlowGraph(func);
    }
}

// Whether the target of a virtual call can be used twice.
static __forceinline bool IsReusableTarget(Tuple *target)
{
    return target->kind == 6 || target->kind == 2
        || target->kind == 1 && target->probe && target->sym->kind == 3 && target->sym->def;
}

// Whether one of the sources is computed by an instruction 0x57a.
static __forceinline bool HasSource57a(Tuple *src)
{
    for (; src; src = src->next)
        if (KindIn(src->kind, 6) && src->sym->def && DefOf(src->sym)->opcode == 0x57a)
            return true;
    return false;
}

// @ 0x1021ad20 forced conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?PogoGetCallCount@@YIHPAVTuple@@W4POGOCALLPROBETYPES@@PA_J@Z dead=1; frame align pad
void PogoAnalyzeVCallProbe(tagFUNC *func, Tuple *t)
{
    tagPROBEINFO *info = t->probe;
    tagPROBEINFO *targets = info->targets;
    __int64 total = 0;
    __int64 callCount;
    if (targets && (targets->type == 8 || targets->type == 9 || targets->type == 10 || targets->type == 0x14
                    || targets->type == 0x15)) {
        info->values = 0;
        info->targets = 0;
        if (targets->kind == 4)
            return;
        total = *targets->totals;
        if (!NoCodeGenPass.value && IsReusableTarget(t->src) && !HasSource57a(t->src)) {
            SetLine(func, t);
            PogoSwQuickSortCounts(targets, 0, *targets->count - 1);
            __int64 remaining = total;
            unsigned split = 0;
            int first = 1;
            for (unsigned i = 0; i < *targets->count; i++) {
                unsigned id = (unsigned)(*targets->values)[i];
                if (!id)
                    continue;
                tagSYMBOL *__restrict sym = PogoGetVCallSymbol(id - 1);
                if (!sym)
                    continue;
                // __restrict, here and on sym: the store to callCount comes after the reads in the original.
                const __int64 *__restrict counts = *targets->counts;
                callCount = counts[i];
                __int64 count = callCount;
                if (!PogoShouldSpeculativeInline(sym->node, count, func->sym))
                    continue;
                if (count <= g_103fa244->totalCount / 15 || !(sym->flags_5c & 0x20))
                    continue;
                tls_0.splitCall = 1;
                remaining -= count;
                PogoInsertVCallCheck(t, info, sym, count, remaining, first);
                tagSYMLIST *item = (tagSYMLIST *)getmem(4, sizeof(tagSYMLIST));
                item->symbol = sym;
                {
                    AutoWriteLock guard(LtcgNonICFCandidateLock, 0, 0);
                    item->next = LtcgNonICFCandidateList.value;
                    LtcgNonICFCandidateList.value = item;
                }
                first = 0;
                PogoWriteLog("OPT:\tAdded VCall check on line %u for '%s' (%I64d out of %I64d; %d instrs)\n", tls_0.fileLine, sym->name, count, total, sym->node->id);
                if (++split >= 5)
                    break;
            }
            if (!first)
                return;
        }
    }
    if (!PogoGetCallCount(t, POGOCALLPROBE_NONE, &callCount)) {
        PogoState *state = &tls_0.state;
        __assume(state != 0);
        state->noCallCount = 1;
    }
    unsigned index = info->first + info->slot * 2;
    PogoSetCallProbe(index);
    tls_0.pogoFunction->callCounts[index] = total;
}

// @ 0x1021c270 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void PogoSwExpandSwitches(tagFUNC *func)
{
    int mismatch = 0;
    tls_0.switchDepth++;
    for (tagPOGOVALUEPROBE *probe = tls_0.valueProbes; probe; probe = probe->next) {
        if (!probe->isSwitch)
            continue;
        Tuple *sw = probe->label->next;
        SetLine(func, sw);
        casenode_st *node = 0;
        if (!probe->isDefaultOnly && Instrument() && Instrument() == 2) {
            node = PogoSwUseProfileInfo(probe, sw);
            if (!tls_0.instrument)
                mismatch = 1;
            else
                tls_0.pogoFunction = probe->probe->probe->function;
        }
        tls_0.currentSwitch = probe;
        tls_0.switchCost = 0;
        SwGenSwitch(probe->cases, probe->label);
        if (tls_0.instrument == 1 && !probe->isDefaultOnly)
            probe->probe->probe->cost = tls_0.switchCost;
        if (tls_0.instrument == 2) {
            // The cases taken out are tested in front of the switch.
            Tuple *where = probe->label;
            Tuple *value = where->dst;
            for (; node; node = node->next) {
                if (node->isDefault) {
                    if (!node->hasLow) {
                        Tuple *cmp = Tuple::MakeTmpCompare(0x53d, value->type, value,
                            Tuple::MakeIntConst(value->type, node->high + 1), Tuple::InsertListAfter, where);
                        where = Tuple::MakeBranch(0x546, 3, node->target, cmp->dst, cmp, Tuple::InsertListAfter, cmp);
                        PogoAnnotateValueBranch(where, node->count, node->after);
                    } else if (!node->hasHigh) {
                        Tuple *cmp = Tuple::MakeTmpCompare(0x53d, value->type, value,
                            Tuple::MakeIntConst(value->type, node->low - 1), Tuple::InsertListAfter, where);
                        where = Tuple::MakeBranch(0x546, 4, node->target, cmp->dst, cmp, Tuple::InsertListAfter, cmp);
                        PogoAnnotateValueBranch(where, node->count, node->before);
                    } else {
                        Tuple *below = Tuple::MakeLabel(funcnewlabel(tls_0.func));
                        Tuple *cmp = Tuple::MakeTmpCompare(0x53d, value->type, value,
                            Tuple::MakeIntConst(value->type, node->low), Tuple::InsertListAfter, where);
                        Tuple *branch = Tuple::MakeBranch(0x546, 3, below, cmp->dst, cmp, Tuple::InsertListAfter, cmp);
                        PogoAnnotateValueBranch(branch, node->before, node->after + node->count);
                        cmp = Tuple::MakeTmpCompare(0x53d, value->type, value,
                            Tuple::MakeIntConst(value->type, node->high + 1), Tuple::InsertListAfter, branch);
                        branch = Tuple::MakeBranch(0x546, 3, node->target, cmp->dst, cmp, Tuple::InsertListAfter, cmp);
                        PogoAnnotateValueBranch(branch, node->count, node->after);
                        Tuple::InsertAfter(branch, below);
                        where = below;
                    }
                } else {
                    Tuple *cmp = Tuple::MakeTmpCompare(0x53d, value->type, value,
                        Tuple::MakeIntConst(value->type, node->low), Tuple::InsertListAfter, where);
                    where = Tuple::MakeBranch(0x546, 1, node->target, cmp->dst, cmp, Tuple::InsertListAfter, cmp);
                    PogoAnnotateValueBranch(where, node->count, node->after);
                }
            }
        }
        Tuple::RemoveSwitch(sw);
        if (!probe->isDefaultOnly && tls_0.instrument)
            Tuple::MoveAfter(probe->label, probe->probe);
        else if (probe->probe && probe->probe->kind == 0x14 && probe->probe->opcode == 0x58f)
            Tuple::Remove(probe->probe, 0);
    }
    tls_0.switchDepth--;
    if (mismatch) {
        tls_0.valueProbes = 0;
        PogoProbedTupleMismatch(func);
    }
}
