// build: ltcg
// inline.obj: whether a call of the call graph is worth inlining. Built at link time: the original knows that
// InlBenefit and InlBadCandidate do not read the function they are given.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#pragma pack(push, 1)
class Tuple;
struct tagSYMBOL;
struct tagCALLGRAPHNODE;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

extern AccessControlled<int, ValidateNoWorkerWrite> OptRef;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

// The compiler's thread state: only what this file reads, named by its offset.
struct ThreadState {
    char pad_0[0x850];
    void *field_850;               // 0x850
    char pad_854[0xd45c];
    int field_dcb0;                // 0xdcb0
    char pad_dcb4[0x8];
    int field_dcbc;                // 0xdcbc
    char pad_dcc0[0xc];
    void *field_dccc;               // 0xdccc
    char pad_dcd0[0x38];
    int field_dd08;                // 0xdd08
    char pad_dd0c[0xdd4];
    int field_eae0;                // 0xeae0
    int field_eae4;                // 0xeae4
    int field_eae8;                // 0xeae8
    int field_eaec;                // 0xeaec
    int field_eaf0;                // 0xeaf0
    int field_eaf4;                // 0xeaf4
    int field_eaf8;                // 0xeaf8
    int field_eafc;                // 0xeafc
    int field_eb00;                // 0xeb00
    int field_eb04;                // 0xeb04
    int field_eb08;                // 0xeb08
    int field_eb0c;                // 0xeb0c
    int field_eb10;                // 0xeb10
    int field_eb14;                // 0xeb14
    int field_eb18;                // 0xeb18
    int field_eb1c;                // 0xeb1c
    int field_eb20;                // 0xeb20
    int field_eb24;                // 0xeb24
    int field_eb28;                // 0xeb28
    int field_eb2c;                // 0xeb2c
    int field_eb30;                // 0xeb30
    char pad_eb34[0x8];
    int field_eb3c;                // 0xeb3c
    char pad_eb40[0x4];
    int field_eb44;                // 0xeb44
    int field_eb48;                // 0xeb48
    int field_eb4c;                // 0xeb4c
    int field_eb50;                // 0xeb50
    char pad_eb54[0xc];
    int field_eb60;                // 0xeb60
    int field_eb64;                // 0xeb64
    char pad_eb68[0x8];
    int field_eb70;                // 0xeb70
    int field_eb74;                // 0xeb74
    int field_eb78;                // 0xeb78
    int field_eb7c;                // 0xeb7c
    int field_eb80;                // 0xeb80
    int field_eb84;                // 0xeb84
    int field_eb88;                // 0xeb88
    int field_eb8c;                // 0xeb8c
    int field_eb90;                // 0xeb90
    int field_eb94;                // 0xeb94
    int field_eb98;                // 0xeb98
    char pad_eb9c[0x1ba0];
    int field_1073c;                // 0x1073c
    char pad_10740[0xcb4];
    unsigned char *field_113f4;     // 0x113f4
    char pad_113f8[0xffc];
    int field_123f4;                // 0x123f4
};
__declspec(thread) ThreadState tls_0;

struct Options {
    char pad_0[0x398];
    unsigned field_398;           // 0x398
};

struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;       // 0x00
    char pad_4[8];
    tagCALLGRAPHNODE *target;     // 0x0c
    char pad_10[4];
    unsigned field_14;            // 0x14
};

class BottomUpInformation {
public:
    char pad_0[0x30];
    bool get_ipIsNoReturn();
};

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;       // 0x00
    tagSYMBOL *sym;               // 0x04
    tagSYMBOL *alias;             // 0x08
    tagCALLGRAPHEDGE *callees;    // 0x0c
    char pad_10[0x50 - 0x10];
    BottomUpInformation bottomUp; // 0x50
    unsigned size;                // 0x80
    char pad_84[0xbb - 0x84];
    unsigned inlinees;            // 0xbb
    char pad_bf[0xef - 0xbf];
    unsigned char field_ef;       // 0xef: how much a function argument is worth
    unsigned char field_f0;       // 0xf0
    char pad_f1[0xfc - 0xf1];
    unsigned char field_fc;       // 0xfc
};

