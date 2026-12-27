// build: ltcg
// Extended call graph: classify the call instructions of a function.
#include "tuple.h"

struct tagBLOCK;
struct tagFUNC {
    tagSYMBOL *symbol;         // +0
    unsigned field_4;
    tagBLOCK **blocks;         // +8
    char field_c[0x24 - 0xc];
    tagSYMBOL *field_24;       // +0x24
    char field_28[0xe6 - 0x28];
    unsigned char field_e6;    // +0xe6
};
struct CallTuple {             // the call instruction's own fields
    char field_0[0x43];
    unsigned char field_43_0 : 1;
    unsigned char isVirtual : 1;  // +0x43
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;              // +0x1c
    Tuple *last;               // +0x20
};
struct tagBV {
    void *bits;                // +0
    unsigned char pool;        // +4
};
struct tagRICHTYPE;
struct tagCALLGRAPHNODE;
enum tagMEMPOOL { PoolZero };
#pragma pack(push, 1)
struct tagSYMBOL {
    unsigned field_0;
    const char *name;
    char field_8[0x20];
    unsigned long id;          // +0x28
    unsigned field_2c;
    tagRICHTYPE *type;         // +0x30
    unsigned char kind;        // +0x34
    char field_35[6];
    unsigned flags;            // +0x3b
    char field_3f[0x11];
    unsigned char functionKind; // +0x50
    char field_51[7];
    tagCALLGRAPHNODE *node;    // +0x58
};
#pragma pack(pop)
struct tagRICHTYPE {
    unsigned field_0;
    unsigned char kind;        // +4
    char field_5[0xb];
    void *modifiers;
    tagRICHTYPE *base;         // +0x14
};
struct CallEdge {
    CallEdge *next;            // +0
    unsigned field_4, field_8;
    tagCALLGRAPHNODE *callee;  // +0xc
    unsigned field_10;
    unsigned char flags;       // +0x14
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    unsigned field_0;
    tagSYMBOL *symbol;         // +4
    unsigned field_8;
    CallEdge *callees;         // +0xc
    char field_10[0xb3 - 0x10];
    unsigned flags;            // +0xb3
    char field_b7[0xf8 - 0xb7];
    tagSYMBOL *target;         // +0xf8
};
#pragma pack(pop)


tagBV *BvAllocPbv(tagMEMPOOL);
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void ECGAllocateVirtualCalleeMap(tagFUNC *);
tagRICHTYPE *ECGIsBaseClassConstructorVftableCandidate(tagSYMBOL *, tagBV *);
__declspec(noinline) int IsConstructor(tagSYMBOL *sym)   // its body leaves edx alone, which the caller relies on
{
    return (sym->functionKind & 0x7f) == 1;
}
int ECGIsVftableSettingInstruction(Tuple *);
int ECGInvasionAnalysisProcessInvadingCall(Tuple *, tagBV *, tagBV *);
tagBV *ECGInvasionAnalysisProcessVirtualCall(Tuple *, tagCALLGRAPHNODE *);
void ECGGetInvadingTypesFromCatch(Tuple *, tagBV *);
void ECGMarkAddressTakenFunction(tagSYMBOL *);
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e7290;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e7294;

namespace TypeSystem {
class Builder { public: int hasTypes; };
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
// Here with its body (src/typeSysInterface/types.cpp), as the caller relies on ecx over the call.
__declspec(noinline) int DoTypeOptimizations()
{
    if (builder.value && builder.value->hasTypes)
        return 1;
    return 0;
}
tagRICHTYPE *EnclosingAggregateTypeOfFunction(tagRICHTYPE *);
unsigned char TypeHasVftable(tagRICHTYPE *);
}

// Whether the function is a member of a class.
static __forceinline int IsMember(tagSYMBOL *sym)
{
    unsigned member = (sym->flags >> 15) & 1;
    __assume(sym != 0);
    return member;
}

