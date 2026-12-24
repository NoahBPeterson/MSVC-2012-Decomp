// fgopt.obj and inline.obj decision functions of 17.00.61030, reconstructed from the disassembly.
// The compiler's internal records are known only from the code that reads them, so members are named by what
// the code does with them; the public function names and their mangled types are the compiler's.
// The records are unaligned throughout (a pointer at 0x37 of a symbol, a flags word at 0x3b), so all are packed.
#pragma pack(push, 1)

struct tagBLOCK;
struct tagFUNC;
struct tagSYM;
struct tagSYMBOL;
struct tagPAS;
struct tagARC;
struct tagGRAPH;
struct tagGRAPHEDGE;
struct tagCORSIG;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> OptRef;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

// The compiler's thread state: one thread-local block, read at these offsets (docs/codegen.md,
// "Thread-local state").
struct ThreadState {
    char pad_0[0x850];
    void *field_850;               // 0x850
    char pad_854[0xd45c];
    int field_dcb0;                // 0xdcb0
    char pad_dcb4[0x8];
    int field_dcbc;                // 0xdcbc
    char pad_dcc0[0xc];
    void *field_dccc;               // 0xdccc
    char pad_dcd0[0x38];
    int field_dd08;                // 0xdd08
    char pad_dd0c[0xdd4];
    int field_eae0;                // 0xeae0
    int field_eae4;                // 0xeae4
    int field_eae8;                // 0xeae8
    int field_eaec;                // 0xeaec
    int field_eaf0;                // 0xeaf0
    int field_eaf4;                // 0xeaf4
    int field_eaf8;                // 0xeaf8
    int field_eafc;                // 0xeafc
    int field_eb00;                // 0xeb00
    int field_eb04;                // 0xeb04
    int field_eb08;                // 0xeb08
    int field_eb0c;                // 0xeb0c
    int field_eb10;                // 0xeb10
    int field_eb14;                // 0xeb14
    int field_eb18;                // 0xeb18
    int field_eb1c;                // 0xeb1c
    int field_eb20;                // 0xeb20
    int field_eb24;                // 0xeb24
    int field_eb28;                // 0xeb28
    int field_eb2c;                // 0xeb2c
    int field_eb30;                // 0xeb30
    char pad_eb34[0x8];
    int field_eb3c;                // 0xeb3c
    char pad_eb40[0x4];
    int field_eb44;                // 0xeb44
    int field_eb48;                // 0xeb48
    int field_eb4c;                // 0xeb4c
    int field_eb50;                // 0xeb50
    char pad_eb54[0xc];
    int field_eb60;                // 0xeb60
    int field_eb64;                // 0xeb64
    char pad_eb68[0x8];
    int field_eb70;                // 0xeb70
    int field_eb74;                // 0xeb74
    int field_eb78;                // 0xeb78
    int field_eb7c;                // 0xeb7c
    int field_eb80;                // 0xeb80
    int field_eb84;                // 0xeb84
    int field_eb88;                // 0xeb88
    int field_eb8c;                // 0xeb8c
    int field_eb90;                // 0xeb90
    int field_eb94;                // 0xeb94
    int field_eb98;                // 0xeb98
    char pad_eb9c[0x1ba0];
    int field_1073c;                // 0x1073c
    char pad_10740[0xcb4];
    unsigned char *field_113f4;     // 0x113f4
    char pad_113f8[0xffc];
    int field_123f4;                // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;
extern const unsigned TupCCChain[];
extern int g_103e7358;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f
    TupleType type;                // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    union { tagBLOCK *block; int field_1c; };                    // 0x1c
    unsigned short line;           // 0x20
    unsigned short field_22;       // 0x22
    union { int field_24; tagSYM *sym; };                        // 0x24
    union { int field_28; tagSYM *reg; };                        // 0x28
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    int field_38;                  // 0x38
    union { int field_3c; Tuple *condSetterList; };              // 0x3c
    int field_40;                  // 0x40
    int field_44;                  // 0x44
    unsigned short field_48;       // 0x48
    unsigned short field_4a;       // 0x4a
    int field_4c;                  // 0x4c
    int field_50;                  // 0x50
    int field_54;                  // 0x54

