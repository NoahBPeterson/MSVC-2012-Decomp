// build: ltcg
// VNF_TransformToTuple: turns a loop that the vectoriser kept in its own form back into tuples: the step of the
// induction variable, the test and branch at the bottom, the three lists of the loop's tuples in their place, and the
// zero-trip test in front.
#include <map>
#include <utility>

struct tagFUNC;
struct tagSYMBOL;
struct tagPROBEINFO;
struct tagSYM;
struct tagBLOCK;
struct LoopRecord;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition : 5;        // 0xf
    unsigned char field_f_20 : 1;
    unsigned char field_f_40 : 2;
    TupleType type;                     // 0x10
    unsigned ssaBits;                   // 0x14: the definition number, above two flags
    union { Tuple *prev; Tuple *ud_link; };
    unsigned operandFlags;              // 0x1c
    int field_20;
    tagSYM *sym;                        // 0x24
    union {
        __int64 value;                  // 0x28: a constant's
        tagPROBEINFO *probe;            // a branch's
        tagBLOCK *block;                // a block's or a label's
    };
    Tuple *src;                         // 0x30
    Tuple *dst;
    int field_38;
    LoopRecord *loopInfo;               // 0x3c: a loop tuple's

    __declspec(dllexport) void set_ssa_DefNo(unsigned value);
    void set_wasZeroTripTested(unsigned char value);
    static Tuple *Copy(Tuple *t, enum tagMEMPOOL pool);
    static Tuple *FindNextOpcode(Tuple *t, unsigned long opcode);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static Tuple *MakeBinary(unsigned long op, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Insert insert, Tuple *where);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *a, Insert insert, Tuple *where);
    static Tuple *MakeBranch(unsigned long op, unsigned char condition, Tuple *label, Tuple *src, Tuple *setter,
                             Insert insert, Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertListBefore(Tuple *where, Tuple *first, Tuple *last);
    static void InsertListAfter(Tuple *where, Tuple *first, Tuple *last);
    static Tuple *UnlinkDst(Tuple *t, Tuple *dst);
    static void Unlink(Tuple *t);
    static void Free(Tuple *t);
    static tagBLOCK *FindBlock(Tuple *t);
    static Tuple *ChangeToReg(Tuple *t, tagSYM *reg);
    static Tuple *ChangeToSym(Tuple *t);
    static void ChangeSDSUtoSDMU(Tuple *t);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *replacement);
};

enum tagMEMPOOL { POOL_0 };

struct tagSYMBOL {
    char field_0[0x10];
    tagSYM *syms;                       // 0x10
};

struct tagSYM {
    char field_0[0xc];
    tagSYMBOL *symbol;
    char field_10[8];
    Tuple *definition;                  // 0x18
};

struct tagBLOCK {
    char field_0[0x20];
    Tuple *last;
};

typedef std::map<std::pair<unsigned long, __int64>, Tuple *> ValueMap;

// The loop record reached from the loop tuple's field_3c.
struct LoopRecord {
    Tuple *lower;                       // 0x0
    Tuple *upper;
    char field_8[0x14];
    Tuple *stride;                      // 0x1c
    Tuple *iv;
    Tuple *bodyFirst;                   // 0x24
    Tuple *headFirst;                   // 0x28
    Tuple *tailFirst;                   // 0x2c
    char field_30[8];
    unsigned char needsZeroTripTest;    // 0x38
    unsigned char condition;
    unsigned char field_3a;
    char field_3b;
    TupleType compareType;              // 0x3c
    TupleType operandType;              // 0x40
    unsigned char hasOwnBounds;         // 0x44
    char field_45[0xf];
    Tuple *bodyLast;                    // 0x54
    Tuple *headLast;                    // 0x58
    Tuple *tailLast;                    // 0x5c
    char field_60[0xc];
    Tuple *inner;                       // 0x6c
    char field_70[4];
    Tuple *stepTags;                    // 0x74: where the debug tags of the new tuples come from
    Tuple *startTags;
    Tuple *testTags;                    // 0x7c
    Tuple *field_80;
    Tuple *field_84;
    Tuple *field_88;
    Tuple *field_8c;
    Tuple *field_90;
    Tuple *field_94;
    Tuple *field_98;
    Tuple *stepPlace;                   // 0x9c
    char field_a0[0x11];
    unsigned char canUnroll;            // 0xb1
    char field_b2[0xa];
    tagPROBEINFO *probe;                // 0xbc
    char field_c0[0x1c];
    ValueMap *values;                   // 0xdc
};