struct tagSYMBOL {
    char pad_0[0x20];
    unsigned field_20;            // 0x20
    char pad_24[0x10];
    unsigned char field_34;       // 0x34
    char pad_35[6];
    unsigned field_3b : 15;       // 0x3b
    unsigned mayNotReturn : 1;
    unsigned field_3d : 16;
    char pad_3f[0x19];
    tagCALLGRAPHNODE *entry;      // 0x58
    unsigned field_5c;            // 0x5c
    char pad_60[0x8e - 0x60];
    int references;               // 0x8e
};

struct tagFUNC {
    tagSYMBOL *symbol;            // 0x00
    char pad_4[8];
    int field_c;                  // 0x0c
    char pad_10[0xe4 - 0x10];
    unsigned field_e4;            // 0xe4
};

struct tagCANDIDATES {
    char pad_0[4];
    Tuple *call;                  // 0x04
    char pad_8[8];
    unsigned __int64 count;       // 0x10: the call's count in the profile
    char pad_18;
    unsigned char registers;      // 0x19
    char pad_1a[2];
    unsigned flags;               // 0x1c
};

struct tagINLSAVINGS {
    int foldBytes;         // 0x00
    int numCmps;           // 0x04
    int callsInlinedPure;            // 0x08
    int callBytes;         // 0x0c
    int loopCmps;          // 0x10
    int codeAddrArgs;      // 0x14
    int dataAddrArgs;      // 0x18
    int constArgs;         // 0x1c
    int pureCodeAddrArgs;  // 0x20
};

int InlExtractFuncSize(tagCALLGRAPHNODE *node);
tagINLSAVINGS *SavingsOf(tagCALLGRAPHNODE *node, Tuple *call, int pogo);
int IsBadCandidate(tagCALLGRAPHNODE *node, Tuple *call, int flag);
unsigned char InlGetCalleeMaxLifeTimes(Tuple *t);
unsigned char InlGetCalleeRegPres(Tuple *t);
unsigned char InlMergeActualFormalPres(Tuple *t);
int SSGetIsExpanding(tagSYMBOL *sym);

// Stand-ins for the two callees: what counts is that neither reads the function.
__declspec(noinline) tagINLSAVINGS *InlBenefit(tagCALLGRAPHNODE *node, Tuple *call, tagFUNC *, int pogo)
{
    return SavingsOf(node, call, pogo);
}

__declspec(noinline) int InlBadCandidate(tagCALLGRAPHNODE *node, Tuple *call, int flag, tagFUNC *)
{
    return IsBadCandidate(node, call, flag);
}

// Another caller, so that the last argument of InlBenefit stays an argument.
int InlPogoBenefit(tagCALLGRAPHNODE *node, Tuple *call, tagFUNC *func)
{
    return InlBenefit(node, call, func, 1)->callBytes;
}

static __forceinline unsigned SizeOf(tagCALLGRAPHNODE *node)
{
    unsigned size = node->size;
    __assume(node != 0);
    return size;
}

static __forceinline bool HasMarkedCallee(tagFUNC *func)
{
    for (tagCALLGRAPHEDGE *e = func->symbol->entry->callees; e; e = e->next) {
        if (e->field_14 & 1)
            return true;
    }
    return false;
}

static __forceinline bool HasLargeSibling(tagFUNC *func, tagCALLGRAPHNODE *node)
{
    for (tagCALLGRAPHEDGE *e = func->symbol->entry->callees; e; e = e->next) {
        tagCALLGRAPHNODE *target = e->target;
        if (target != node && target->inlinees > 5)
            return true;
    }
    return false;
}

static __forceinline bool IsReferenceCounted(tagSYMBOL *sym)
{
    return !(sym->field_20 & 0x2000) && (sym->field_20 & 0x20) && (OptRef.value || !Ltcg.value);
}

static __forceinline int MayNotReturn(tagSYMBOL *sym)
{
    int bit = sym->mayNotReturn;
    __assume(sym != 0);
    return bit;
}

