// build: ltcg
// Functions of ptinl.obj: the shape of a partial inlinee, the redefinition walk of a tuple tree,
// and the remainder that partial inlining leaves in a function.
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(kind)
CHECKED_READ(reg)

// Interprocedural summaries. bottomup.h has the same class, without the setter this file calls.
struct tagBV;
struct tagPARAMPTRGSINFO;
class BottomUpInformation {
    unsigned char field_0[0x10];
    tagBV *ipKilledRegsBv;
    tagBV *ipNotGlobalParamsBv;
    tagBV *ipReturnedParamsBv;
    tagBV *ipKillDerefParamsBv;
    tagBV *ipRefDerefParamsBv;
    tagPARAMPTRGSINFO *ipParamPtrGSInfo;
    unsigned ipSecureParamsBv;
    unsigned deadParamMap;
    unsigned char field_30[8];
    unsigned char ipParamPtrGSInfoCount;
    unsigned char : 4;
    unsigned char ipPtlInlineeNoReturn : 1;
    unsigned char : 3;
    unsigned char : 1;
    unsigned char ipRecursive : 1;
    unsigned char : 1;
    unsigned char ipIsNoReturn : 1;
    unsigned char : 2;
    unsigned char ipIsRestrict : 1;
public:
    bool get_ipIsNoReturn();
    void set_ipPtlInlineeNoReturn(bool on);
};

// A bit vector: the head of its word list and the pool it came from.
struct tagBV {
    void *head;                 // 0x00
    signed char pool;           // 0x04
};

struct tagBLOCKLIST {
    int key;                    // 0x00
    tagBLOCKLIST *next;         // 0x04
    int field_8;                // 0x08
};

struct tagBLOCK;

struct tagFLOWGRAPH {
    tagBLOCK *first;            // 0x00
    tagBLOCK *last;             // 0x04
};

// The bottom-up inlining data a symbol's inlineData points to.
struct InlineData {
    char field_0[0x40];
    tagBV *field_40;            // 0x40
    char field_44[0xc];
    BottomUpInformation bui;    // 0x50
    char field_8c[0x26];
    unsigned char field_b2;     // 0xb2
};

// A symbol of the compiler's own tables. Only the fields these functions read.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned field_20;          // 0x20
    char field_24[0x10];
    unsigned char field_34;     // 0x34
    char field_35;
    char field_36[5];
    unsigned field_3b;          // 0x3b (unaligned)
    char field_3f[0x19];
    InlineData *inlineData;     // 0x58
    unsigned field_5c;          // 0x5c
};
#pragma pack(pop)

struct tagFUNC {
    tagSYMBOL *symbol;          // 0x00
    int field_4;                // 0x04
    tagFLOWGRAPH *graph;        // 0x08
    char field_c[0xd8];
    unsigned field_e4;          // 0xe4
    unsigned field_e8;          // 0xe8
};

struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

// What the compiler keeps per thread, from the variable's start (thread offset 8).
struct InlineState {
    char field_0[0xdcf8];
    int field_dcf8;             // 0xdcf8
    char field_dcfc[0x10734 - 0xdcfc];
    int field_10734;            // 0x10734
};
extern __declspec(thread) InlineState tls_8;

// The thread's state as a pointer known not to be null: that keeps `add eax, 8` before the field
// (docs/codegen.md, Thread-local state).
static __forceinline InlineState *ThreadState()
{
    InlineState *state = &tls_8;
    __assume(state != 0);
    return state;
}

enum tagMEMPOOL { POOL_5 = 5 };

int __fastcall PtInlRemoveExitGotos(tagFUNC *func);
void FgBuildBasicBlocks(tagFUNC *func);
void FgAddAllArcs(tagFUNC *func);
// LTCG stand-in for the graph builder, whose bool argument is unused.
__declspec(noinline) void FgBuildFlowGraphMinimal(tagFUNC *func, bool)
{
    FgBuildBasicBlocks(func);
    FgAddAllArcs(func);
}
void __fastcall FgRemoveDuplicateArcs(tagFUNC *func);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *symbol, int number);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *graph);
void __fastcall LgFindReachableGraph(tagFLOWGRAPH *graph);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
int __fastcall PtInlFindInitialPartialInlinee(tagFUNC *func, int *shape);
tagBLOCKLIST *__fastcall PtInlEnumRmdrEntries(tagFUNC *func);
bool __fastcall SSGetEEAlwaysPartialInline(tagSYMBOL *sym);
bool __fastcall SSSetEEAlwaysPartialInline(tagSYMBOL *sym, bool value);
void __fastcall PtInlMarkInlinedCallees(tagFUNC *func);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall PtInlEncodeDecodeShape(tagFUNC *func, tagBLOCKLIST **entries, unsigned long *shape);
void __fastcall PtInlCollectBUInfo(tagFUNC *func, tagBLOCKLIST *entries, int shape);
void __fastcall LgFreeReachInfoGraph(tagFLOWGRAPH *graph);
void __fastcall FgFreeDomInfoGraph(tagFLOWGRAPH *graph);
void __fastcall FgFreeExistingGraph(tagFUNC *func);
void __fastcall PtInlReplaceExitGotos(tagFUNC *func);


