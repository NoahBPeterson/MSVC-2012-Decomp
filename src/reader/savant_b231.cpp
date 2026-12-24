// Batch 231: dop2_Codegen (main.obj), WpaRangeGlobopt (wpautl.obj) and RdrEmitPostList (reader.obj).
//
// The back-end types these functions read are declared here as the code uses them, with
// 17.00.61030's offsets; the static members keep the compiler's own signatures so the calls
// carry the original names.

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

// The compiler's per-thread state, at its offsets in the thread's block.
struct ThreadState {
    char field_0[0x850];                           // 0x0000
    tagMOD *mod;                                   // 0x0850
    char field_854[0xdcbc - 0x854];                 // 0x0854
    int field_dcbc;                                // 0xdcbc
    char field_dcc0[0xdcd0 - 0xdcc0];               // 0xdcc0
    tagSYMTAB *field_dcd0;                          // 0xdcd0
    char field_dcd4[0xdce0 - 0xdcd4];               // 0xdcd4
    int field_dce0;                                // 0xdce0
    char field_dce4[0xdcf4 - 0xdce4];               // 0xdce4
    int field_dcf4;                                // 0xdcf4
    char field_dcf8[0xdd44 - 0xdcf8];               // 0xdcf8
    int field_dd44;                                // 0xdd44
    char field_dd48[0xec38 - 0xdd48];               // 0xdd48
    int field_ec38;                                // 0xec38
    char field_ec3c[0xf5e0 - 0xec3c];               // 0xec3c
    int field_f5e0;                                // 0xf5e0
    char field_f5e4[0xf6d8 - 0xf5e4];               // 0xf5e4
    unsigned char field_f6d8;                      // 0xf6d8
    char field_f6d9[0x114dc - 0xf6d9];              // 0xf6d9
    int field_114dc;                               // 0x114dc
    char field_114e0[0x123f4 - 0x114e0];            // 0x114e0
    int field_123f4;                               // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;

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

// @ 0x100971a0 open 78% layout: the profile keeps the ExitPass checks in a cold piece and the TLS base in a local; the pass sequence itself matches
int __fastcall dop2_Codegen(tagFUNC *func)
{
    if (tls_0.mod->field_398 & 0x78000000) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.field_dcbc = 0;
        BGIInsertChecks(func);
        tls_0.field_dcbc = 0;
    }
    if (!tls_0.field_dcf4 || FWvmSafe.value)
        dop2_InsertProfileProbes(func);
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.field_dcbc = 0;
    MscConvertVolatileOps(func);
    tls_0.field_dcbc = 0;
    tls_0.field_dd44 = 1;
    if ((!tls_0.field_dcf4 || FWvmSafe.value) && tls_0.field_123f4 == 0) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.field_dcbc = 0;
        AddrModes(func);
        tls_0.field_dcbc = 0;
    }
    if (func->flags_e4 & 0x4000000)
        tls_0.field_dcbc = 0;
    if (tls_0.field_dcf4) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.field_dcbc = 0;
        if (!SSGetEEAlwaysPartialInline(func->symbol))
            InlCollectInfo(func);
        tls_0.field_dcbc = 0;
    }
    if (tls_0.field_123f4) {
        if (tls_0.field_dcf4) {
            if (AbortInProgress)
                ExitPass(0x80);
            tls_0.field_dcbc = 0;
            WvmUndoCSEs(func);
            tls_0.field_dcbc = 0;
        }
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.field_dcbc = 0;
        GCPropogateGCRefs(func);
        WvmCodegen(func);
        return 1;
    }
    if (tls_0.field_dcf4 && !FWvmSafe.value) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.field_dcbc = 0;
        FgReturnValueMerge(func);
        tls_0.field_dcbc = 0;
    }
    tls_0.field_f6d8 = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.field_dcbc = 0;
    VECT_CgTranslateToMachineDependent(func);
    tls_0.field_dcbc = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.field_dcbc = 0;
    tls_0.field_f5e0 = 0;
    MscTrackParameterAndFunctionUsage(func);
    if (tls_0.field_f5e0)
        MscCleanupParameterAppearances(func);
    tls_0.field_dcbc = 0;
    if (tls_0.field_dcf4 && !FWvmSafe.value && !SSGetEEAlwaysPartialInline(func->symbol)) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.field_dcbc = 0;
        MscSetDeadParamMap(func);
        tls_0.field_dcbc = 0;
    }
    if (tls_0.field_dcf4 && !FWvmSafe.value) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.field_dcbc = 0;
        GSRecordVulnerableParameters(func);
        tls_0.field_dcbc = 0;
    }
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.field_dcbc = 0;
    MscPreLowerPeeps(func);
    tls_0.field_dcbc = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.field_dcbc = 0;
    FgInsertPragmas(func);
    Lower(func);
    if (tls_0.field_ec38)
        MscVolatileCleanup(func);
    tls_0.field_dcbc = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.field_dcbc = 0;
    LoProcessFormalParams(func);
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

