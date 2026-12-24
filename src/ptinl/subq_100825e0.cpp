// build: ltcg
// Estimates, for each call of a partial-inline candidate, the benefit of inlining its hot part, and adds it to the
// callee's bottom-up information.
#include <intrin.h>
#include "accessors.h"

struct tagFUNC;
struct tagBV;
struct tagSYMBOL;

struct tagSYM {
    char field_0[0x18];
    class Tuple *def;           // 0x18
};
class Tuple {
public:
    int field_0;
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    char field_0e[0x16];
    tagSYM *sym;                // 0x24
    char field_28[8];
    Tuple *src;                 // 0x30
    static tagSYMBOL *GetCallFeSym(Tuple *call);
};
struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    char field_04[0x18];
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
    char field_24[0xac];
    __int64 count;              // 0xd0
};
struct tagFLOWGRAPH { tagBLOCK *first; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;        // 0x08
};
#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    void *node;
    unsigned __int64 remaining;
};
#pragma pack(pop)

// The bottom-up information of a call-graph node.
struct BottomUpInformation {
    tagBV *params;              // 0x00: the parameters the partial inlinee tests
    int *weights;               // 0x04: by parameter
    int cost;                   // 0x08
    int field_0c;
    __int64 count;              // 0x10
    __int64 benefit;            // 0x18
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x9a];
    BottomUpInformation *info;  // 0x9a
    char field_9e[0x51];
    unsigned char loopWeight;   // 0xef
    char field_f0[0xc];
    unsigned : 8;               // 0xfc
    unsigned alwaysPartial : 1;
};
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned : 15;              // 0x3b
    unsigned partialCandidate : 1;
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;     // 0x58
    char field_5c[0x32];
    int size;                   // 0x8e
};
#pragma pack(pop)
struct tagINLSAVINGS {
    int benefit;                // 0x00
    int compares;               // 0x04
    int field_08;
    int argumentCost;           // 0x0c
    int calls;                  // 0x10
    int codeAddresses;          // 0x14
    int dataAddresses;          // 0x18
    int constants;              // 0x1c
    int loops;                  // 0x20
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

// The thread-local state, from where this file's own link puts it.
struct ThreadState {
    char pad_70[0xdd00 - 0x70];
    int field_dd00;
    char pad_dd04[0xeaec - 0xdd04];
    int field_eaec;        // the weight of a compare
    int field_eaf0;        // of a call
    char pad_eaf4[0xeb34 - 0xeaf4];
    int field_eb34;        // the cost of a parameter
    int field_eb38;        // of a constant argument
    char pad_eb3c[0xeb44 - 0xeb3c];
    int field_eb44;        // the weight of a constant
    int field_eb48;        // of a data address
    int field_eb4c;        // of a code address
    char pad_eb50[0xeb60 - 0xeb50];
    int field_eb60;        // of a loop
    char pad_eb64[0x1073c - 0xeb64];
    int field_1073c;        // whether there is a profile
};
extern __declspec(thread) ThreadState tls_70;

void BpComputeFlowgraphProbabilities(tagFUNC *func);
void BpComputeFrequencies(tagFUNC *func);
tagINLSAVINGS *InlBenefit(tagCALLGRAPHNODE *node, Tuple *call, tagFUNC *func, int);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
int WpaWpaParamIsConst(unsigned param, tagSYMBOL *sym, unsigned char *index);

// From p2symtab-accessors; it leaves ecx alone for the caller.
__declspec(noinline) bool SSGetEEAlwaysPartialInline(tagSYMBOL *sym)
{
    if (CGnodes.value && !tls_70.field_dd00 && sym->node)
        return sym->node->alwaysPartial;
    return false;
}

CHECKED_READ(def)

static __forceinline unsigned IsPartialCandidate(tagSYMBOL *sym)
{
    unsigned candidate = sym->partialCandidate;
    __assume(sym != 0);
    return candidate;
}
// The local keeps the original's `and`; a plain test of the mask is a `test`.
static __forceinline int IsSymbolLeaf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline bool IsCopy(Tuple *t)
{
    return t->opcode == 0x50d || t->opcode == 0x524;
}
static __forceinline bool IsDefinedByCopy(Tuple *t)
{
    return IsSymbolLeaf(t) && Read_def(t->sym) && IsCopy(Read_def(t->sym));
}

// @ 0x100825e0 forced 0,1,2,50,51,52,3,49,4,5,48,6,7,8,9,10,11,13,14,21,22,23,24,25,27,29,31,32,36,37,38,40,41,42,43,47,15,16,17,18,19,20,33,34,35,28,44,46,45,12,30,26~,39; conv ?InlBenefit@@YIPAUtagINLSAVINGS@@PAUtagCALLGRAPHNODE@@PAVTuple@@PAUtagFUNC@@H@Z dead=2; frame align pad
void PtInlComputeBenefit(tagFUNC *func)
{
    if (!tls_70.field_1073c) {
        BpComputeFlowgraphProbabilities(func);
        BpComputeFrequencies(func);
    }
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & 1) || t->kind != 0xe)
                continue;
            tagSYMBOL *callee = Tuple::GetCallFeSym(t);
            if (!callee || !IsPartialCandidate(callee) || !SSGetEEAlwaysPartialInline(callee))
                continue;
            tagCALLGRAPHNODE *node = callee->node;
            tagINLSAVINGS *savings = InlBenefit(node, t, func, 0);
            int index = 0;
            int codeAddresses = savings->codeAddresses;
            int dataAddresses = savings->dataAddresses;
            int constants = savings->constants;
            int work = savings->argumentCost;
            int benefit = savings->benefit;
            int cost = node->info->cost;
            Tuple *arg = t->src->next;
            tagSBVNEXTPOS pos;
            for (unsigned param = SbvNextEx(callee->node->info->params, &pos); param != -1; param = SbvNextEx(0, &pos)) {
                unsigned char constant;
                if (WpaWpaParamIsConst(param + 1, callee, &constant)) {
                    cost -= tls_70.field_eb34;
                    continue;
                }
                while (index != param) {
                    index++;
                    arg = arg->next;
                    if (!arg || !IsSymbolLeaf(arg) || !IsDefinedByCopy(arg))
                        break;
                }
                if (!arg || !IsSymbolLeaf(arg) || !IsDefinedByCopy(arg))
                    break;
                unsigned char kind = arg->sym->def->src->kind;
                if (kind == 3) {
                    dataAddresses--;
                    benefit += node->info->weights[param];
                    work += tls_70.field_eb34 - tls_70.field_eb38;
                } else if (kind == 4) {
                    codeAddresses--;
                    benefit += node->info->weights[param];
                    work += tls_70.field_eb34 - tls_70.field_eb38;
                } else if (kind <= 6) {
                    _ReadWriteBarrier();    // keeps this test apart from the next one
                    continue;
                } else if (kind <= 8) {
                    constants--;
                    benefit += node->info->weights[param];
                    work += tls_70.field_eb34 - tls_70.field_eb38;
                }
            }
            unsigned char loopWeight = node->loopWeight;
            __assume(node != 0);
            int multiplier = loopWeight ? loopWeight : 1;
            BottomUpInformation *info = node->info;
            __int64 total = tls_70.field_eb4c * codeAddresses + tls_70.field_eb48 * dataAddresses + benefit
                + savings->loops * multiplier * tls_70.field_eb60 + savings->calls * tls_70.field_eaf0 + savings->compares * tls_70.field_eaec
                + tls_70.field_eb44 * constants + work;
            total += (50000000 - info->count) * 20 / 100000000;
            total -= cost;
            if (total > 0 && callee->size > 0x28)
                total /= callee->size - 0x28;
            info->benefit += block->count * total;
        }
    }
}
