// Functions of ssapeepscommon.obj, ssapeeps.obj and inline.obj, from c2.dll 17.00.61030.
// The Tuple layout is read off 17.00.61030, as in src/include/tuple.h; the
// members are declared here so their public names come out right.

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

struct tagSYMBOL;
struct tagSYM;
struct tagBLOCK;
struct tagFLOWGRAPH;
struct tagFUNC;
struct tagPARAMCMP;
struct tagGRAPH;

class TupleType {
public:
    unsigned bits;                  // 0x00
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    unsigned field_14;              // 0x14
    union { Tuple *prev; Tuple *udLink; };          // 0x18
    union { void *block; unsigned operandFlags; };  // 0x1c
    unsigned field_20;              // 0x20
    union { void *field_24; Tuple *symTuple; tagSYM *sym; }; // 0x24
    union { void *reg; int field_28; };             // 0x28
    union { int field_2c; Tuple *parameters; };     // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    void set_ssa_DefNo(unsigned value);
};

#pragma pack(push, 1)
struct InlNode {
    char pad_0[0x20];
    tagPARAMCMP (*field_20)[];    // 0x20
    char pad_24[0xbb - 0x24];
    int field_bb;                   // 0xbb
    char pad_bf[0xe9 - 0xbf];
    unsigned short field_e9;        // 0xe9
    unsigned short field_eb;        // 0xeb
    unsigned short field_ed;        // 0xed
    unsigned char field_ef;         // 0xef
    unsigned char field_f0;         // 0xf0
    unsigned char field_f1;         // 0xf1
    unsigned char field_f2;         // 0xf2
    char pad_f3[0xfc - 0xf3];
    unsigned flags;                 // 0xfc
};

struct tagSYMBOL {
    char pad_0[0x58];
    InlNode *node;                  // 0x58
    long instantiationFlags;        // 0x5c
};

struct tagSYM {
    char pad_0[8];
    unsigned char kind;             // 8
    unsigned char flags_9;          // 9
    char pad_a[2];
    tagSYM *root;                   // 0xc
    char pad_10[0x20 - 0x10];
    unsigned number;                // 0x20
    char pad_24[4];
    int field_28;                   // 0x28
    char pad_2c[0x38 - 0x2c];
    unsigned flags;                 // 0x38
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *firstTuple;              // 0x1c
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0
    tagBLOCK *last;                 // 4
};

struct tagFUNC {
    tagSYMBOL *symbol;              // 0
    int field_4;
    tagFLOWGRAPH *flowGraph;        // 8
    int field_c;
};

struct SsaUse {
    void *sym;                      // 0
    Tuple *use;                     // 4
};

struct SsaDefUses {
    unsigned count;                 // 0
    unsigned capacity;              // 4
    SsaUse *list;                   // 8
};

struct ProfileState {
    char pad_0[0x363];
    unsigned char field_363;        // 0x363
    char pad_364[0x398 - 0x364];
    unsigned char flags;            // 0x398
};

struct DcccInfo {
    char pad_0[0x58];
    tagSYM *field_58;               // 0x58
    char pad_5c[0xe8 - 0x5c];
    unsigned field_e8;              // 0xe8
};

struct ThreadState {
    char pad_0[0x850];
    ProfileState *field_850;        // 0x850
    char pad_854[0xdccc - 0x854];
    DcccInfo *field_dccc;          // 0xdccc
    char pad_dcd0[0xdcf4 - 0xdcd0];
    int optimizing;                 // 0xdcf4
    char pad_dcf8[0xeae0 - 0xdcf8];
    unsigned field_eae0;            // 0xeae0
    char pad_eae4[0xeba4 - 0xeae4];
    int field_eba4;                 // 0xeba4
    char pad_eba8[0x1073c - 0xeba8];
    int pogoPhase;                  // 0x1073c
    char pad_10740[0x113f4 - 0x10740];
    char *field_113f4;             // 0x113f4
    char pad_113f8[0x114cc - 0x113f8];
    SsaDefUses *defUses;            // 0x114cc
};
#pragma pack(pop)

