// Functions of wpautl.obj and misc.obj (batch 216): the per-function WPA setup and the question
// builder's type check.
// build: /GS
#include "pogo.h"

struct tagSYM;
struct tagSYMBOL;
struct tagFUNC;
struct tagBLOCK;
struct tagFLOWGRAPH;

// ---- The tuple interface these functions use (17.00.61030 layout) ----

enum tagMEMPOOL { MEMPOOL_UNUSED };

class TupleType {
public:
    unsigned bits;                  // 0x00: bits 0..11 the size, 12..16 the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d;          // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    int field_18;                   // 0x18
    int field_1c;                   // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    union { int field_24; tagSYM *sym; };            // 0x24
    union { int field_28; tagSYM *reg; };            // 0x28
    union { int field_2c; tagSYM *indirectSym; };    // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    unsigned char field_38[5];      // 0x38..0x3c
    unsigned char field_3d;         // 0x3d
    unsigned char field_3e;         // 0x3e
    unsigned char field_3f;         // 0x3f

    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall MakeTmpQuestion(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                            Tuple *c, unsigned char d,
                                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static void __fastcall Free(Tuple *t);
};

extern unsigned char TupCCInverse[];
extern TupleType g_103e8184;
extern TupleType g_103e8188;
extern TupleType g_103e818c;

int __fastcall MscQuestionToIntrinsic(Tuple *q, int a, Tuple **out);
int __fastcall QuesNoJumpsNeeded(Tuple *q);
void __fastcall SymFree(tagSYM *sym);

// ---- The per-thread compiler state ----

extern __declspec(thread) tagFUNC *tls_dcd0;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_10748;
extern __declspec(thread) int tls_123f4;

// ---- The flow graph ----

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                   // 0x1c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
};
struct tagFUNC {
    tagSYMBOL *symbol;              // 0x00
    char pad_4[4];
    tagFLOWGRAPH *graph;            // 0x08
    char pad_c[0x2c - 0xc];
    int field_2c;                   // 0x2c
    char pad_30[0xe4 - 0x30];
    unsigned flags;                 // 0xe4
};

extern AccessControlled<int, ValidateNoWorkerWrite> WpaBUPass;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

enum WPA_PHASE { WPA_PHASE_0 };

void __fastcall PtInlInitialTest(tagFUNC *);
void __fastcall PogoPrepReadDataSets(tagFUNC *);
void __fastcall PogoDecorateFG(tagFUNC *);
void __fastcall RgnCreateRegionTree(tagFUNC *);
void __fastcall ItfWPAfBuildInterference(tagFUNC *, WPA_PHASE);
unsigned int __fastcall ComputeAddressTaken(tagFUNC *, Tuple *);
void __fastcall postprocess_SEH(tagFUNC *);
void __fastcall EhSynchronousCleanup(tagFUNC *);
void __fastcall EhStateNumbering(tagFUNC *);
void __fastcall SehAddOptConstraints(tagFUNC *);
void __fastcall WpaSimulateWrnEmitWarnings(tagFUNC *);
void __fastcall RgnCleanupInitialEh(tagFUNC *);
void __fastcall WpaRemoveNoiseTuples(tagFUNC *);
void __fastcall FgSimpleFoldCmps(tagFUNC *);
void __fastcall FgBuildFlowGraph(tagFUNC *, int);
void __fastcall RgnFinishInitialEHCleanup(tagFUNC *);
void __fastcall FgDFOReorderLoopRecogEx(tagFUNC *, int, int);
void __fastcall PtInlComputeBenefit(tagFUNC *);