// The uses of an SSA definition.
struct SsaUse {
    Tuple **leaf;
    Tuple *instr;
};

struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    SsaUse *list;
};

// The compiler's thread-local state. The link of this file places its variables in the order of their names, and the $
// puts this one first, at offset 0, so that the offsets of its members are the original's.
struct ThreadState {
    char field_0[8];
    struct {
        char field_0[0x10734];
        int profileMode;
    } state;                            // 0x8
    char field_10740[0x114cc - 0x10740];
    SsaDefUses *defUses;                // 0x114cc
};
extern __declspec(thread) ThreadState $_tls_0;
extern TupleType g_103f9830;            // the type of a condition

Tuple *__fastcall VNF_UnrollLoop(tagFUNC *func, Tuple *t);
Tuple *__fastcall VNF_ConvertSrc(Tuple *t, TupleType type, Tuple *where);
bool __fastcall VNF_IsStrideNegative(Tuple *t);
void __fastcall VNF_CopyDebugTagsAndRegion(Tuple *t, Tuple *from);
void __fastcall VNF_InsertZeroTripTest(Tuple *loop, Tuple *end, Tuple *a, Tuple *b, Tuple *flag, Tuple *where);
Tuple *__fastcall SduReplicatePureTree(tagSYM *sym, Tuple **first, Tuple **last);
void __fastcall SduRemoveTree(Tuple *t);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);
tagSYMBOL *__fastcall newlabel();

// Bodies of two callees, for the link has to see that they leave ecx alone: the original uses it again after the calls.
__declspec(noinline) void Tuple::InsertListBefore(Tuple *where, Tuple *first, Tuple *)
{
    Tuple *last = first;
    Tuple *next;
    do {
        next = last->next;
        if (next)
            last = next;
    } while (next);
    Tuple *before = where->prev;
    last->next = where;
    where->prev = last;
    first->prev = before;
    before->next = first;
}

__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value) { ssaBits = (ssaBits & 3) | (value << 2); }

// The original loads these fields again after each test of them, which the __assume gives.
static __forceinline Tuple *DefinitionOf(tagSYM *sym) { __assume(sym != 0); return sym->definition; }
static __forceinline Tuple *UpperOf(LoopRecord *r) { __assume(r != 0); return r->field_84; }
static __forceinline Tuple *ZeroTripUpperOf(LoopRecord *r) { __assume(r != 0); return r->field_88; }
static __forceinline ValueMap *ValuesOf(LoopRecord *r) { __assume(r != 0); return r->values; }
static __forceinline SsaUse *UsesOf(unsigned defNo) { __assume($_tls_0.defUses != 0); return $_tls_0.defUses[defNo].list; }


static __forceinline void SetDefinition(tagSYM *sym, Tuple *def)
{
    if (sym->symbol->syms)
        SymSetSyDef(sym, def);
    else
        sym->definition = def;
}

static __forceinline TupleType OperandTypeOf(LoopRecord *r) { __assume(r != 0); return r->operandType; }