extern __declspec(thread) ThreadState tls_0;
extern const unsigned long RegAttrib[];
extern const __int64 Opcode_dope[];
extern TupleType g_103fa2e0;

enum tagMEMPOOL { MP_8 = 8 };
void freemem(tagMEMPOOL);

bool __fastcall SSGetEEAlwaysPartialInline(tagSYMBOL *sym);
void __fastcall MscCheckNoReturn(tagFUNC *func);
void __fastcall PogoCgInlBenefit(tagFUNC *func);
class BottomUpInformation {
public:
    static bool __fastcall IsReadDeterministic(tagSYMBOL *sym);
};
int __fastcall SSGetIsExpanding(tagSYMBOL *sym);
void __fastcall FgFreeDomInfoGraph(tagFLOWGRAPH *graph);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *sym, int verbose);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *graph);
void __fastcall FgFindDominatedGraph(tagFLOWGRAPH *graph);
void __fastcall GrInitUnvisited(tagGRAPH *graph);
unsigned __fastcall InlCollectBlockCmpInfo(tagFUNC *func, tagBLOCK *root, Tuple *params,
                                           tagPARAMCMP (**table)[], unsigned short *size, unsigned short *total,
                                           unsigned *effects);
unsigned char __fastcall InlGetMaxLoopSize(tagFUNC *func);
void __fastcall InlFixRelativeCmpSize(tagPARAMCMP (*t)[], unsigned long n, unsigned long d);
void __fastcall LgFreeReachInfoGraph(tagFLOWGRAPH *graph);
unsigned char __fastcall WvmComputeRegisterPressure(tagFUNC *func, void (__fastcall *visit)(tagBLOCK *, Tuple *, unsigned char),
                                               unsigned char a, int b);
unsigned char __fastcall WvmComputeMaxLifeTimes(tagFUNC *func);
void __fastcall WvmCollectDirectSubstCandidates(tagFUNC *func);
int __fastcall MscIsTupCopy(Tuple *t, int flag);
Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **definition);
int __fastcall PpCanPropagateForward(Tuple *a, Tuple *b, Tuple *c);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);
Tuple *__fastcall UseLeaf(Tuple *t);
void __fastcall RemoveSrc(Tuple *t, Tuple *src);
Tuple *__fastcall PrependSrc(Tuple *t, Tuple *a);
int __fastcall LoMoveOpcode(TupleType type);
unsigned __fastcall MapOpcode(unsigned op);
void __fastcall PpSsaTupRemove(Tuple *t);
int __fastcall Init(TupleType *type, unsigned base, unsigned size, unsigned extra);
Tuple *__fastcall SzoRetypeLeaf(Tuple *t, TupleType type, int extra);
Tuple *__fastcall InsertSrc1(Tuple *instr, Tuple *leaf);
Tuple *__fastcall InsertSrc2(Tuple *instr, Tuple *leaf);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
__int64 __cdecl allmul(__int64 a, __int64 b);

// The kind tests keep their mask in a value: the compiler then leaves the
// `shl`/`and` pair alone instead of turning it into a `test` (docs/codegen.md).
__forceinline int Reg12Mask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

