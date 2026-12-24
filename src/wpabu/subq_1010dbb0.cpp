// Whole-program alias analysis: mark the symbols an instruction uses as not restrict.
// build: ltcg
#include "tuple.h"

enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };

struct tagFUNC;

struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;         // 0x34
    unsigned char field_35;
    unsigned char flags;        // 0x36
};

struct tagSYM {
    int type;                   // 0x00
    tagSYMBOL *symbol;          // 0x04
    unsigned char kind;         // 0x08
    unsigned char pad_9[3];
    tagSYM *root;               // 0x0c
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

int WpaSymCanBeRestrict(tagSYM *);
int WpaTupCanConsiderRestrictSym(Tuple *);
int WpaIsRestrictByDesignParam(tagFUNC *, tagSYM *);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *, unsigned);
int WpaSymIsRestrict(tagSYM *, int);
int WpaBUOpargIsRestrict(Tuple *, int, WPA_PHASE);
int WpaBUTupUsedInRestrictSafeContextOnly(Tuple *, int, int, WPA_PHASE);
Tuple *WpaBUFindDef(Tuple *, Tuple *);
Tuple *EhFuncletTuples(Tuple *);
void WpaBUSetNotRestrictAddrExprChain(Tuple *, Tuple *, WPA_PHASE);

extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
__declspec(thread) struct ThreadBlock {
    char field_0[0x115a8];
    unsigned char field_115a8;
} tls_0;

// These three are called without the arguments they do not read, and the callers rely on the registers they leave alone,
// so their bodies have to be here. The originals are elsewhere in src/wpautl and src/wpabu.
__declspec(noinline) int WpaSymIsGlobal(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->root->symbol;
    return symbol && (symbol->flags & 0x20);
}

static __forceinline void setSymNoRestrict(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->root->symbol;
    if (symbol->kind == 1)
        SSSetIsWpaNoRestrict(symbol, 1);
}

__declspec(noinline) void WpaSetSymNoRestrict(tagSYM *sym, WPA_PHASE)
{
    setSymNoRestrict(sym);
}

__declspec(noinline) void WpaBottomUpSetSymNoRestrict(tagSYM *sym, Tuple *, WPA_PHASE phase)
{
    if (phase == WPAP_BOTTOMUP && WpaSymIsGlobal(sym))
        WpaSymIsRestrict(sym, 0);
    WpaSetSymNoRestrict(sym, phase);
}

// @ 0x1010dbb0 forced 0,1,2,3,7,8,4,9,10,11,12,13,14,15,6,16,17,18,19,37,60,39,40,41,42,28,29,30,31,52,53,54,55,24,25,56,57,26,27,47,48,49,50,51,58,59,5,20,22,23,32,33,34,35,36,43,44,45,46,63,21,62,38,61; frame align on; conv ?WpaBUOpargIsRestrict@@YIHPAVTuple@@HW4WPA_PHASE@@@Z dead=1; counts entry=1000 @9=0 @10=1 @57=3 @58=1 @209=99 @210=1 @53=1 @54=3 @29=3 @30=1 @81=1 @82=0 @177=99 @178=1 @189=9 @190=1 @133=1 @134=9 @161=1 @162=9 @197=1 @198=9 @5=1 @6=1 @13=9 @14=1 @69=1 @70=1 @97=9 @98=1 @105=1 @106=9 @25=1 @26=1 @121=1 @122=3 fill
void WpaBUProcessUses(tagFUNC *func, Tuple *t, WPA_PHASE phase, int inPushState)
{
    // The base of a volatile memory reference may not be restrict either: walk
    // the source operands, then the destination operands.
    int lists = 0;
    for (Tuple *op = t->src;; op = op->next) {
        if (!op) {
            if (lists++)
                break;
            op = t->dst;
            if (!op)
                break;
        }
        if (op->kind == 6 && (op->operandFlags & 0x100))
            WpaBUSetNotRestrictAddrExprChain(t, op->src, phase);
    }

    if (inPushState) {
        for (Tuple *op = t->src; op; op = op->next)
            if (WpaTupCanConsiderRestrictSym(op))
                WpaBottomUpSetSymNoRestrict(op->sym, t, phase);
        return;
    }
    switch (t->opcode) {
    case 0x579:         // push state: recurse into the funclet body
        for (Tuple *inner = EhFuncletTuples(t); inner; inner = inner->next) {
            if (inner->flags & 1) {
                if (!NoCodeGenPass.value)
                    tls_0.field_115a8 = 1;
                WpaBUProcessUses(func, inner, phase, 1);
                if (!NoCodeGenPass.value)
                    tls_0.field_115a8 = 0;
            }
        }
        break;
    case 0x528: {       // return: the returned value is a use
        Tuple *value = t->src;
        if (value) {
            Tuple *def = WpaBUFindDef(t, value);
            if (def)
                value = def;
            if (WpaTupCanConsiderRestrictSym(value)) {
                tagSYM *sym = value->sym;
                if ((value->operandFlags & 0x100) || (sym->kind != 4 && !WpaIsRestrictByDesignParam(func, sym)))
                    WpaBottomUpSetSymNoRestrict(sym, t, phase);
            }
        }
        break;
    }
    case 0x50d: {       // argument of a call: the callee may keep a pointer
        Tuple *arg = t->src;
        if (arg->kind == 2 && WpaSymCanBeRestrict(arg->sym)) {
            if ((arg->operandFlags & 0x100) || !WpaBUOpargIsRestrict(t, 1, phase)) {
                tagSYM *sym = t->src->sym;
                if (phase == WPAP_BOTTOMUP && WpaSymIsGlobal(sym))
                    WpaSymIsRestrict(sym, 0);
                setSymNoRestrict(sym);
            }
        }
        break;
    }
    case 0x53d:         // compare
    case 0x555:
        break;
    default: {
        int checked = 0;
        int safe = 1;
        for (Tuple *op = t->src; op; op = op->next) {
            unsigned flags = op->operandFlags;
            if (!(flags & 0x20000) && op->kind == 2 && WpaSymCanBeRestrict(op->sym)) {
                if (flags & 0x100) {
                    WpaBottomUpSetSymNoRestrict(op->sym, t, phase);
                } else if (!(flags & 0x80)) {
                    if (!checked) {
                        safe = WpaBUTupUsedInRestrictSafeContextOnly(t, 1, 0, phase);
                        checked = 1;
                    }
                    if (!safe) {
                        tagSYM *sym = op->sym;
                        if (phase == WPAP_BOTTOMUP && WpaSymIsGlobal(sym))
                            WpaSymIsRestrict(sym, 0);
                        WpaSetSymNoRestrict(sym, phase);
                    }
                }
            }
        }
        break;
    }
    }
}

// Stands for the callers in other files (WpaBottomUpLocalProcessFunc and two more). With the recursive call alone the
// link would take the last argument to be 1 everywhere.
void processAllUses(tagFUNC *func, Tuple *first, WPA_PHASE phase)
{
    for (Tuple *t = first; t; t = t->next)
        WpaBUProcessUses(func, t, phase, 0);
}
