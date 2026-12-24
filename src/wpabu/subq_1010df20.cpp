// build: ltcg /Ob1
// Bottom-up walk of a definition for the restrict analysis (wpabu.obj).
#include "tuple.h"

enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };

struct tagCALLGRAPHNODE;
struct tagFUNC { tagSYMBOL *symbol; };
// The thread's state: the function being compiled.
struct ThreadState {
    char field_0[0xdcc4];
    tagFUNC *func;              // 0xdccc, counted from the start of the thread's block
};
__declspec(thread) char tls_0[0xdcd0];

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;             // 0x20
    char field_24[0x34];
    tagCALLGRAPHNODE *entry;    // 0x58
};
#pragma pack(pop)
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;          // 0x04
    unsigned char kind;         // 0x08
    char field_9[3];
    tagSYM *root;               // 0x0c
};

template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, Fcvtcil;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

namespace InterProceduralRestrictAnalysis {
class RestrictnessNode {};
class FunctionRestrictnessNode : public RestrictnessNode {};
__declspec(noinline) bool IsEnabled()
{
    return Ltcg.value && !Fcvtcil.value && CGnodes.value;
}
RestrictnessNode *GetSymbolRestrictnessNode(tagSYMBOL *symbol);
void AddRestrictToRestrictDependencyEdge(tagCALLGRAPHNODE *node, RestrictnessNode *dependent,
                                         RestrictnessNode *source);
}
using namespace InterProceduralRestrictAnalysis;
template<int Pool, class T, class A> T *Allocate(A &&a);

int WpaSymCanBeRestrict(tagSYM *);
int WpaTupCanConsiderRestrictSym(Tuple *);
Tuple *WpaBUFindDef(Tuple *use, Tuple *operand);
int WpaSymIsRestrict(tagSYM *, int user);
int WpaCallIsUnvisited(Tuple *);
int WpaTupIsRestrictCall(Tuple *);
Tuple *EhFuncletTuples(Tuple *);
void WpaSetSymNoRestrict(tagSYM *, WPA_PHASE);

// The callees' bodies (wpautl/restrict.cpp): their callers rely on what they leave alone.
__declspec(noinline) int WpaSymIsGlobal(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->root->symbol;
    return symbol && (symbol->flags & 0x20);
}
__declspec(noinline) void WpaBottomUpSetSymNoRestrict(tagSYM *sym, Tuple *, WPA_PHASE phase)
{
    if (phase == WPAP_BOTTOMUP && WpaSymIsGlobal(sym))
        WpaSymIsRestrict(sym, 0);
    WpaSetSymNoRestrict(sym, phase);
}

// The symbol of `leaf` is as restrict as what the function called returns.
static __forceinline void AddCallDependency(Tuple *leaf, Tuple *call)
{
    ThreadState *state = (ThreadState *)(tls_0 + 8);
    __assume(state != 0);
    tagCALLGRAPHNODE *node = state->func->symbol->entry;
    tagSYMBOL *symbol = leaf->sym->root->symbol;
    tagSYMBOL *function = Tuple::GetCallFeSym(call);
    RestrictnessNode *source = Allocate<45, FunctionRestrictnessNode>(function);
    AddRestrictToRestrictDependencyEdge(node, GetSymbolRestrictnessNode(symbol), source);
}

// @ 0x1010df20 forced 0,7,8,9,10,16,17,41,11,12,15,24,25,26,28,30,39,40,1,5,6,2,4,13,14,31,32,33,34,38~,18,22,23,19,21,20,29,35,36,37,27/3; frame align on
void WpaBUProcessDefinitions(Tuple *t, WPA_PHASE phase, int inPushState)
{
    if (inPushState) {
        for (Tuple *dst = t->dst; dst; dst = dst->next)
            if (WpaTupCanConsiderRestrictSym(dst))
                WpaBottomUpSetSymNoRestrict(dst->sym, t, phase);
        return;
    }
    switch (t->opcode) {
    case 0x510: {
        Tuple *dst = t->dst;
        if (dst->kind != 2 || !WpaSymCanBeRestrict(dst->sym))
            return;
        if (dst->operandFlags & 0x100) {
            WpaBottomUpSetSymNoRestrict(dst->sym, t, phase);
            return;
        }
        Tuple *src = t->src;
        if (src->kind == 7 && *(__int64 *)&src->field_28 == 0)
            return;
        Tuple *def = WpaBUFindDef(t, src);
        if (def && def->kind == 0xe) {
            if (WpaSymIsRestrict(t->dst->sym, 0)) {
                Tuple *leaf = t->dst;
                if (!WpaSymIsGlobal(leaf->sym) && WpaCallIsUnvisited(def) && phase != WPAP_BOTTOMUP && IsEnabled()) {
                    AddCallDependency(leaf, def);
                    return;
                }
            }
            if (WpaTupIsRestrictCall(def))
                return;
        }
        WpaBottomUpSetSymNoRestrict(t->dst->sym, t, phase);
        return;
    }
    case 0x555:
        return;
    case 0x579:
        for (Tuple *l = EhFuncletTuples(t); l; l = l->next)
            if (l->flags & 1)
                WpaBUProcessDefinitions(l, phase, 1);
        return;
    default:
        for (Tuple *dst = t->dst; dst; dst = dst->next)
            if (!(dst->operandFlags & 0x20000) && dst->kind == 2 && WpaSymCanBeRestrict(dst->sym))
                WpaBottomUpSetSymNoRestrict(dst->sym, t, phase);
        return;
    }
}

// The caller, so that the link sees the third argument vary.
void WpaBUEnterTuple(Tuple *t, WPA_PHASE phase)
{
    WpaBUProcessDefinitions(t, phase, 0);
}