__forceinline int Reg56Mask(unsigned char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101ae5c0 open 83% regalloc: the build spills more values than the original (frame 0x3c against 0x34) and orders the opcode cases differently
int __fastcall PpSsaShuffleToScalar(Tuple *t, Tuple **out)
{
    unsigned short mask = 0xfff;
    if (((t->type.bits >> 12 & 0x1f) != 0xc && (t->type.bits >> 12 & 0x1f) != 0xd && (t->type.bits >> 12 & 0x1f) != 0xe) || (unsigned short)(t->type.bits & mask) > 0x10)
        return 0;

    Tuple *src1 = t->src;
    if (!src1)
        return 0;
    Tuple *src2 = src1->next;
    if (!src2)
        return 0;
    Tuple *src3 = src2->next;
    int count = 0;
    TupleType tt;
    if (src3) {
        if (src3->kind != 7)
            return 0;
        count = src3->field_28;
        tt.bits = src3->field_2c;
        tt.bits = 0;
    }
    unsigned n = (unsigned char)count;

    unsigned elemSize;
    switch (t->opcode) {
    case 0x3d5:
    case 0x28c:
        n &= 1;
        elemSize = 8;
        break;
    case 0x28d:
    case 0x3d6:
        n &= 3;
        elemSize = 4;
        break;
    case 0x2a8:
    case 0x3e4:
        n = 1;
        elemSize = 8;
        break;
    case 0x2aa:
    case 0x3e6:
        n = 0;
        elemSize = 8;
        break;
    default:
        return 0;
    }

    Tuple *dst = t->dst;
    if (!dst)
        return 0;
    unsigned char k = dst->kind;
    if (!Reg12Mask(k) && !Reg56Mask(k))
        return 0;
    if (k == 1) {
        tagSYM *r = (tagSYM *)dst->reg;
        if (r && r->kind == 1 && (RegAttrib[r->number] & 4))
            return 0;
    }
    if (!dst->prev)
        return 0;
    if (k != 1 || !dst->reg || ((tagSYM *)dst->reg)->kind != 1)
        return 0;

    unsigned idx = (unsigned)dst->field_14 >> 2;
    unsigned i = 0;
    if (tls_0.defUses[idx].count != 0) {
        do {
            Tuple *name = *(Tuple **)tls_0.defUses[idx].list[i].sym;
            Tuple *use = tls_0.defUses[idx].list[i].use;
            if (use->opcode == 0x52a)
                return 0;
            if (((tagSYM *)name->reg)->field_28 != 0)
                return 0;
            Tuple *chk = MscIsTupCopy(use, 0) ? use : name;
            if ((unsigned short)(chk->type.bits & mask) > elemSize)
                return 0;
            ++i;
        } while (i < tls_0.defUses[idx].count);
    }

    Tuple *v20;
    Tuple *def = PpSsaFindDef(src1, &v20);
    if (!def)
        return 0;
    Tuple *dsrc = def->src;
    int propagate = 0;
    if (MscIsTupCopy(def, 0)) {
        if ((dsrc->kind == 6 || dsrc->kind == 2) && !(dsrc->operandFlags & 0x100)) {
            __int64 prod = allmul((__int64)(n + 1), (__int64)elemSize);
            if ((unsigned __int64)(unsigned short)(dsrc->type.bits & mask) >= (unsigned __int64)prod)
                propagate = PpCanPropagateForward(dsrc, def, t) != 0;
        }
    }

    SsaRemoveAllUses(t);
    Tuple *use = tls_0.defUses[idx].list[0].use;
    if (tls_0.field_850->field_363 != 0) {
        if (n != 0) {
            if (propagate == 0 || tls_0.defUses[(unsigned)v20->field_14 >> 2].count != 0) {
                if (MscIsTupCopy(use, 0) && use->src->kind == 1 &&
                    (use->dst->kind == 2 || use->dst->kind == 6) && tls_0.defUses[idx].count == 1 &&
                    (t->next == use || PpCanPropagateForward(src1, t->next, use))) {
                    SsaAddAllUses(t);
                    SsaRemoveAllUses(use);
                    RemoveSrc(use, use->src);
                    Tuple *leaf = UseLeaf(src1);
                    InsertSrc1(use, leaf);
                    if (elemSize == 4) {
                        Tuple *c = MakeIntConst(g_103fa2e0, n);
                        InsertSrc2(use, c);
                        use->opcode = MapOpcode((Opcode_dope[use->opcode] & 0x4000000) ? 0x310 : 0x247);
                    } else {
                        use->opcode = MapOpcode((Opcode_dope[use->opcode] & 0x4000000) ? 0x32d : 0x145);
                    }
                    SsaAddAllUses(use);
                    PpSsaTupRemove(t);
                    *out = use->next;
                    return 1;
                }
            }
        }
    }
    SsaAddAllUses(t);
    Tuple *leaf;
    if (propagate != 0) {
        leaf = UseLeaf(dsrc);
        leaf->operandFlags &= ~0x40;
        v20 = leaf;
        Init(&tt, t->type.bits >> 12 & 0x1f, elemSize, 0);
        unsigned amount = n * elemSize;
        leaf = SzoRetypeLeaf(leaf, tt, amount);
    } else {
        if (n != 0)
            return 0;
        leaf = UseLeaf(src1);
        leaf->operandFlags &= ~0x40;
    }
    SsaRemoveAllUses(t);
    RemoveSrc(t, src1);
    RemoveSrc(t, src2);
    if (src3)
        RemoveSrc(t, src3);
    PrependSrc(t, leaf);
    SsaAddAllUses(t);
    t->opcode = MapOpcode(LoMoveOpcode(tt));
    *out = t->next;
    return 1;
}

extern TupleType g_103fa300;
int __fastcall PpDstUse(Tuple *a, Tuple *b);
int __fastcall PpSsaCanReplaceByAnotherRegister(Tuple *t, Tuple *reg);
int __fastcall PpSsaMdCanDelete(Tuple *t);
Tuple *__fastcall PpSsaSimpleHigh32BitsZero(Tuple *t);
int __fastcall PpSsaHigh32BitsZero(Tuple *t, int flag, int *out);
tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int offset, int flag);

