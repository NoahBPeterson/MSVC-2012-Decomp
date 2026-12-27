// Batch 231: dop2_Codegen (main.obj) and WpaRangeGlobopt (wpautl.obj).
//
// The back-end types these functions read are declared here as the code uses them, with
// 17.00.61030's offsets; the static members keep the compiler's own signatures so the calls
// carry the original names.
#include "context.h"

struct tagFUNC;
struct tagSYMBOL;
struct tagMOD;
class ValidateNoWorkerWrite;

template <class T, class V> class AccessControlled {
public:
    T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);

// ---- shared back-end types ----

struct tagSYM;
struct tagSYMTAB;
struct Graph;

class TupleType {
public:
    unsigned bits;                                  // 0x00: bits 0..11 the size, 12..16 the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    explicit TupleType(unsigned value) : bits(value) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    void *block;                                    // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                         // 0x22
    tagSYM *sym;                                    // 0x24
    tagSYM *reg;                                    // 0x28
    void *field_2c;                                 // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    int field_3c;                                   // 0x3c

    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    static Tuple *__fastcall MakeTmpVar(TupleType);
    static Tuple *__fastcall MakeTmpReg(TupleType);
    static Tuple *__fastcall MakeUserVar(tagSYMBOL *);
    static Tuple *__fastcall MakeIntConst(TupleType, __int64);
    static Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *__fastcall MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static void __fastcall InsertListAfter(Tuple *, Tuple *);
    static void __fastcall InsertListAfter(Tuple *, Tuple *, Tuple *);
    static int __fastcall HasVolatile(Tuple *);
    static Tuple *__fastcall FindUseSym(Tuple *, tagSYM *, Tuple **);
};

struct tagSYM {
    char field_0[8];                                // 0x00
    unsigned char field_8;                          // 0x08
    char field_9[2];                                // 0x09
    unsigned char field_b;                          // 0x0b
    char field_c[0xc];                              // 0x0c
    Tuple *definition;                              // 0x18
    char field_1c[4];                               // 0x1c
    int field_20;                                  // 0x20
};

// ---- main.obj ----

struct tagMOD {
    char field_0[0x398];                            // 0x000
    unsigned field_398;                            // 0x398
};

struct tagFUNC {
    tagSYMBOL *symbol;                             // 0x00
    char field_4[0x08 - 4];                         // 0x04
    Graph *graph;                                  // 0x08
    char field_c[0xe4 - 0x0c];                      // 0x0c
    unsigned flags_e4;                             // 0xe4
};

void __fastcall BGIInsertChecks(tagFUNC *);
void __fastcall dop2_InsertProfileProbes(tagFUNC *);
void __fastcall MscConvertVolatileOps(tagFUNC *);
void __fastcall AddrModes(tagFUNC *);
void __fastcall InlCollectInfo(tagFUNC *);
void __fastcall WvmUndoCSEs(tagFUNC *);
void __fastcall GCPropogateGCRefs(tagFUNC *);
void __fastcall WvmCodegen(tagFUNC *);
bool __fastcall SSGetEEAlwaysPartialInline(tagSYMBOL *);
void __fastcall FgReturnValueMerge(tagFUNC *);
void __fastcall VECT_CgTranslateToMachineDependent(tagFUNC *);
void __fastcall MscTrackParameterAndFunctionUsage(tagFUNC *);
void __fastcall MscCleanupParameterAppearances(tagFUNC *);
void __fastcall MscSetDeadParamMap(tagFUNC *);
void __fastcall GSRecordVulnerableParameters(tagFUNC *);
void __fastcall MscPreLowerPeeps(tagFUNC *);
void __fastcall FgInsertPragmas(tagFUNC *);
void __fastcall Lower(tagFUNC *);
void __fastcall MscVolatileCleanup(tagFUNC *);
void __fastcall LoProcessFormalParams(tagFUNC *);