static __forceinline BottomUpInformation *BottomUpOf(tagCALLGRAPHNODE *node)
{
    BottomUpInformation *information = &node->bottomUp;
    __assume(node != 0);
    return information;
}

static __forceinline int FoldBytesOf(tagINLSAVINGS *savings)
{
    int bytes = savings->foldBytes;
    __assume(savings != 0);
    return bytes;
}

static __forceinline int Factor(unsigned char value)
{
    return value ? value : 1;
}

static __forceinline int IsBad(tagCALLGRAPHNODE *node, tagCANDIDATES *cand, tagFUNC *func)
{
    return InlBadCandidate(node, cand->call, (cand->flags >> 2) & 1, func);
}

// @ 0x1010af70 forced 0,1,3,6,4,5,8,7,9,12,13,15,33,35,36,38,45,46,71,72,74,75,84,122,123,76,77,78,80,82,83,34,10,11,85,86,87,88,89,91,92,93,105,106,107,109,110,111,112,113,121,2,90,81,108,114,115,116,117,118,119,120,73,14,37/16,17,18,20,19,21,22,23,24,25,26,27,28,29,30,31,32,39,40,42,41,43,44,79~,94,95,96,97,98,99,100,101,102,103,104,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70; hold 43 3 < 2; reg _percent$1 cl; prio _weight$1 first; frame align pad; reg _entry$1 ecx; recalc k0x5f5e100#1 off; corder _references$1 < _cand$1 < tv1258 < _marked$1 < _savings$1 < _size$1 < _sym$1 < _node$1; slot @9 -12
int InlCallGraphDecision(tagCALLGRAPHNODE *node, tagCANDIDATES *cand, tagFUNC *func, unsigned char lifetimes)
{
    tagSYMBOL *sym = node->sym;
    if (!(sym->field_5c & 0x2000)) {
        tagCALLGRAPHNODE *entry = sym->entry;
        if (entry->size > 0x2000)
            return 0;
        _ReadWriteBarrier();
        if (HasMarkedCallee(func) && SizeOf(entry) > 0x1000)
            return 0;
    }

    int size = InlExtractFuncSize(node);
    int cost;
    unsigned inlinees;
    if (size > tls_0.field_eae4 && (inlinees = node->inlinees, tls_0.field_eae0 + inlinees > 9000)) {
        _ReadWriteBarrier();
        cost = size / 2 * (tls_0.field_eae0 + inlinees) / 9000;
    } else {
        cost = 0;
    }
    tagINLSAVINGS *savings = InlBenefit(node, cand->call, func, 0);
    int references = sym->references;
    if ((unsigned)size < (unsigned)savings->foldBytes)
        savings->foldBytes = size;
    unsigned __int64 limit = 100000000;
    cost -= savings->callBytes;
    __assume(savings != 0);
    cost -= savings->foldBytes;
    __assume(savings != 0);
    cost += size;
    if (((Options *)tls_0.field_850)->field_398 & 2) {
        // Register pressure: of the callee, and at the call.
        unsigned char live = InlGetCalleeMaxLifeTimes(cand->call);
        unsigned char registers = cand->registers;
        unsigned char calleeRegisters = InlGetCalleeRegPres(cand->call);
        unsigned char percent;
        if (tls_0.field_eb0c == 0 && cand->count > 100000000)
            percent = tls_0.field_eb78;
        else
            percent = tls_0.field_eb74;
        registers += percent * registers / 100 + calleeRegisters;
        live += lifetimes;
        if (node->callees)
            registers += tls_0.field_eb70;
        registers -= registers < InlMergeActualFormalPres(cand->call) ? registers
                                                                      : InlMergeActualFormalPres(cand->call);
        int penalty;
        if (live < tls_0.field_eb7c) {
            _ReadWriteBarrier();
            penalty = tls_0.field_eb84 * live / (tls_0.field_eb7c - live);
        } else {
            penalty = tls_0.field_eb88 * live / tls_0.field_eb80;
        }
        cost += penalty;
        if (registers < tls_0.field_eb8c) {
            _ReadWriteBarrier();
            penalty = tls_0.field_eb94 * registers / (tls_0.field_eb8c - registers);
        } else {
            penalty = tls_0.field_eb98 * registers / tls_0.field_eb90;
        }
        cost += penalty;
    }
    if (node->field_fc & 0x20)
        cost -= tls_0.field_eb30;
    int full = tls_0.field_dd08 != 0 && !(cand->flags & 2);
    if (tls_0.field_123f4 && func->field_c) {
        int marked;
        if (func->field_e4 & 0x1800000) {
            _ReadWriteBarrier();
            marked = 1;
        } else {
            marked = 0;
        }
        _ReadWriteBarrier();
        int bit = (sym->field_5c >> 10) & 1;
        if (!marked)
            full = bit ? 0 : full;
    }
    if (!full) {
        if (SSGetIsExpanding(sym))
            return 0;
        cost -= tls_0.field_eb64 * savings->pureCodeAddrArgs * Factor(node->field_ef);
        if (sym->field_5c & 0x80)
            cost -= tls_0.field_eb2c;
        if (cand->flags & 2)
            cost -= tls_0.field_eb28;
        if (!(sym->field_20 & 0x2000) && (sym->field_20 & 0x20) && (!Ltcg.value || OptRef.value)) {
            if (references == 1) {
                cost -= tls_0.field_eb10;
                if (cand->count >= 25000000) {
                    cost -= tls_0.field_eb14;
                    if (cand->count >= 50000000) {
                        cost -= tls_0.field_eb18;
                        if (cand->count >= 100000000)
                            cost -= tls_0.field_eb1c;
                    }
                }
            } else if (references < tls_0.field_eb20 && references > 1) {
                cost -= (tls_0.field_eb24 + cost) / references;
            }
        }
        return cost < tls_0.field_eae4;
    }

    if (cost > 900)
        return 0;
    cost -= tls_0.field_eb44 * savings->constArgs + tls_0.field_eb48 * savings->dataAddrArgs +
            tls_0.field_eb4c * savings->codeAddrArgs + tls_0.field_eaf0 * savings->loopCmps +
            tls_0.field_eaec * savings->numCmps;
    cost -= tls_0.field_eb60 * savings->pureCodeAddrArgs * Factor(node->field_ef) +
            tls_0.field_eb50 * savings->callsInlinedPure;
    int result = cost;
    if (cost >= 0 && IsReferenceCounted(sym)) {
        if (references == 1)
            result = cost / 3;
        else if (references != 0)
            result = cost - cost / (references * 2);
    }
    if (result < tls_0.field_eae4 + 5)
        return !IsBad(node, cand, func);
    if (sym->field_20 & 0x80)
        return 0;
    if (sym->field_34 == 4 && MayNotReturn(sym) && BottomUpOf(sym->entry)->get_ipIsNoReturn())
        return 0;
    unsigned char scale = node->field_f0;
    int bonus = scale ? (unsigned char)((unsigned)scale * size / 0xfe) : 0;
    bonus /= tls_0.field_eb3c;
    cost += bonus;
    unsigned __int64 count = cand->count;
    if (count == 0)
        return 0;
    // The cost against what the profile says about the call.
    do {
        if (tls_0.field_eb0c != 0) {
            if (count > 10000000000ui64)
                count = 10000000000ui64;
            if (count >= 5000000000ui64) {
                result = tls_0.field_eafc * cost / tls_0.field_eb00;
                break;
            }
            if (count >= 500000000) {
                result = tls_0.field_eb04 * cost / tls_0.field_eb08;
                break;
            }
        }
        unsigned weight = count > limit ? tls_0.field_eaf4 : tls_0.field_eaf8;
        result = ((unsigned)((unsigned __int64)((__int64)cost * limit) / count) + (weight - 1) * cost) / weight;
    } while (0);
    int threshold = tls_0.field_eae8;
    if (result >= threshold && func == tls_0.field_dccc && count > 100000000 && tls_0.field_eae0 < 80
        && !HasLargeSibling(func, node))
        result = threshold - 1;
    if (result < threshold)
        return !IsBad(node, cand, func);
    return 0;
}
#pragma pack(pop)