__forceinline bool OperandWithDef(Tuple *op)
{
    unsigned char k = op->kind;
    if (!Reg12Mask(k)) {
        if (!Reg56Mask(k))
            return false;
    }
    if (k == 1 && op->reg && ((tagSYM *)op->reg)->kind == 1 &&
        (RegAttrib[((tagSYM *)op->reg)->number] & 4))
        return false;
    return op->prev != 0;
}

__forceinline bool IsReg1(Tuple *p)
{
    return p->kind == 1 && p->reg && ((tagSYM *)p->reg)->kind == 1;
}

// @ 0x10076630 open 77% regalloc: the use-list walk and the call-graph node live in different registers; the opcode rewrite paths are simplified
int __fastcall PpSsaMov(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    if (src->kind != 1 || !src->reg || ((tagSYM *)src->reg)->kind != 1)
        return 0;
    Tuple *dst = t->dst;
    if (!OperandWithDef(dst))
        return 0;
    if (!OperandWithDef(src))
        return 0;

    if (IsReg1(dst)) {
        if (PpDstUse(src, t))
            return 0;
    } else {
        if (dst->kind != 2 || (dst->operandFlags & 0x2100))
            return 0;
        tagSYM *dsym = (tagSYM *)dst->sym;
        unsigned idx = (unsigned)dst->field_14 >> 2;
        if (tls_0.defUses[idx].count == 0 && PpSsaMdCanDelete(t) &&
            dsym->kind == 4 && !(dsym->flags_9 & 2)) {
            *out = t->next;
            PpSsaTupRemove(t);
            return 1;
        }
        return 0;
    }

    DcccInfo *dccc = tls_0.field_dccc;
    tagSYM *dstReg = (tagSYM *)dst->reg;
    if (dccc->field_58 && dstReg->number == dccc->field_58->number)
        return 0;
    tagSYM *special = (tagSYM *)(tls_0.field_113f4 + 0x258);
    if ((dccc->field_e8 & 0x4000000) && dstReg == special)
        return 0;
    if ((dccc->field_e8 & 0x8000000) && dstReg == special)
        return 0;

    Tuple *srcPrev = src->prev;
    unsigned idx = (unsigned)dst->field_14 >> 2;
    unsigned short type = (unsigned short)src->type.bits & 0xfff;
    int flag = 0;
    int result = 0;

    if (t->opcode == 0x13b ||
        (t->opcode == 0x161 && OperandWithDef(src) && PpSsaSimpleHigh32BitsZero(src))) {
        flag = 1;
    } else {
        int e = 0;
        if (t->opcode == 0x13b)
            e = 1;
        else if (t->opcode == 0x161 && OperandWithDef(src) && PpSsaHigh32BitsZero(src, 0, &flag))
            e = 1;
        flag = e && !flag;
    }

    if (tls_0.defUses[idx].count != 0) {
        unsigned i = 0;
        for (;;) {
            void *sym = tls_0.defUses[idx].list[i].sym;
            Tuple *use = tls_0.defUses[idx].list[i].use;
            Tuple *name = *(Tuple **)sym;
            do {
                if ((unsigned short)(name->type.bits & 0xfff) > type) {
                    if (type != 4 || t->opcode != 0x161)
                        break;
                    if (use->opcode != 0x13b && !((unsigned)name->block & 0x80))
                        break;
                }
                if (((unsigned)name->block & 0x80) && flag == 0) {
                    if (!PpSsaCanReplaceByAnotherRegister(use, name))
                        break;
                } else if (!((unsigned)name->block & 0x80)) {
                    if (!PpSsaCanReplaceByAnotherRegister(use, name))
                        break;
                }
                Tuple *udst = use->dst;
                if (IsReg1(udst)) {
                    if (t->field_2c != use->field_2c)
                        break;
                } else if (t->opcode != 0x13b || tls_0.defUses[idx].count != 1 ||
                           t->field_2c != use->field_2c) {
                    break;
                }
                if (!PpCanPropagateForward(t->src, t, use))
                    break;
                name = *(Tuple **)sym;
                SsaRemoveAllUses(use);
                if (!((unsigned)name->block & 0x80)) {
                    if ((unsigned short)(name->type.bits & 0xfff) > type) {
                        use->opcode = MapOpcode(0x161);
                        Tuple::ChangeLeafType(use->src, g_103fa300);
                        Tuple *leaf = use->src;
                        tagSYM *r = (tagSYM *)leaf->reg;
                        leaf->reg = RegGetSubReg((tagSYM *)(tls_0.field_113f4 + r->root->number * 0x64), 0x20, 0);
                    }
                }
                for (Tuple *p = use->src; p;) {
                    Tuple *next = p->next;
                    unsigned char k = p->kind;
                    if ((Reg12Mask(k) || Reg56Mask(k)) &&
                        !(k == 1 && p->reg && ((tagSYM *)p->reg)->kind == 1 &&
                          (RegAttrib[((tagSYM *)p->reg)->number] & 4)) &&
                        p->prev == dst && p->prev != 0 && (((unsigned)p->block & 0x80) || p == name)) {
                        Tuple *r = Tuple::ReplaceSrc(use, t->src, p);
                        if (((r->type.bits ^ p->type.bits) & 0xfff) != 0)
                            SzoRetypeLeaf(r, p->type, 0);
                        r->field_14 &= ~3u;
                        r->set_ssa_DefNo(0);
                        r->prev = srcPrev;
                        result = 1;
                    }
                    p = next;
                }
                SsaAddAllUses(use);
            } while (0);
            if (tls_0.defUses[idx].list[i].sym == sym)
                ++i;
            if (i >= tls_0.defUses[idx].count)
                break;
        }
    }

    if (result)
        *out = t->next;
    if (tls_0.defUses[idx].count == 0) {
        *out = t->next;
        PpSsaTupRemove(t);
        return 1;
    }
    return result;
}