// @ 0x1016c9d0 open 85% layout: the profile moves the conversion tail into a cold piece and the original keeps a 0x14 frame with separate slots for the stack pointer
void __fastcall RdrEmitPostList(tagTUPSTACK **stack, tagNODE *node)
{
    tagTUPSTACK *s = *stack;
    int flag = 0;
    if (!tls_0.field_dce0) {
        if (node->opcode == 0x38 || node->opcode == 0x39) {
            RdrGetCondCode(&s);
            flag = 1;
        }
    }
    Tuple *t = RdrTopStackDst(s, flag, g_103ea4cc);
    if (tls_0.field_dce0 || node->opcode == 0xbd || node->opcode == 0x41 || node->opcode == 0x3b ||
        node->opcode == 0x3e || node->opcode == 0x40) {
        if (!(((1 << t->kind) & 6) && t->sym->field_8 == 3) || t->sym->definition != 0) {
            if (t->type.BaseType() == 6 || t->type.BaseType() == 7) {
                tagSYMBOL *sym = newnametab(tls_0.field_dcd0->field_18, 6, t->type.size(), 1,
                                            MEMPOOL_ZERO, 4, 0, 0);
                Tuple *uv = Tuple::MakeUserVar(sym);
                unsigned long op = tls_0.field_dd44 ? 0x525 : (Tuple::HasVolatile(t) ? 0x527 : 0x525);
                s->tail = Tuple::MakeMbUnary(op, t->type, uv, t,
                                             Tuple::MakeIntConst(g_103ea4bc, t->type.size()),
                                             Tuple::InsertListAfter, s->tail);
                t = uv;
            } else {
                Tuple *tmp = Tuple::MakeTmpVar(t->type);
                tmp->sym->field_b |= 4;
                s->tail = Tuple::MakeUnary(0x510, t->type, tmp, t, Tuple::InsertListAfter, s->tail);
                t = tmp;
            }
        }
    }
    if (!(((1 << t->kind) & 6) && t->sym->field_8 == 3)) {
        TupleType type = t->type;
        unsigned base = type.BaseType();
        int limit = 8;
        if (base == 6 || base == 7) {
            unsigned size = type.size();
            if (size != 0 && size <= (unsigned short)limit && !(size & (size - 1)) && tls_0.field_123f4 == 0) {
                t = Tuple::MakeTmpReg(type);
            } else {
                Tuple *uv = Tuple::MakeUserVar(newnametab(tls_0.field_dcd0->field_18, 6,
                                                          (unsigned short)size, 1, MEMPOOL_ZERO, 4, 0, 0));
                Tuple *mb = Tuple::MakeMbUnary(0x525, t->type, uv, t,
                                               Tuple::MakeIntConst(g_103ea4bc, t->type.size()),
                                               Tuple::InsertListAfter, s->tail);
                t = mb->dst;
                if ((size != 0 && (unsigned short)size <= 8) && !(size & (size - 1)) && tls_0.field_123f4 == 0)
                    t->sym->definition = mb;
                s->tail = mb;
            }
        } else {
            Tuple *u = Tuple::MakeTmpUnary(0x510, t->type, t, Tuple::InsertListAfter, s->tail);
            s->tail = u;
            t = u->dst;
        }
    }
    RdrAppendPostList(s);
    if (((1 << t->kind) & 6) && t->sym->definition) {
        if (t->sym->definition->opcode == 0x53d && tls_0.field_dcf4 && !FWvmSafe.value) {
            RdrMoveCmpToBranch(t->sym->definition, s);
            return;
        }
    }
    Tuple::InsertListAfter(s->tail, t, 0);
    s->tail = t;
}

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

// @ 0x1012d5b0 forced 0,2,3,38,39,1~,4,7,9,10,11,13,17,18,19,20,21,23,24,26,27,29,30,31,36,37,25,40,5,6,8,14,15,12,28,22/16,32,33,34,35; conv ?WpaGenRangeFromAssume@@YIEPAVTuple@@PAUtagWPACONSTINFO@@PAPAUtagWPARANGEDESC@@@Z dead=1; spill k0x180; reg _t$1 esi; reg _value$1 edi; prio _swapped$1 after:_condition$1; prio k1 after:_swapped$1; reg k1 edx; prio t493 last; reg t498 eax; reg t497 ecx; corder _low$1 < _high$1; corder _high$1 < _constant$1$3270; corder _constant$1$3270 < _relation$1
void __fastcall WpaRangeGlobopt(tagFUNC *func)
{
    tagWPARANGEDESC **ranges = (tagWPARANGEDESC **)getmem(0, (tls_0.field_114dc + 1) * 4);
    tagWPACONSTINFO *consts = (tagWPACONSTINFO *)getmem(0, (tls_0.field_114dc + 1) * 16);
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