    unsigned char __fastcall get_kind();
    static Tuple *__fastcall FindNext(Tuple *t, unsigned char kind);
    static Tuple *__fastcall FindNextLabelOrInstr(Tuple *t);
    static Tuple *__fastcall MakeTmpVar(TupleType type);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                       void (__fastcall *fn)(Tuple *, Tuple *), Tuple *c);
    static Tuple *__fastcall MakeMbUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                                         void (__fastcall *fn)(Tuple *, Tuple *), Tuple *d);
    static Tuple *__fastcall SetSymbolTagAcrossAssignsInBlock(Tuple *t, tagSYM *sym);
    static void __fastcall Remove(Tuple *t, int flags);
    static Tuple *__fastcall MakeBranch(unsigned long opcode, unsigned char cc, Tuple *a, Tuple *b, Tuple *c,
                                        void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static void __fastcall MoveBefore(Tuple *where, Tuple *t);
    static void __fastcall Replace(Tuple *t, Tuple *with);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall MakeDataAddr(unsigned long op, tagSYM *sym);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                                          void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static void __fastcall InsertBeforeSrc(Tuple *t, Tuple *a, Tuple *b);
    static void __fastcall RemoveDst(Tuple *t, Tuple *dst);
    static void __fastcall Free(Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall FindSrcRegInterf(Tuple *t, tagSYM *sym);
    static int __fastcall IsSttniCmp(Tuple *t);
    static Tuple *__fastcall FindOrMakeAnAdjacentLabel(Tuple *t);
    static void __fastcall ReplaceBranchTarget(Tuple *t, Tuple *dest, int flag);
    static void __fastcall RemoveBranch(Tuple *t);
    static Tuple *__fastcall MakePhysReg(unsigned long reg, TupleType type);
};

struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    char pad_4[8];
    tagARC *arc;                   // 0x0c
    char pad_10[0x1c - 0x10];
    Tuple *first;                  // 0x1c
    Tuple *last;                   // 0x20
};

struct tagARC {
    char pad_0[0x0c];
    tagBLOCK *target;              // 0x0c
};

struct tagFLOWGRAPH {
    tagBLOCK *first;               // 0x00
    tagBLOCK *last;                // 0x04
};

struct tagFUNC {
    tagSYMBOL *field_0;           // 0x00
    char pad_4[4];
    tagFLOWGRAPH *graph;          // 0x08
    int field_c;                  // 0x0c
    char pad_10[0x38];
    int field_48;                 // 0x48
    char pad_4c[0x98];
    unsigned field_e4;            // 0xe4
};

struct tagSYM {
    char pad_0[9];
    unsigned char field_9;        // 0x09
    char pad_a;                   // 0x0a
    unsigned char field_b;        // 0x0b
    void *field_c;                // 0x0c
    char pad_10[0x18 - 0x10];
    Tuple *def;                   // 0x18
    char pad_1c[4];
    int field_20;                 // 0x20
    int field_24;                 // 0x24
};

// The two levels a symbol's field_c leads to, read by the struct-temporary promotion.
struct SymAux {
    char pad_4[4];
    void *field_4;                 // 0x04
};
struct SymAux2 {
    char pad_20[0x20];
    unsigned field_20;             // 0x20
    char pad_24[0x55 - 0x24];
    tagCORSIG *field_55;           // 0x55
};

// The memory locations a PAS covers.
struct tagPASEntry {
    char pad_0[8];
    unsigned char kind;            // 0x08
    char pad_9[0x38 - 9];
    tagPAS *field_38;              // 0x38
};
struct tagPAS {
    tagPAS *next;                  // 0x00
    tagPASEntry *entry;            // 0x04
};

unsigned char __fastcall FgMdInstrsMatch(Tuple *a, Tuple *b);
tagPAS *__fastcall ItfGetPas(unsigned op);
int __fastcall ItfKilledInRange(Tuple *a, Tuple *b, Tuple *c);
Tuple *__fastcall FgCompareMergeHelper(Tuple *a, Tuple *b, Tuple *c, int d, int e);
Tuple *__fastcall FgFindCompare(Tuple *t, Tuple *(__fastcall *fn)(Tuple *));
int __fastcall FgAreSameCompare(Tuple *a, Tuple *b, Tuple *c, int d, int e);
int __fastcall PogoFgAllowTRE(Tuple *t);
void __fastcall PogoFgHandleTRE(tagBLOCK *b, Tuple *t, Tuple *u);
tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall FgMakeLabelInBlock(tagSYMBOL *sym, tagBLOCK *block);
tagARC *__fastcall FgAddArc(tagFUNC *f, tagBLOCK *a, tagBLOCK *b);
void __fastcall GrDeleteEdge(tagGRAPH *g, tagGRAPHEDGE *e);
void __fastcall WvmPromoteStructTemp(Tuple *t, tagCORSIG *sig);