// A symbol of the backend: the fields the redefinition walk reads.
#pragma pack(push, 1)
struct tagSYM {
    char field_0[8];
    unsigned char kind;         // 0x08
    char field_9[3];
    tagSYM *equiv;              // 0x0c
    tagSYM *nextEquiv;          // 0x10
    int field_14;               // 0x14
    Tuple *definition;          // 0x18
    int field_1c;               // 0x1c
    unsigned long key;          // 0x20
    long size;                  // 0x24
    long offset;                // 0x28
};
#pragma pack(pop)

struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0, bits1;
};

unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *__fastcall SymKeyToSym(unsigned long key);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

static __forceinline bool Overlap(tagSYM *sym, tagSYM *other)
{
    return other == sym || (other->offset < sym->offset + sym->size &&
                            sym->offset < other->offset + other->size);
}

static __forceinline int IsRegKind(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1017dd90 open 96% layout: the profiled switch compares the operand kind 2 first, this build 1 first (switch weights change nothing, a v@1 histogram makes c2 drop the profile, and ifs lose the copy in al); with counts entry=1000 fill and speed off also one reload of defs too many
int __fastcall PtInlRedefdTree(Tuple *expr, tagBV *defs)
{
    if (expr->kind == 0xe || expr->kind == 0x12)
        return 1;
    for (Tuple *t = expr->src; t; t = t->next) {
        if (IsRegKind(t->kind)) {
            tagSYM *sym = t->sym;
            if (sym->definition) {
                if (PtInlRedefdTree(sym->definition, defs))
                    return 1;
                continue;
            }
        }
        switch (t->kind) {
        case 2: {
            tagSYM *sym = t->sym;
            if (sym->kind == 5 || sym->kind == 3 || sym->kind == 4 || sym->kind == 6
                || SbvTestBit(defs, ~1UL)) {
                for (tagSYM *p = sym->equiv; p; p = p->nextEquiv)
                    if (Overlap(sym, p) && SbvTestBit(defs, p->key))
                        return 1;
            }
            break;
        }
        case 1: {
            if (Read_kind(t) == 1 && t->reg && t->reg->kind == 1)
                return 1;
            break;
        }
        case 5:
        case 6: {
            if (SbvTestBit(defs, ~1UL))
                return 1;
            tagSBVNEXTPOS pos;
            for (unsigned long key = SbvNextEx((tagBV *)expr->field_2c, &pos); key != ~0UL;
                 key = SbvNextEx(0, &pos)) {
                tagSYM *sym = SymKeyToSym(key);
                for (tagSYM *p = sym; p; p = p->nextEquiv)
                    if (SbvTestBit(defs, p->key))
                        return 1;
            }
            break;
        }
        }
    }
    return 0;
}

// A block of the flow graph: only what this file reads.
struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    tagBLOCK *prev;             // 0x04
    char field_8[0x10];
    unsigned flags;             // 0x18
    char field_1c[0x8c];
    tagBV *field_a8;            // 0xa8
    char field_ac[0xc];
    unsigned long field_b8;     // 0xb8
};

struct tagGRAPH;

void __fastcall InlCollectInfo(tagFUNC *func);
void __fastcall GrInitUnvisited(tagGRAPH *graph);
void __fastcall GrInitUnvisited2(tagGRAPH *graph);
void __fastcall PogoInlineDecodeAllEntries(tagFUNC *func, tagBLOCKLIST **entries, unsigned long *shape);
void __fastcall PtInlDoInlineeClosure(tagFUNC *func, tagBLOCK *block);
void __fastcall PtInlDoRemainderClosure(tagFUNC *func, tagBLOCKLIST *entries);
void __fastcall PtInlFinishRemainder(tagFUNC *func, tagBLOCKLIST *entries, unsigned long shape);
int __fastcall MscCheckNoReturnBlock(tagBLOCK *block);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);

// The original setter ignores its argument; with the body visible the link drops it, as it did there.
__declspec(noinline) void BottomUpInformation::set_ipPtlInlineeNoReturn(bool on)
{
    if (ipParamPtrGSInfoCount)
        ipPtlInlineeNoReturn = true;
}
