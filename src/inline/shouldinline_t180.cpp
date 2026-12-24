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
extern MTDependencyGraph *g_dependencies;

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
    if (!entry)
        return 0;
    int busy = entry->isBusy;
    __assume(entry != 0);
    return busy;
}

// @ 0x1010bc30 open 87% other: whole body, not tuned yet: registers and block order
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
    if (tls_0.func && (tls_0.func->flags & 0x8000000))
        return 1;
    if (tls_0.pogo) {
        if (tls_0.pogo == 1)
            return 1;
        int cold = 0;
        int decided;
        if (PogoAllowInline(func, call, &decided, &cold)) {
            candidate->isCold = cold;
            if (!decided) {
                if (!node)
                    return 1;
                if (!InlBadCandidate(node, candidate->call, candidate->field_1c_2, func))
                    return 1;
                PogoPrint(0x7f, "INL:\t!!! InlBadCandidate said not to inline %s into %s\n", callee->name,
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
    int always = callee->flags & 0x2000;
    if (!always && depth > limit && limit != 0xff)
        return 0;
    if (always)
        return 1;
    if ((callee->bits & 0x400) && !InlCanInlineDllImport(callee, 1))
        return 0;
    if (node) {
        if (tls_0.inlinedSize > 70000)
            return 0;
        if (!InlCallGraphDecision(node, candidate, func, flag))
            return 0;
        return 1;
    }
    if (tls_0.inlinedSize > 35000)
        return 0;
    if (size < callee->size && callee->size > 0x28)
        return 0;
    return 1;
}