// @ 0x10189530 open 86% layout: profile-chosen block order (cold area) and register choices; whole body
unsigned char __fastcall FgConvertTailRecursionToLoop(tagFUNC *f, tagBLOCK *b, Tuple *call)
{
    Tuple *t = Tuple::FindNext(f->graph->first->first, 0x17);
    Tuple *param = t->parameters;
    Tuple *argList = call->src->next;
    Tuple *arg = argList;
    int state = 0;

    // The call's arguments against the callee's parameters.
    while (arg) {
        if (!param) {
            state = -1;
            break;
        }
        if (arg->kind == 0xb) {
            state = 1;
            break;
        }
        if (FWvmSafe.value && (((tagSYM *)param->field_24)->field_9 & 1))
            return 0;
        if (!(arg->field_1c & 0x80)) {
            unsigned base = arg->type.BaseType();
            if (base == 6 || base == 7) {
                Tuple *src = arg->sym->def->src;
                if ((1 << src->kind) & 6) {
                    tagSYM *q = src->sym;
                    if (q->def) {
                        Tuple *p = q->def;
                        if (p->kind == 0x12 && p->field_48 == 0xdf) {
                            state = 1;
                            break;
                        }
                    }
                }
            }
            param = param->next;
        }
        arg = arg->next;
    }
    if (state >= 0 && param)
        return 0;

    // Every remaining argument must be a PAS, and none of its locations may be a parameter or frame slot.
    if (arg) {
        if (arg->kind != 0xb)
            return 0;
        for (; arg; arg = arg->next) {
            if (arg->kind != 0xb)
                continue;
            for (tagPAS *pas = ItfGetPas(arg->field_24); pas; pas = pas->next) {
                tagPASEntry *x = pas->entry;
                if (!x)
                    break;
                if (x->kind == 0xc) {
                    tagPAS *p = x->field_38;
                    if (!p)
                        continue;
                    x = p->entry;
                }
                if (x->kind == 4 || x->kind == 5)
                    return 0;
            }
        }
    }

    if (tls_0.field_1073c) {
        if (!PogoFgAllowTRE(call))
            return 0;
    }
    tls_0.field_dcbc = call->line;
    if (call->line)
        tls_0.field_dcb0 = call->line + f->field_48;

    Tuple *p = t->parameters;
    Tuple *a = argList;
    while (a) {
        if (a->kind == 0xb)
            break;
        if (!(a->field_1c & 0x80)) {
            Tuple *def = a->sym->def;
            TupleType tt;
            tt.bits = p->type.bits;
            Tuple *tmp = Tuple::MakeTmpVar(tt);
            ((tagSYM *)tmp->field_24)->field_b |= 4;
            unsigned base = tt.BaseType();
            if (base == 6 || base == 7) {
                TupleType constType;
                constType.bits = g_103e7358;
                Tuple *k = Tuple::MakeIntConst(constType, (int)(p->type.bits & 0xfff));
                k->field_1c |= 0x40;
                int done = 0;
                if (tls_0.field_123f4) {
                    SymAux2 *aux = (SymAux2 *)((SymAux *)((tagSYM *)p->field_24)->field_c)->field_4;
                    if (aux->field_20 & 0x2000000)
                        WvmPromoteStructTemp(call, aux->field_55);
                    if (tls_0.field_123f4 && ((1 << def->src->kind) & 6) && def->src->sym->def) {
                        Tuple *q = def->src->sym->def;
                        if (q->kind == 0x12 && q->field_48 == 0x21b) {
                            Tuple *k2 = Tuple::MakeTmpUnary(0x50d, constType,
                                                            Tuple::MakeDataAddr(0x4fc, (tagSYM *)tmp->field_24),
                                                            Tuple::InsertBefore, q);
                            Tuple::InsertBeforeSrc(q, q->src, k2->dst);
                            q->field_48 = 0x21c;
                            Tuple::RemoveDst(q, q->dst);
                            done = 1;
                        }
                    }
                }
                if (!done) {
                    Tuple *u = Tuple::MakeMbUnary(0x525, tt, tmp, def->src, k, Tuple::InsertBefore, def);
                    Tuple::SetSymbolTagAcrossAssignsInBlock(u, (tagSYM *)p->field_24);
                }
                Tuple::MakeMbUnary(0x525, tt, p, tmp, k, Tuple::InsertBefore, call);
                Tuple::Free(k);
            } else {
                unsigned op = TupleType::EquivType(tt, a->type) ? 0x510 : 0x514;
                Tuple *u = Tuple::MakeUnary(op, tt, tmp, def->src, Tuple::InsertBefore, def);
                Tuple::SetSymbolTagAcrossAssignsInBlock(u, (tagSYM *)p->field_24);
                Tuple::MakeUnary(0x510, tt, p, tmp, Tuple::InsertBefore, call);
            }
            Tuple::Remove(def, 0);
            p = p->next;
        }
        a = a->next;
    }

    // The call becomes a jump back to the entry: drop its edge, make the label and the branch.
    GrDeleteEdge((tagGRAPH *)f->graph, (tagGRAPHEDGE *)b->arc);
    tagBLOCK *entry = f->graph->first;
    tagBLOCK *succ = entry->arc->target;
    Tuple *label = succ->first->next;
    if (label->kind != 0x1a) {
        tagSYMBOL *sym = newlabel();
        label = FgMakeLabelInBlock(sym, succ);
    }
    Tuple *branch = Tuple::MakeBranch(0x547, 0, label, 0, 0, 0, 0);
    if (tls_0.field_1073c)
        PogoFgHandleTRE(entry->next, call, branch);
    for (;;) {
        if (call->next->get_kind() == 0x16) {
            Tuple::MoveBefore(call, call->next);
            continue;
        }
        Tuple::Replace(call, branch);
        FgAddArc(f, b, (tagBLOCK *)label->field_28);
        return 1;
    }
}

