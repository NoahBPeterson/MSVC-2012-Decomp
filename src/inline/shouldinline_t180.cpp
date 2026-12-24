// The final decision whether one call is inlined.
#include "inl_b226.h"

struct tagCALLGRAPHNODE;
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    const char *name;                                   // 0x04
    char field_8[0x20];
    unsigned number;                                    // 0x28
    char field_2c[0xf];
    unsigned bits;                                      // 0x3b
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;                             // 0x58
    unsigned flags;                                     // 0x5c
    unsigned short size;                                // 0x60
};
#pragma pack(pop)

struct tagCANDIDATES {
    int field_0;
    Tuple *call;                                        // 0x04
    char field_8[0x14];
    unsigned : 2;                                       // 0x1c
    unsigned field_1c_2 : 1;
    unsigned : 1;
    unsigned isCold : 1;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0x54];
    struct tagFUNCINFO *info;                           // 0x58
    unsigned flags;                                     // 0x5c
};
struct tagFUNCINFO {
    char field_0[0xfc];
    unsigned flags;                                     // 0xfc
};

// An entry of the table of functions that the bottom-up compilation knows.
struct FuncEntry {
    FuncEntry *next;
    tagSYMBOL *symbol;                                  // 0x04
    int field_8;
    unsigned char isBusy : 1;                           // 0x0c
};
struct TLSSTATE {
    char field_0[0x858];
    FuncEntry *funcs[1024];                             // 0x858
    char field_1858[0xdcf4 - 0x1858];
    int bottomUp;                                       // 0xdcf4
    char field_dcf8[0xdd24 - 0xdcf8];
    tagFUNC *func;                                      // 0xdd24
    char field_dd28[0xeadc - 0xdd28];
    int inlinedSize;                                    // 0xeadc
    char field_eae0[0xeba0 - 0xeae0];
    int baseDepth;                                      // 0xeba0
    char field_eba4[0x1073c - 0xeba4];
    int pogo;                                           // 0x1073c
};
extern __declspec(thread) TLSSTATE tls_0;

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass, PogoMasterFlag;

class BottomUpInformation {
public:
    static bool IsReadDeterministic(tagSYMBOL *symbol);
};
class MTDependencyGraph {
public:
    void MarkCalleesBottomupSafe(tagSYMBOL *symbol);
};

int PogoAllowInline(tagFUNC *func, Tuple *call, int *decided, int *cold);
int PogoAlwaysInline(tagSYMBOL *symbol);
int InlCallGraphDecision(tagCALLGRAPHNODE *node, tagCANDIDATES *candidate, tagFUNC *func, unsigned char);
int InlBadCandidate(tagCALLGRAPHNODE *node, Tuple *call, int, tagFUNC *func);
int InlCanInlineDllImport(tagSYMBOL *symbol, int);
int __cdecl PogoPrint(int level, const char *format, ...);

static __forceinline tagSYMBOL *CalleeOf(Tuple *call)
{
    Tuple *target = call->src;
    if (target->kind == KIND_DATA_ADDR)
        return target->symbol;
    return target->sym->base->symbol;
}
static __forceinline int IsBusy(tagSYMBOL *symbol)
{
    FuncEntry *entry = tls_0.funcs[symbol->number & 0x3ff];
    while (entry) {
        if (entry->symbol == symbol)
            break;
        entry = entry->next;
    }
    if (entry)
        return entry->isBusy;
    return 0;
}

static __forceinline tagFUNC *CurrentFunc()
{
    TLSSTATE *state = &tls_0;
    __assume(state != 0);
    return state->func;
}
static __forceinline bool PogoIs(int n)
{
    TLSSTATE *state = &tls_0;
    __assume(state != 0);
    return state->pogo == n;
}

// @ 0x1010bc30 forced 0,1,3,4,5,7,8,10,11,13,14,15,16,17,18,30,32,35,36,38,39,41,42,43,44,48,49,45,46,47,25,9,6,12/2,19,20,21,22,23,24,26,27,28,29,31,33,34,37~,40; conv ?MarkCalleesBottomupSafe@MTDependencyGraph@@QAEXPAUtagSYMBOL@@@Z dead=0; conv ?InlBadCandidate@@YIHPAUtagCALLGRAPHNODE@@PAVTuple@@HPAUtagFUNC@@@Z dead=3; reg _target$1 esi; reg t553 ecx; reg _depth$1 edx
int ShouldInlineCallTuple(tagCANDIDATES *candidate, tagFUNC *func, int depth, int limit, long size,
                          unsigned char flag, __int64)
{
    Tuple *call = candidate->call;
    tagSYMBOL *callee = CalleeOf(call);
    tagCALLGRAPHNODE *node = 0;
    if (tls_0.bottomUp && callee->node &&
        (BottomUpInformation::IsReadDeterministic(callee) || NoCodeGenPass.value) && !IsBusy(callee)) {
        node = callee->node;
        ((MTDependencyGraph *)0)->MarkCalleesBottomupSafe(callee);
    }
    if (CurrentFunc() && (CurrentFunc()->flags & 0x8000000))
        return 1;
    if (!PogoIs(0)) {
        if (PogoIs(1))
            return 1;
        int cold = 0;
        int decided;
        if (PogoAllowInline(func, call, &decided, &cold)) {
            candidate->isCold |= cold;
            if (!decided) {
                if (!node)
                    return 1;
                if (!InlBadCandidate(node, candidate->call, candidate->field_1c_2, func))
                    return 1;
                PogoPrint(0x7f, "INL:\t!!! InlBadCandidate said not to inline %s into %s", callee->name,
                          func->symbol->name);
                return 0;
            }
        } else {
            if (callee->flags & 0x2000)
                return 1;
            if (!(tls_0.func->info->flags & 0x40000))
                return 0;
            if (!call->call)
                return 0;
            call->call->site->flags |= 2;
        }
    } else if (PogoMasterFlag.value == 2) {
        if (PogoAlwaysInline(callee))
            return 1;
    }
    if (tls_0.baseDepth) {
        int below = depth - tls_0.baseDepth;
        if (below > 0x10 || below > limit)
            return 0;
    }
    if (!(callee->flags & 0x2000) && depth > limit && limit != 0xff)
        return 0;
    if (callee->flags & 0x2000)
        return 1;
    if ((callee->bits & 0x400) && !InlCanInlineDllImport(callee, 1))
        return 0;
    if (node) {
        if (tls_0.inlinedSize > 70000 || !InlCallGraphDecision(node, candidate, func, flag))
            return 0;
        return 1;
    }
    if (tls_0.inlinedSize > 35000)
        return 0;
    if (size < callee->size && callee->size > 0x28)
        return 0;
    return 1;
}