// @ 0x10071530 forced 0,1,15,17,23,24,25,28,32,33,34,35,36,37,39,40,42,56,57,58,65,72,74,29,30,43,45,46,47,48,51,52,53,55,38,26,27,31,44,2,3,10,11,12,4,5,13,14,59,60,61,63,64,62,18,20,21,22,41,54,49,50,16,66,67,71,68,69,70,73,19/6,7,8,9; frame align pad; reg label$1 ecx; reg t595 eax
void __fastcall ECGAnalyzeCallInstructions(tagFUNC *f)
{
    if (!TypeSystem::DoTypeOptimizations())
        return;

    if (f->field_e6 & 1) {
        // A thunk: remember the one function it jumps to.
        for (Tuple *t = f->blocks[0]->first; t; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR) || t->kind != 0x11)
                continue;
            if (Tuple::HasBranchLabel(t)) {
                tagSYM *label = t->src->sym;
                while (t && !(t->kind == 0x1a && t->indirectSym == label))
                    t = t->next;
                continue;
            }
            tagSYMBOL *target = Tuple::GetCallFeSym(t);
            if (target) {
                tagCALLGRAPHNODE *node = f->symbol->node;
                node->flags |= 8;
                node->target = target;
            }
            return;
        }
        return;
    }

    ECGAllocateVirtualCalleeMap(f);
    tagBV *vftableCallees = 0;
    if (ECGIsBaseClassConstructorVftableCandidate(f->symbol, 0)) {
        vftableCallees = BvAllocPbv((tagMEMPOOL)8);
        vftableCallees->pool = 8;
    }
    int setsVftable = 0;
    if (IsConstructor(f->symbol)) {
        tagRICHTYPE *type = f->symbol->type;
        while (type->kind == 5)
            type = type->base;
        if (TypeSystem::TypeHasVftable(TypeSystem::EnclosingAggregateTypeOfFunction(type)))
            setsVftable = 1;
    }
    int vftableSet = 0;
    tagBV *invading = BvAllocPbv((tagMEMPOOL)8);
    invading->pool = 8;
    tagBV *invaded = BvAllocPbv((tagMEMPOOL)8);
    invaded->pool = 8;
    tagBV *constructors = BvAllocPbv((tagMEMPOOL)8);
    constructors->pool = 8;

    for (Tuple *t = f->blocks[0]->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (setsVftable && ECGIsVftableSettingInstruction(t))
            vftableSet = 1;

        Tuple *callee = 0;
        if (t->kind == 0xe && Tuple::GetCallFeSym(t))
            callee = t->src;
        int pass = 0;
        for (Tuple *leaf = t->src;; leaf = leaf->next) {
            if (!leaf) {
                if (pass++)
                    break;
                leaf = t->dst;
                if (!leaf)
                    break;
            }
            if (leaf != callee && leaf->kind == 4)
                ECGMarkAddressTakenFunction((tagSYMBOL *)leaf->sym);
        }

        if (t->opcode == 0x57e)
            ECGGetInvadingTypesFromCatch(t, invading);
        if (t->kind == 0xe) {
            if (((CallTuple *)t)->isVirtual)
                ECGInvasionAnalysisProcessVirtualCall(t, f->symbol->node);
            else
                ECGInvasionAnalysisProcessInvadingCall(t, invading, invaded);
            tagSYMBOL *sym = Tuple::GetCallFeSym(t);
            if (sym && IsMember(sym)) {
                if (vftableCallees && vftableSet)
                    SbvSetBit(vftableCallees, sym->id);
                if (IsConstructor(sym) && t->src->next && (!setsVftable || vftableSet))
                    SbvSetBit(constructors, sym->node->symbol->id);
            }
        }
    }

    if (constructors->bits) {
        for (CallEdge *e = f->symbol->node->callees; e; e = e->next)
            if (SbvTestBit(constructors, e->callee->symbol->id))
                e->flags |= 4;
    }
    if (vftableCallees && vftableCallees->bits) {
        for (CallEdge *e = f->symbol->node->callees; e; e = e->next)
            if (SbvTestBit(vftableCallees, e->callee->symbol->id))
                e->flags |= 8;
    }
    SbvOr(g_103e7290.value, invading);
    SbvOr(g_103e7294.value, invaded);
    SbvFree(invading);
    SbvFree(invaded);
    SbvFree(constructors);
    if (vftableCallees)
        SbvFree(vftableCallees);
}
