// build: ltcg /Ob1
// Whether the operand argument of a call is restrict, during bottom-up WPA (wpabu.obj).
#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };

struct tagCALLGRAPHNODE {
    char field_0[0x3c];
    tagBV *almostRestrictParams;    // 0x3c
};
struct tagFUNC { tagSYMBOL *symbol; };
struct ThreadState {
    char field_0[0xdccc];
    tagFUNC *func;                  // 0xdccc
};
__declspec(thread) ThreadState tls_0;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[0x34];
    tagCALLGRAPHNODE *entry;        // 0x58
};
#pragma pack(pop)
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;              // 0x04
    unsigned char kind;             // 0x08
    char field_9[3];
    tagSYM *root;                   // 0x0c
    char field_10[8];
    Tuple *def;                     // 0x18
    char field_1c[8];
    int size;                       // 0x24
    int offset;                     // 0x28
};

template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, Fcvtcil;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

namespace InterProceduralRestrictAnalysis {
class RestrictnessNode {};
class ParameterPreservesRestrictnessNode : public RestrictnessNode {};
class GlobalSideEffectNode;
__declspec(noinline) bool IsEnabled()
{
    return Ltcg.value && !Fcvtcil.value && CGnodes.value;
}
RestrictnessNode *GetSymbolRestrictnessNode(tagSYMBOL *symbol);
void AddRestrictToRestrictDependencyEdge(tagCALLGRAPHNODE *node, RestrictnessNode *dependent,
                                         RestrictnessNode *source);
void AddPendingGlobalSideEffect(tagCALLGRAPHNODE *node, GlobalSideEffectNode *effect);
}
using namespace InterProceduralRestrictAnalysis;
template<int Pool, class T, class A, class B> T *Allocate(A &&a, B &&b);

int WpaSymIsRestrict(tagSYM *, int user);
int WpaSymIsUserRestrict(tagSYM *);
unsigned char SbvTestBit(tagBV *, unsigned long);
int WpaGetActualParamPos(Tuple *, Tuple *);
int WpaTupIsNoAliasIntrinsicCall(Tuple *, int);
int WpaTupIsNoAliasCall(Tuple *);
int WpaCallIsUnvisited(Tuple *);
tagCALLGRAPHNODE *WpaChkCallCG(Tuple *);
int WpaBUInstrHasNoAlivePtrResults(Tuple *);
int WpaGlobalPassedAsParameterIsUnaffectedInCallee(Tuple *, tagSYM *);
int WpaSideEffectOfCalleeKnown(Tuple *);

// The callee's body (wpautl): its caller relies on what it leaves alone.
__declspec(noinline) int WpaSymIsGlobal(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->root->symbol;
    return symbol && (symbol->flags & 0x20);
}

// It stores the leaf and does not keep the address: the caller can use the variable's stack slot again.
__declspec(noinline) Tuple *Tuple::FindUseSym(Tuple *t, tagSYM *sym, Tuple **out)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
                if (!((1 << leaf->kind) & 6))
                    continue;
                tagSYM *s = leaf->sym;
                if (s == sym || (s->root == sym->root && s->offset < sym->size + sym->offset &&
                                 sym->offset < s->size + s->offset)) {
                    if (out)
                        *out = leaf;
                    return t;
                }
            }
        }
    }
    return 0;
}

static __forceinline int IsRegOrSym(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// `at` by value: its copy is stored where the original stores it.
static __forceinline RestrictnessNode *NewParameterNode(tagSYMBOL *function, int at)
{
    return Allocate<45, ParameterPreservesRestrictnessNode>(function, at);
}

// Whether the callee leaves the global alone whose address it gets; when that is only known if a restrict global
// stays restrict, the function being compiled notes that it depends on it.
static __forceinline int GlobalIsUnaffected(Tuple *call, tagSYM *sym)
{
    if (!WpaGlobalPassedAsParameterIsUnaffectedInCallee(call, sym))
        return 0;
    if (!WpaSideEffectOfCalleeKnown(call) && WpaSymIsRestrict(sym, 1)) {
        tagCALLGRAPHNODE *node = tls_0.func->symbol->entry;
        tagSYMBOL *global = sym->symbol;
        tagSYMBOL *function = Tuple::GetCallFeSym(call);
        AddPendingGlobalSideEffect(node, Allocate<45, GlobalSideEffectNode>(function, global));
    }
    return 1;
}

// @ 0x100cf640 forced 0,1,2,3,5,6,8,9,19,20,21,30,31,22,23,4,10,11,16,17,18,7,24,25,26,27,28,29,12/13,14,15; frame align on
int WpaBUOpargIsRestrict(Tuple *t, int, WPA_PHASE phase)
{
    tagSYM *sym = t->src->sym;
    Tuple *dst = t->dst;
    tagBV *params = 0;
    tagSYMBOL *symbol = sym->root->symbol;

    if (!IsRegOrSym(dst) || !dst->sym->def)
        return 0;
    _ReadWriteBarrier();                            // the original reads dst->sym again
    Tuple *operand;
    Tuple *call = Tuple::FindUseSym(t, dst->sym, &operand);
    if (!call)
        return 0;
    int at = WpaGetActualParamPos(call, operand);
    if (WpaTupIsNoAliasIntrinsicCall(call, at))
        return 1;
    if (call->kind != 0xe)
        return 0;
    if (WpaTupIsNoAliasCall(call) && WpaBUInstrHasNoAlivePtrResults(call))
        return 1;
    if (phase != WPAP_BOTTOMUP && WpaCallIsUnvisited(call) && IsEnabled()) {
        if (WpaSymIsGlobal(sym)) {
            if (!GlobalIsUnaffected(call, sym))
                return 0;
            return 1;
        }
        if (!WpaSymIsRestrict(sym, 0))
            return 0;
        if (!WpaSymIsUserRestrict(sym)) {
            tagCALLGRAPHNODE *node = tls_0.func->symbol->entry;
            AddRestrictToRestrictDependencyEdge(node, GetSymbolRestrictnessNode(symbol),
                                                NewParameterNode(Tuple::GetCallFeSym(call), at));
        }
        return 1;
    }
    tagCALLGRAPHNODE *callee = WpaChkCallCG(call);
    params = callee ? callee->almostRestrictParams : 0;
    if (!params || !SbvTestBit(params, at))
        return 0;
    if (WpaSymIsGlobal(sym)) {
        if (phase == WPAP_BOTTOMUP)
            return 1;
        if (!GlobalIsUnaffected(call, sym))
            return 0;
    }
    return 1;
}