// The per-function WPA setup: reads the phase's options, clears the saved inlining mode around the
// run and puts it back at the end.
// @ 0x10098c80 forced 0,1,2,10,11,13,14,15,17,18,19,27,30,33,34,35,36,38,39,40,41,42,43,44,45,46,47,48,21,22,24,25,26,31,32,12,23/3,4,5,6,7,8,9,16,20,28,29,37; shrinkwrap off; conv ?FgBuildFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1
void __fastcall WpaInitialOptsAndSetup(tagFUNC *func, WPA_PHASE phase, int a, int b)
{
    tls_dcd0 = func;
    if (WpaBUPass)
        PtInlInitialTest(func);
    int bu = WpaBUPass;
    int pogo = PogoMasterFlag;
    if (pogo != 0) {
        if (bu != 0 && pogo == 2)
            PogoPrepReadDataSets(func);
        if (tls_1073c != 0) {
            if (a == 0) {
                if (b == 0)
                    PogoDecorateFG(func);
            }
        }
    }
    int saved;
    if (a != 0) {
        saved = tls_1073c;
        tls_1073c = 0;
    } else {
        saved = *(volatile int *)&a;
    }
    if (tls_123f4 == 0)
        RgnCreateRegionTree(func);
    if (func->flags & 0x4000000)
        postprocess_SEH(func);
    ItfWPAfBuildInterference(func, phase);
    ComputeAddressTaken(func, func->graph->first->first);
    unsigned flags = func->flags;
    int bit21 = (flags >> 21) & 1;
    if (bit21 || (flags & 0x8800000)) {
        if ((flags & 0x20) && (bit21 || (flags & 0x800000)))
            EhSynchronousCleanup(func);
        if (func->flags & 0x8a00000)
            EhStateNumbering(func);
    } else if (flags & 0x4000000) {
        SehAddOptConstraints(func);
    }
    if (tls_1073c == 2 && b == 0)
        WpaSimulateWrnEmitWarnings(func);
    if (func->flags & 0x4a00000) {
        if (func->field_2c != 0)
            RgnCleanupInitialEh(func);
    }
    if (tls_dcf4 != 0 && FWvmSafe == 0 && b == 0) {
        WpaRemoveNoiseTuples(func);
        FgSimpleFoldCmps(func);
        if (tls_1073c == 2)
            tls_10748 = 1;
        FgBuildFlowGraph(func, 0);
    }
    if (tls_123f4 == 0)
        RgnFinishInitialEHCleanup(func);
    if (tls_dcf4 != 0 && FWvmSafe == 0 && b == 0) {
        FgDFOReorderLoopRecogEx(func, 1, b);
        if (PogoMasterFlag == b)
            PtInlComputeBenefit(func);
    }
    if (a != 0)
        tls_1073c = saved;
}

// ---- misc.obj ----

// Whether a question tuple over these operands is worth building: the type must be one the
// question machinery handles, the tuple a compare, and its operands leaves of the right shape.
// @ 0x100ce380 open 84% regalloc: the original keeps the type word in esi and the base type in edi, ours overwrites esi (the type is reloaded for the size checks); the cc-check tail uses fewer jumps in the original
int __fastcall MscIsQuestionable(TupleType type, Tuple *t, Tuple *x, Tuple *y, unsigned char cc, int f, bool g)
{
    unsigned base = type.BaseType();
    if (base == 6 || base == 7 || base == 0xf)
        return 0;
    if (TupleType::EquivType(type, g_103e8184))
        return 0;
    if (TupleType::EquivType(type, g_103e8188))
        return 0;
    if (TupleType::EquivType(type, g_103e818c))
        return 0;
    unsigned size = type.bits & 0xfff;
    unsigned one = 0x10;
    if (base == 0xc && size <= one)
        return 0;
    if (base == 0xd && size <= one)
        return 0;
    if (base == 0xe && size <= one)
        return 0;
    if (f) {
        if (Tuple::CmpLeafs(x, y) == 0)
            return 1;
    }
    if (t->opcode != 0x53d)
        return 0;
    Tuple *s = t->src;
    if (((1 << s->kind) & 0x180) && ((1 << s->next->kind) & 0x180))
        return 0;
    if (f && (cc == 2 || cc == 1)) {
        Tuple *q = 0;
        if (s->kind == 7 && (s->field_28 | s->field_2c) == 0)
            q = s->next;
        else if (s->next->kind == 7 && (s->next->field_28 | s->next->field_2c) == 0)
            q = s;
        if (q != 0) {
            if (y->kind == 7 && (y->field_28 | y->field_2c) == 0 && Tuple::CmpLeafs(q, x) == 0)
                return 1;
            if (x->kind == 7 && (x->field_28 | x->field_2c) == 0 && Tuple::CmpLeafs(q, y) == 0)
                return 1;
        }
    }
    Tuple *dst = t->dst;
    Tuple *c1 = Tuple::Copy(y, MEMPOOL_UNUSED);
    Tuple *c2 = Tuple::Copy(x, MEMPOOL_UNUSED);
    Tuple *c3 = Tuple::Copy(dst, MEMPOOL_UNUSED);
    Tuple *q2 = Tuple::MakeTmpQuestion(t->opcode, type, c3, c2, c1, TupCCInverse[cc], 0, 0);
    int result = 0;
    q2->field_3d = (unsigned char)g;
    if (MscQuestionToIntrinsic(q2, 0, 0) || QuesNoJumpsNeeded(q2))
        result = 1;
    SymFree(q2->dst->sym);
    Tuple::Free(q2);
    return result;
}