// @ 0x100971a0 forced 0,4,6,7,9,11,12,14,15,17,23,31,36,38,40,42,53,55,57,59,61,62,5,10,18,20,21,22,32,33,35,43,44,45,47,48,49,50,52,58,41,24,28,30,16,29,51/1,2,3,8,13,19,25,26,27,34,37,39,46,54,56,60; prio k0 first; reg k0 ebx; cse L102#4 off
int __fastcall dop2_Codegen(tagFUNC *func)
{
    if (tlsContext.module->field_398 & 0x78000000) {
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        BGIInsertChecks(func);
        tlsContext.line = 0;
    }
    if (!tlsContext.optimizing || FWvmSafe.value)
        dop2_InsertProfileProbes(func);
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
    MscConvertVolatileOps(func);
    tlsContext.line = 0;
    tlsContext.tls_dd44 = 1;
    if ((!tlsContext.optimizing || FWvmSafe.value) && tlsContext.managed == 0) {
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        AddrModes(func);
        tlsContext.line = 0;
    }
    if (func->flags_e4 & 0x4000000)
        tlsContext.line = 0;
    if (tlsContext.optimizing) {
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        if (!SSGetEEAlwaysPartialInline(func->symbol))
            InlCollectInfo(func);
        tlsContext.line = 0;
    }
    if (tlsContext.managed) {
        if (tlsContext.optimizing) {
            if (AbortInProgress)
                ExitPass(0x80);
            tlsContext.line = 0;
            WvmUndoCSEs(func);
            tlsContext.line = 0;
        }
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        GCPropogateGCRefs(func);
        WvmCodegen(func);
        tlsContext.line = 0;
        return 1;
    }
    if (tlsContext.optimizing && !FWvmSafe.value) {
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        FgReturnValueMerge(func);
        tlsContext.line = 0;
    }
    tlsContext.tls_f6d8 = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
    VECT_CgTranslateToMachineDependent(func);
    tlsContext.line = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
    tlsContext.paramUsed = 0;
    MscTrackParameterAndFunctionUsage(func);
    if (tlsContext.paramUsed)
        MscCleanupParameterAppearances(func);
    tlsContext.line = 0;
    if (tlsContext.optimizing && !FWvmSafe.value && !SSGetEEAlwaysPartialInline(func->symbol)) {
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        MscSetDeadParamMap(func);
        tlsContext.line = 0;
    }
    if (tlsContext.optimizing && !FWvmSafe.value) {
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        GSRecordVulnerableParameters(func);
        tlsContext.line = 0;
    }
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
    MscPreLowerPeeps(func);
    tlsContext.line = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
    FgInsertPragmas(func);
    Lower(func);
    if (((int &)tlsContext.aliasSym))
        MscVolatileCleanup(func);
    tlsContext.line = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
    LoProcessFormalParams(func);
    tlsContext.line = 0;
    return 0;
}

// ---- reader.obj ----

struct tagNODE {
    int opcode;                                     // 0x00
};

struct tagTUPSTACK {
    tagTUPSTACK *next;                              // 0x00
    char field_4[4];                                // 0x04
    Tuple *tail;                                    // 0x08
    char field_c[0x0c];                             // 0x0c
    tagTUPSTACK *postList;                          // 0x18
};

struct tagSYMTAB {
    char field_0[0x18];                             // 0x00
    tagSYMTAB *field_18;                            // 0x18
};

enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

extern TupleType g_103ea4cc, g_103ea4bc;

tagSYMBOL *__fastcall newnametab(tagSYMTAB *, unsigned int, long, unsigned short, tagMEMPOOL, int,
                                unsigned long, unsigned char);
unsigned char __fastcall RdrGetCondCode(tagTUPSTACK **);
Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *, int, TupleType);
void __fastcall RdrAppendPostList(tagTUPSTACK *);
void __fastcall RdrMoveCmpToBranch(Tuple *, tagTUPSTACK *);

// ---- wpautl.obj ----

struct tagBLOCK {
    tagBLOCK *next;                                // 0x00
    char field_4[0x18];                            // 0x04
    Tuple *first;                                  // 0x1c
    Tuple *last;                                   // 0x20
    char field_24[0x94];                           // 0x24
    int field_b8;                                  // 0xb8
};

struct Graph {
    tagBLOCK *first;                               // 0x00
    tagBLOCK *last;                                // 0x04
};

struct tagWPARANGEDESC {
    char field_0[0x29];                            // 0x00
    unsigned char field_29;                        // 0x29
};

struct tagWPACONSTINFO {
    char field_0[0x10];                            // 0x00
};

extern const unsigned long RegAttrib[];
extern const unsigned char TupCCInverse[], TupCCReverse[];

char *__fastcall getmem(unsigned, unsigned);
unsigned char __fastcall WpaSetRangeHelper(Tuple *, Tuple *, Tuple **, Tuple **, unsigned char *,
                                           unsigned char *);
tagWPARANGEDESC *__fastcall WpaSetRangeDesc(tagWPARANGEDESC *, Tuple *, Tuple *, unsigned char, Tuple *,
                                            tagMEMPOOL);
int __fastcall WpaGetSSARangeInfo(Tuple *, tagWPARANGEDESC *, tagWPACONSTINFO *,
                                           tagWPARANGEDESC **);
unsigned char __fastcall WpaGenRangeFromAssume(Tuple *, tagWPACONSTINFO *, tagWPARANGEDESC **);
void __fastcall WpaMakeCmpTautology(Tuple *, unsigned char);