// @ 0x10163d80 open 93% regalloc: whole body. The original does not rotate the loop over the values (one call of operator!=, in the head); this build does. A forced profile (counts with bi@29.0=0:0:0) keeps the loop but c2 then leaves the members of std::map out of line. With operator!= kept a call and the unread argument of VNF_UnrollLoop dropped, registers and stack slots are what else differs
Tuple *__fastcall VNF_TransformToTuple(tagFUNC *func, Tuple *t)
{
    // Each value that was computed once in front of the loop is computed again at its uses.
    if (!t->loopInfo->canUnroll && ValuesOf(t->loopInfo)) {
        for (ValueMap::value_type &entry : *t->loopInfo->values) {
            Tuple *dst = entry.second->ud_link;
            Tuple *def = dst->ud_link;
            SetDefinition(dst->sym, def);
            Tuple::ChangeToReg(dst, dst->sym);
            unsigned defNo = dst->ssaBits >> 2;
            for (unsigned i = 0; i < $_tls_0.defUses[defNo].count; ) {
                Tuple **leaf = UsesOf(defNo)[i].leaf;
                Tuple *instr = UsesOf(defNo)[i].instr;
                Tuple *first;
                Tuple *last;
                SduReplicatePureTree(dst->sym, &first, &last);
                Tuple::InsertListBefore(instr, first, last);
                SsaRemoveAllUses(instr);
                Tuple *use = Tuple::ReplaceSrc(instr, *leaf, last->dst);
                use->set_ssa_DefNo(0);
                use->ssaBits &= ~3;
                use->ud_link = 0;
                SsaAddAllUses(instr);
                if (UsesOf(defNo)[i].leaf == leaf)
                    i++;
            }
            SduRemoveTree(def);
        }
    }

    VNF_UnrollLoop(func, t);
    Tuple *end = Tuple::FindNextOpcode(t, 0x591);
    Tuple *stride = t->loopInfo->stride;
    Tuple *iv = t->loopInfo->iv;
    Tuple *lower;
    Tuple *upper;
    Tuple *zeroTripUpper = 0;
    Tuple *zeroTripFlag = 0;
    Tuple *start = 0;
    Tuple *where;
    Tuple *sum;
    Tuple *flag;
    if (t->dst)
        start = Tuple::Copy(t->dst, POOL_0);
    if (!t->loopInfo->hasOwnBounds) {
        lower = t->loopInfo->field_80;
        upper = UpperOf(t->loopInfo) ? Tuple::Copy(UpperOf(t->loopInfo), POOL_0) : t->loopInfo->upper;
        if (t->loopInfo->needsZeroTripTest) {
            if (ZeroTripUpperOf(t->loopInfo))
                zeroTripUpper = Tuple::Copy(ZeroTripUpperOf(t->loopInfo), POOL_0);
            zeroTripFlag = Tuple::Copy(t->loopInfo->field_90, POOL_0);
        }
        where = t->loopInfo->stepPlace;
        if (!where)
            where = t->loopInfo->bodyLast->prev;
        sum = Tuple::Copy(t->loopInfo->field_94, POOL_0);
        flag = Tuple::Copy(t->loopInfo->field_98, POOL_0);
        if (!start)
            start = Tuple::Copy(t->loopInfo->field_8c, POOL_0);
    } else {
        int mask = (1 << t->loopInfo->lower->kind) & 6;     // a register or a symbol
        if (mask && DefinitionOf(t->loopInfo->lower->sym)) {
            Tuple::ChangeSDSUtoSDMU(DefinitionOf(t->loopInfo->lower->sym));
            Tuple::ChangeToSym(t->loopInfo->lower);
        }
        Tuple *from = Tuple::Copy(t->loopInfo->lower, POOL_0);
        from->type = iv->type;
        Tuple *init = Tuple::MakeUnary(0x510, iv->type, Tuple::Copy(iv, POOL_0), from, Tuple::InsertBefore, t);
        VNF_CopyDebugTagsAndRegion(init, t->loopInfo->startTags);
        lower = init->dst;
        upper = t->loopInfo->upper;
        if (t->loopInfo->needsZeroTripTest) {
            zeroTripUpper = Tuple::Copy(upper, POOL_0);
            mask = (1 << zeroTripUpper->kind) & 6;
            if (mask && DefinitionOf(zeroTripUpper->sym)) {
                Tuple::ChangeSDSUtoSDMU(DefinitionOf(zeroTripUpper->sym));
                Tuple::ChangeToSym(zeroTripUpper);
                Tuple::ChangeToSym(t->loopInfo->upper);
            }
            zeroTripFlag = Tuple::MakeTmpReg(g_103f9830);
        }
        where = t->loopInfo->bodyLast->prev;
        sum = Tuple::MakeTmpReg(stride->type);
        flag = Tuple::MakeTmpReg(g_103f9830);
        if (!start)
            start = Tuple::Copy(iv, POOL_0);
    }

    // The step.
    where = where->next;
    Tuple *old = VNF_ConvertSrc(Tuple::Copy(iv, POOL_0), stride->type, where);
    Tuple *step;
    unsigned long op;
    if (stride->kind == 7 && VNF_IsStrideNegative(stride)) {
        step = Tuple::MakeIntConst(stride->type, -stride->value);
        op = 0x52d;
    } else {
        step = Tuple::Copy(stride, POOL_0);
        op = 0x52c;
    }
    step = VNF_ConvertSrc(step, stride->type, where);
    Tuple *increment = Tuple::MakeBinary(op, stride->type, sum, old, step, Tuple::InsertBefore, where);
    sum->sym->definition = increment;
    VNF_CopyDebugTagsAndRegion(increment, t->loopInfo->stepTags);
    if (t->dst)
        Tuple::UnlinkDst(t, t->dst);
    Tuple *value = Tuple::Copy(increment->dst, POOL_0);
    value->type = start->type;
    Tuple *assign = Tuple::MakeUnary(0x510, start->type, start, value, Tuple::InsertAfter, increment);
    VNF_CopyDebugTagsAndRegion(assign, t->loopInfo->stepTags);
    assign->src->operandFlags |= 0x4000;

    // The test and the branch back.
    Tuple *last = t->loopInfo->bodyLast;
    Tuple *label = t->loopInfo->bodyFirst->next;
    if (label->kind != 0x1a) {
        label = Tuple::MakeLabel(newlabel());
        label->block = t->loopInfo->bodyFirst->block;
        Tuple::InsertAfter(t->loopInfo->bodyFirst, label);
    }
    Tuple *a = VNF_ConvertSrc(Tuple::Copy(start, POOL_0), OperandTypeOf(t->loopInfo), last);
    Tuple *b = VNF_ConvertSrc(Tuple::Copy(upper, POOL_0), OperandTypeOf(t->loopInfo), last);
    Tuple *compare = Tuple::MakeBinary(0x53d, t->loopInfo->compareType, flag, a, b, Tuple::InsertBefore, last);
    flag->sym->definition = compare;
    VNF_CopyDebugTagsAndRegion(compare, t->loopInfo->testTags);
    Tuple *branch = Tuple::MakeBranch(0x546, t->loopInfo->condition, label, compare->dst, compare, Tuple::InsertBefore,
                                      last);
    VNF_CopyDebugTagsAndRegion(branch, t->loopInfo->testTags);
    auto *state = &$_tls_0.state;
    __assume(state != 0);
    if (state->profileMode == 2)
        branch->probe = t->loopInfo->probe;
    branch->src->next->operandFlags |= 0x4000;
    branch->set_wasZeroTripTested(t->loopInfo->needsZeroTripTest);
    branch->field_f_20 = t->loopInfo->field_3a;

    // The lists of the loop go where the loop tuple stands.
    Tuple *before = t->prev;
    LoopRecord *info = t->loopInfo;
    tagBLOCK *bodyBlock = Tuple::FindBlock(info->bodyLast->prev);
    tagBLOCK *headBlock = Tuple::FindBlock(info->headLast->prev);
    tagBLOCK *tailBlock = Tuple::FindBlock(info->tailLast->prev);
    Tuple::Unlink(info->bodyLast);
    Tuple::Free(t->loopInfo->bodyLast);
    Tuple::Unlink(t->loopInfo->headLast);
    Tuple::Free(t->loopInfo->headLast);
    Tuple::Unlink(t->loopInfo->tailLast);
    Tuple::Free(t->loopInfo->tailLast);
    Tuple::InsertListAfter(t, t->loopInfo->tailFirst, 0);
    Tuple::InsertListAfter(t, t->loopInfo->bodyFirst, 0);
    Tuple::InsertListAfter(t, t->loopInfo->headFirst, 0);
    Tuple::Unlink(t);
    Tuple::FindBlock(before)->last = t->loopInfo->headFirst;
    bodyBlock->last = t->loopInfo->tailFirst;
    headBlock->last = t->loopInfo->bodyFirst;
    tailBlock->last = end;
    if (t->loopInfo->needsZeroTripTest)
        VNF_InsertZeroTripTest(t, end, lower, zeroTripUpper, zeroTripFlag, before->next);
    Tuple *inner = t->loopInfo->inner;
    Tuple::Free(t);
    return inner;
}