// The size is read again at every use.
static __forceinline unsigned FuncSize(ThreadState *state)
{
    __assume(state != 0);
    return state->field_eae0;
}

typedef tagPARAMCMP (*CmpTable)[];

// The table lives in this helper: its stack slot is then free for other values
// before the call, as in the original.
static __forceinline CmpTable Collect(tagFUNC *func, tagBLOCK *first, Tuple *t, unsigned short &size,
                                      unsigned short &total, unsigned &effects)
{
    CmpTable table;
    total = 0;
    InlCollectBlockCmpInfo(func, first, t, &table, &size, &total, &effects);
    return table;
}

// @ 0x10083710 forced 0,2,3,4,5,6,7,9,10,11,12,13,14,16,19,20,23,25,26,21,22,17,18,15,1/8,24; prio node last; reg scaled ecx; conv ?WvmComputeRegisterPressure@@YIEPAUtagFUNC@@P6IXPAUtagBLOCK@@PAVTuple@@E@ZEH@Z dead=2,3; reg t582 eax; reg t559 edx; order 8 16 < 15
void __fastcall InlCollectInfo(tagFUNC *func)
{
    unsigned effects = 0;
    tls_0.field_eba4 = 0;
    if (tls_0.pogoPhase == 1)
        PogoCgInlBenefit(func);
    else if (!SSGetEEAlwaysPartialInline(func->symbol))
        MscCheckNoReturn(func);

    tagSYMBOL *sym = func->symbol;
    if (!(sym->instantiationFlags & 0x40) || !tls_0.optimizing || !sym->node)
        return;
    if (!BottomUpInformation::IsReadDeterministic(sym) && !NoCodeGenPass.value)
        return;
    if (SSGetIsExpanding(sym))
        return;

    Tuple *t = Tuple::FindNext(func->flowGraph->first->firstTuple, 0x17);
    tls_0.field_eae0 = 0;
    for (Tuple *p = t->parameters; p; p = p->next)
        ((tagSYM *)p->sym)->root->flags &= ~1;

    FgFreeDomInfoGraph(func->flowGraph);
    FgNumberBlocksHelper(func->flowGraph, func->symbol, 1);
    FgFindDominatorsGraph(func->flowGraph);
    FgFindDominatedGraph(func->flowGraph);
    GrInitUnvisited((tagGRAPH *)func->flowGraph);

    unsigned short size;
    unsigned short total;
    CmpTable table = Collect(func, func->flowGraph->first, t, size, total, effects);

    InlNode *node = func->symbol->node;
    node->field_20 = table;
    node->field_bb = (int)FuncSize(&tls_0) > 0 ? (int)FuncSize(&tls_0) : 1;
    node->field_e9 = size;
    node->field_eb = total;
    node->flags = (node->flags & ~0x20) | (((effects == 0) << 5) & 0x20);
    node->flags = (node->flags & ~0x10) | (((func->field_c != 0) << 4) & 0x10);

    unsigned char loopSize = InlGetMaxLoopSize(func);
    unsigned scaled;
    if (loopSize && FuncSize(&tls_0))
        scaled = (unsigned char)(loopSize * 0xfe / FuncSize(&tls_0) + 1);
    else
        scaled = 0;
    unsigned long count = size; // read before the store below
    node->field_f0 = (unsigned char)scaled;
    InlFixRelativeCmpSize(table, count, FuncSize(&tls_0));
    unsigned short ed = node->field_ed;
    if (ed && FuncSize(&tls_0))
        ed = (unsigned short)(ed * 0xfffe / FuncSize(&tls_0) + 1);
    else
        ed = 0;
    node->field_ed = ed;

    if (tls_0.field_850->flags & 2) {
        node->field_f1 = WvmComputeRegisterPressure(func, 0, 0, 0);
        node->field_f2 = WvmComputeMaxLifeTimes(func);
        WvmCollectDirectSubstCandidates(func);
    }
    freemem(MP_8);
    FgFreeDomInfoGraph(func->flowGraph);
    LgFreeReachInfoGraph(func->flowGraph);
}