static __forceinline unsigned MaskOf(unsigned char kind, unsigned kinds)
{
    unsigned mask = (1 << kind) & kinds;
    __assume(kinds != 0);
    return mask;
}
static __forceinline unsigned KindMask(Tuple *t, unsigned kinds)
{
    unsigned mask = (1 << t->kind) & kinds;
    __assume(t != 0);
    return mask;
}
// For masks that fit a byte. The second spelling keeps c2 from sharing the shift with the first.
static __forceinline unsigned LowKindMask(Tuple *t, unsigned kinds)
{
    unsigned mask = (1 << t->kind) & kinds;
    __assume(t != 0);
    return (unsigned char)mask;
}
static __forceinline unsigned LowKindMaskAgain(Tuple *t, unsigned kinds)
{
    unsigned mask = (1 << (int)(signed char)t->kind) & kinds;
    __assume(t != 0);
    return (unsigned char)mask;
}
static __forceinline Tuple *NextOf(Tuple *t)
{
    Tuple *next = t->next;
    __assume(t != 0);
    return next;
}

// @ 0x1012d5b0 forced 0,2,3,38,39,1~,4,7,9,10,11,13,17,18,19,20,21,23,24,26,27,29,30,31,36,37,25,40,5,6,8,14,15,12,28,22/16,32,33,34,35; conv ?WpaGenRangeFromAssume@@YIEPAVTuple@@PAUtagWPACONSTINFO@@PAPAUtagWPARANGEDESC@@@Z dead=1; spill k0x180; reg _t$1 esi; reg _value$1 edi; prio _swapped$1 after:_condition$1; prio k1 after:_swapped$1; reg k1 edx; prio t493 last; reg t498 eax; reg t497 ecx; corder _low$1 < _high$1; corder _high$1 < _constant$1$4178; corder _constant$1$4178 < _relation$1
void __fastcall WpaRangeGlobopt(tagFUNC *func)
{
    tagWPARANGEDESC **ranges = (tagWPARANGEDESC **)getmem(0, (((int &)tlsContext.lastDefinition) + 1) * 4);
    tagWPACONSTINFO *consts = (tagWPACONSTINFO *)getmem(0, (((int &)tlsContext.lastDefinition) + 1) * 16);
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        Tuple *end = block->last;
        Tuple *next;
        for (Tuple *t = block->first->next; t != end; t = next) {
            next = t->next;
            if (!(t->flags & 1) || t->opcode != 0x53d)
                continue;
            if (block->field_b8 <= 1 && WpaGenRangeFromAssume(t, consts, ranges))
                continue;

            // A compare of a value with a constant, on either side.
            Tuple *value = t->src;
            Tuple *high = 0;
            Tuple *constant;
            unsigned char swapped = 0;
            Tuple *low;
            unsigned char kind = value->kind;
            low = 0;
            if (MaskOf(kind, 0x180)) {
                constant = value;
                value = value->next;
                swapped = 1;
            } else {
                if (!KindMask(NextOf(value), 0x180))
                    continue;
                constant = *(Tuple *volatile *)&value->next;    // the original reads it twice
            }
            if (!LowKindMask(value, 6) && !LowKindMaskAgain(value, 0x60))
                continue;
            if (value->kind == 1 && value->reg && value->reg->field_8 == 1 &&
                (RegAttrib[value->reg->field_20] & 4))
                continue;
            if (!value->prev)
                continue;

            Tuple *out;
            Tuple *use = Tuple::FindUseSym(t, t->dst->sym, &out);
            if (!use)
                continue;
            if (use->kind != 0x10 && use->kind != 0x11)
                continue;
            unsigned char condition;
            if (use->kind == 0x10)
                condition = (unsigned char)use->field_3c;
            else
                condition = use->condition & 0x1f;
            unsigned char relation = condition;
            if (condition == 1 || condition == 2)
                swapped = 0;
            if (swapped)
                relation = TupCCReverse[condition];

            unsigned char inverted;
            if (!WpaSetRangeHelper(constant, value, &low, &high, &relation, &inverted))
                continue;
            // The original keeps the range in the variable of the low bound.
            tagWPARANGEDESC *range = WpaSetRangeDesc(0, low, high, relation, value, MEMPOOL_ZERO);
            unsigned bits = value->type.bits;
            Tuple *previous = value->prev;
            low = (Tuple *)range;
            if (bits != previous->type.bits)
                continue;
            if (!WpaGetSSARangeInfo(previous, (tagWPARANGEDESC *)low, consts, ranges))
                continue;
            unsigned char known = ((tagWPARANGEDESC *)low)->field_29 & 1;
            if (((((tagWPARANGEDESC *)low)->field_29 >> 1) & 1) ^ known) {
                if (!(known ^ inverted))
                    condition = TupCCInverse[condition];
                WpaMakeCmpTautology(t, condition);
            }
        }
    }
}