// A pointer kept unaligned at 0x37 of a symbol record.
#pragma pack(push, 1)
struct UnalignedTuplePtr { char pad[0x37]; Tuple *ptr; };
#pragma pack(pop)

// ---- InlCallGraphDecision (inline.obj) ----

// The inliner's cost-model constants and state, in the compiler's thread block.

struct Options {
    char pad_0[0x398];
    unsigned char field_398;      // 0x398
};

struct tagCANDIDATES {
    tagCANDIDATES *next;          // 0x00
    Tuple *field_4;               // 0x04  the call
    char pad_8[8];
    int field_10;                 // 0x10
    int field_14;                 // 0x14
    char pad_18;
    unsigned char field_19;       // 0x19
    char pad_1a[2];
    unsigned field_1c;            // 0x1c
};

struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;       // 0x00
    char pad_4[8];
    void *target;                 // 0x0c
    char pad_10[4];
    unsigned field_14;            // 0x14
};

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;       // 0x00
    tagSYMBOL *sym;               // 0x04
    tagSYMBOL *alias;             // 0x08
    tagCALLGRAPHEDGE *callees;    // 0x0c
    char pad_10[4];
    unsigned field_14;            // 0x14
    char pad_18[0x80 - 0x18];
    unsigned field_80;            // 0x80
    char pad_84[0xbb - 0x84];
    int field_bb;                 // 0xbb
    char pad_bf[0xef - 0xbf];
    unsigned char field_ef;       // 0xef
    unsigned char field_f0;       // 0xf0
    char pad_f1[0xfc - 0xf1];
    unsigned char field_fc;       // 0xfc
};

struct tagSYMBOL {
    char pad_0[0x20];
    unsigned field_20;            // 0x20
    char pad_24[0x10];
    unsigned char field_34;       // 0x34
    char pad_35[6];
    unsigned field_3b;            // 0x3b
    char pad_3f[0x19];
    tagCALLGRAPHNODE *entry;      // 0x58
    unsigned field_5c;            // 0x5c
    char pad_60[0x8e - 0x60];
    unsigned field_8e;            // 0x8e
};

class BottomUpInformation {
public:
    bool __fastcall get_ipIsNoReturn();
};

struct tagINLSAVINGS {
    unsigned long foldBytes;         // 0x00
    unsigned long numCmps;           // 0x04
    int callsInlinedPure;            // 0x08
    unsigned long callBytes;         // 0x0c
    unsigned long loopCmps;          // 0x10
    unsigned long codeAddrArgs;      // 0x14
    unsigned long dataAddrArgs;      // 0x18
    unsigned long constArgs;         // 0x1c
    unsigned long pureCodeAddrArgs;  // 0x20
};

int __fastcall InlExtractFuncSize(tagCALLGRAPHNODE *node);
tagINLSAVINGS *__fastcall InlBenefit(tagCALLGRAPHNODE *node, Tuple *call, tagFUNC *func, int pogo);
int __fastcall InlBadCandidate(tagCALLGRAPHNODE *node, Tuple *t, int a, tagFUNC *func);
unsigned char __fastcall InlGetCalleeMaxLifeTimes(Tuple *t);
unsigned char __fastcall InlGetCalleeRegPres(Tuple *t);
unsigned char __fastcall InlMergeActualFormalPres(Tuple *t);
int __fastcall SSGetIsExpanding(tagSYMBOL *sym);
extern "C" __int64 __allmul(__int64 a, __int64 b);
extern "C" unsigned __int64 __aulldiv(unsigned __int64 a, unsigned __int64 b);

#pragma pack(pop)



