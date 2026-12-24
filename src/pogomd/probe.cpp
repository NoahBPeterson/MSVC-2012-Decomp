// Machine-probe (PGO) support: turning the counts recorded by a profiled build into instructions.
// TupleType has a user-declared copy constructor, so a TupleType passed by value is built in a stack
// temporary (docs/codegen.md, CreateRestrictUserVarDef). This file declares its own Tuple: the shared one has no
// TupleType::GetIndex.
struct tagSYMBOL;
struct tagBLOCK;
struct tagREGION;
struct tagFUNC;
struct tagBV { int field_0; unsigned char field_4; };
class Tuple;

class TupleType {
public:
    unsigned bits;                              // bits 0..11: the size, bits 12..16: the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    int GetIndex() const;
};
template <class T> class TypeMap {              // one value for each type; TupleType::GetIndex gives the place
public:
    T values[64];
};
template <class T, class V> class AccessControlled {
public:
    T value;
};
class ValidateNoWorkerWrite;

struct tagSUBSYM {                              // what a symbol's field_4 points to
    char pad_0[0x20];
    unsigned flags;                             // +0x20
    char pad_24[0x34 - 0x24];
    unsigned char kind;                         // +0x34
};
#pragma pack(push, 1)
struct tagSYM {
    int field_0;
    tagSUBSYM *field_4;
    unsigned char storage;                      // +8
    char pad_9[0x37 - 9];
    Tuple *label;                               // +0x37: of a label, its tuple
    char pad_3b[0x64 - 0x3b];
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;                        // 1: an instruction
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagREGION *region;
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; unsigned short segment; unsigned char epilogueKind; };
    union { struct { int field_28; int field_2c; }; __int64 value; };   // value: of a constant
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;

    void set_region(tagREGION *);

    typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeDataAddr(unsigned long op, tagSYM *sym);
    static Tuple *MakeUserAddr(tagSYMBOL *sym);
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index,
                            unsigned scale, unsigned char align);
    static Tuple *MakeInstr(unsigned long op, TupleType type, InsertFn insert, Tuple *where);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src, InsertFn insert, Tuple *where);
    static Tuple *MakeBinary(unsigned long op, TupleType type, Tuple *dst, Tuple *src1, Tuple *src2, InsertFn insert,
                             Tuple *where);
    static Tuple *MakeCall(unsigned long op, TupleType type, Tuple *dst, Tuple *target, unsigned char,
                           InsertFn insert, Tuple *where);
    static Tuple *MakeRegSet(tagBV *);
    static Tuple *Copy(Tuple *, enum tagMEMPOOL);
    static Tuple *ChangeToReg(Tuple *, tagSYM *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *FindPrev(Tuple *, unsigned char kind);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindSrcRegInterf(Tuple *, tagSYM *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *where, Tuple *first, Tuple *last);
    static void Free(Tuple *);
};

struct tagFUNCBody { char pad[0x1c]; Tuple *first; };
struct tagFUNC { char pad[8]; struct { tagFUNCBody *body; } *field_8; };
enum tagMEMPOOL { MEMPOOL_DEFAULT };
struct tagPOGOVALUETEMPLATE { int size; };
struct tagPROBEINFO {
    int field_0;
    int kind;                                   // +4
    int field_8;
    int field_c;
    int count;                                  // +0x10
    unsigned char cc;
    unsigned char inverse;
    unsigned short flags;
    Tuple *operand;                             // +0x18
    int field_1c;
    __int64 first;
    __int64 second;
};
struct PATHPROBE {                              // what a path probe's tuple carries at +0x28
    char pad_0[0x1c];
    int isConst;
    unsigned id;
    unsigned value;
};
struct BranchCounts { char pad[0xd0]; __int64 value; };

enum POGOBRANCHTYPE { PogoBranchDefault, PogoBranchTaken, PogoBranchNotTaken, PogoBranchOther };
enum POGOBRANCHSTATUS { PogoBranchStatusDefault, PogoBranchStatusKnown, PogoBranchStatusUnknown };
enum POGO_VECTOR_ENUM { PogoVectorNone = 0, PogoVectorXmm = 1, PogoVectorYmm = 2, PogoVectorZmm = 3 };
enum POGOCALLPROBETYPES { PogoCallBefore, PogoCallAfter };

extern const unsigned long SymAddressOpcode[];
extern const unsigned long SymExtractOpcode[];
extern const unsigned char TupCCInverse[];
extern const TypeMap<unsigned long> LoAddOpcode;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoSafeMode;
extern const char *g_10021b5c[];                // the probe functions of the runtime library
extern TupleType g_103fa294;
extern TupleType g_103fa298;
extern TupleType g_103fa29c;
extern TupleType g_103fa2a0;
extern TupleType g_103fa2a8;

extern __declspec(thread) char tls_8[];         // the thread's state from offset 8 on
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) tagSYM *tls_107e8;
extern __declspec(thread) char *tls_113f4;
extern __declspec(thread) tagBV *tls_119dc;

tagPROBEINFO *__fastcall PogoSetBranchInfo(Tuple *t, POGOBRANCHTYPE type, unsigned count);
void __fastcall PogoSetBranchStatusDammit(tagPROBEINFO *, POGOBRANCHSTATUS);
int __fastcall PogoBranchInverted(Tuple *);
tagSYMBOL *__fastcall PogoEmitTemplateData(tagPOGOVALUETEMPLATE *);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
unsigned long __fastcall LoMOVorLEA(Tuple *);
void __fastcall LoFinalXorRegReg(Tuple *, int);
unsigned long __fastcall MapOpcode(unsigned long);
int __fastcall csize(tagFUNC *, Tuple *);
Tuple *__fastcall SzoRetypeLeaf(Tuple *, TupleType, int);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
tagSYMBOL *__fastcall libentry(const char *name, int, unsigned long);
void __fastcall PogoMdPassProbeCookie(Tuple *, Tuple *);
void __fastcall PogoMdLowerSimpleProbe(Tuple *, Tuple *);
void __fastcall PogoMdGenProbeCall(Tuple *, Tuple *, Tuple *, POGO_VECTOR_ENUM);

// An unconditional jump, or one whose opcode is outside the conditional ones.
static __forceinline bool IsPlainJump(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind != 0);                        // keeps the load apart from the compare
    return kind == 0x11 && t->field_3c == 0 && t->opcode != 0x54d
        && (t->opcode <= 0x5bb || t->opcode >= 0x71d || t->opcode == 0x627 || t->opcode == 0x63f
            || t->opcode == 0x6ae || t->opcode == 0x6af);
}

// @ 0x1021e570 exact
void __fastcall PogoMdProbeFinallyCall(Tuple *from, Tuple *to)
{
    to->field_28 = from->field_28;
    from->field_28 = 0;
}

// @ 0x1021e6c0 exact
int __fastcall PogoMdValueProfileOpcode(Tuple *t)
{
    unsigned op = t->opcode;
    return op >= 0x534 && op <= 0x536;
}

// @ 0x1021dee0 exact
int __fastcall PogoMdIntrinIsCall(unsigned short op)
{
    int opcode = op;
    return opcode == 0xd8 || opcode == 0xdb || opcode == 0x11e || opcode == 0x12b
        || (opcode > 0x150 && opcode <= 0x152);
}

// @ 0x1021d900 exact
void __fastcall PogoMdAddProbeInterf(tagFUNC *func)
{
    for (Tuple *t = func->field_8->body->first; t; t = t->next) {
        if (t->kind == 0x14 && t->opcode == 0x58f) {
            TupleType type = g_103fa2a0;
            Tuple::AppendDst(t, Tuple::MakePhysReg(0x161, type));
            TupleType type2 = g_103fa2a0;
            Tuple::AppendSrc(t, Tuple::MakePhysReg(0x161, type2));
        }
    }
}

// @ 0x1021db60 exact
void __fastcall PogoMdFunctionInit(tagFUNC *func)
{
    tagBV *bv = BvAllocPbv(MEMPOOL_DEFAULT);
    bv->field_4 = 0;
    tls_119dc = bv;
    SbvSetBit(bv, 0xc);
    SbvSetBit(tls_119dc, 0xb);
    SbvSetBit(tls_119dc, 0x161);
}

// @ 0x1021df50 forced shrinkwrap off
void __fastcall PogoMdLegalize(Tuple *t)
{
    if (t->kind != 0x11)
        return;
    __int64 value = 0;
    tagPROBEINFO *info = 0;
    if (t->field_3c == 0 && t->opcode != 0x54d) {
        if ((unsigned)t->opcode <= 0x5bb)
            return;
        if ((unsigned)t->opcode >= 0x71d)
            return;
        unsigned op = t->opcode;
        if (op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
            return;
    }
    if (t->field_28 != 0)
        return;
    info = PogoSetBranchInfo(t, (POGOBRANCHTYPE)3, 0);
    if (tls_1073c != 2)
        return;
    Tuple *prev = Tuple::FindPrev(t, 0x19);
    info->first = 0;
    if (prev)
        value = ((BranchCounts *)prev->field_28)->value;
    info->flags |= 0x10;
    info->second = value;
}

// @ 0x1021e450 exact
void __fastcall PogoMdMergeBranches(Tuple *a, Tuple *b, int flag)
{
    struct Counts { char pad[0x20]; __int64 first, second; };
    Counts *da = (Counts *)a->field_28, *db = (Counts *)b->field_28;
    if (flag) {
        da->first = db->first;
        da->second += db->second;
    } else {
        da->first += db->first;
        da->second = db->second;
    }
}

// @ 0x1021e640 exact
int __fastcall PogoMdShouldOptimizeValueProbe(Tuple *t, __int64 count)
{
    __int64 n = count * 100 / 100000000;
    return n > 50;
}

// @ 0x1021e680 exact
int __fastcall PogoMdTupIsProbe(Tuple *t)
{
    if (tls_1073c != 1 || !(t->flags & 1))
        return 0;
    return Tuple::FindSrcRegInterf(t, (tagSYM *)(tls_113f4 + 0x514)) != 0;
}

// @ 0x1021d960 exact
Tuple *__fastcall PogoMdCallProbeLoc(Tuple *before, Tuple *after, POGOCALLPROBETYPES kind)
{
    switch (kind) {
    case PogoCallBefore:
        return after;
    case PogoCallAfter:
        return before;
    default:
        __assume(0);
    }
}

// @ 0x1021df20 exact
int __fastcall PogoMdIsXmmCmpEq(Tuple *t)
{
    Tuple *operand = ((Tuple *)t->src->next->field_24)->prev;
    if ((operand->type.bits & 0x1f000) == 0x5000) {
        unsigned char cc = t->condition & 0x1f;
        if (cc == 1 || cc == 2)
            return 1;
    }
    return 0;
}

// @ 0x1021d990 exact
Tuple *__fastcall PogoMdFallThroughProbeLoc(Tuple *t)
{
    Tuple *next = t->next;
    if (next->kind == 0x19) {
        do
            next = ((tagFUNCBody *)next->field_28)->first->next;
        while (next->kind == 0x19);
        if (next->kind != 0x1a) {
            if (!(next->flags & 1))
                next = Tuple::FindNextInstr(next);
            for (; next; next = Tuple::FindNextInstr(next)) {
                if (next->kind == 0x14 && next->opcode == 0x58f)
                    break;
                if (!Tuple::FindSrcRegInterf(next, (tagSYM *)(tls_113f4 + 0x161 * sizeof(tagSYM))))
                    break;
                t = next;
            }
        }
    }
    return t;
}

// @ 0x1021da10 forced copyprop L7#2 off; reg t393 eax
void __fastcall PogoMdFixFalseEpilogues(tagFUNC *func)
{
    char *state = tls_8;
    __assume(state != 0);                       // keeps the address in a register of its own
    int current = 0;
    if (*(int *)(state + 0x107f4) == 0)
        return;
    int segment = current;
    for (Tuple *t = func->field_8->body->first; t; t = t->next) {
        if (t->kind == 0x1a)
            t->segment = segment;
        else if (t->kind == 0x16 && t->opcode == 0x59f)
            ++segment;
    }
    for (Tuple *t = func->field_8->body->first; t; t = t->next) {
        if (t->kind == 0x16 && t->opcode == 0x59f)
            ++current;
        if (t->kind != 0xe)
            continue;
        Tuple *jump = t;
        do
            jump = Tuple::FindNextInstr(jump);
        while (jump && !(jump->opcode > 0 && jump->opcode < 0x4f5));
        if (jump && IsPlainJump(jump) && jump->opcode == 0x103) {
            Tuple *label = jump->src->sym->label;
            if (label && label->segment != current) {
                Tuple *mark = Tuple::MakeInstr(0x16a, g_103fa2a8, Tuple::InsertAfter, t);
                mark->epilogueKind = 1;
                mark->set_region(mark->prev->region);
                mark->field_2c = mark->prev->field_2c;
            }
        }
    }
}

// @ 0x1021dbb0 forced 0,2,1,3; frame align pad
Tuple *__fastcall PogoMdGenAddReg(Tuple *a, Tuple *b, Tuple *c,
                                  void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where)
{
    Tuple *add;
    if (((tagPROBEINFO *)b->field_28)->field_c == ((tagPROBEINFO *)a->field_28)->field_c)
        add = Tuple::MakeBinary(LoAddOpcode.values[a->type.GetIndex()], a->type, a, b, c, Tuple::InsertBefore, where);
    else
        add = Tuple::MakeBinary(LoAddOpcode.values[a->type.GetIndex()], a->type, a, c, b, Tuple::InsertBefore, where);
    Tuple::AppendDst(add, Tuple::MakePhysReg(0x161, g_103fa2a0));
    return add;
}

// `insert` is not read: the one caller passes InsertBefore, and the whole-program link put the function in its place.
// @ 0x1021dc20 forced frame align pad
Tuple *__fastcall PogoMdGenLEA(Tuple *a, tagSYM *sym,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where)
{
    Tuple *address = Tuple::MakeDataAddr(SymAddressOpcode[sym->storage], sym);
    char *state = tls_8;
    __assume(state != 0);                       // keeps the address in a register of its own
    return Tuple::MakeUnary(LoMOVorLEA(address), *(TupleType *)(state + 0xdc98), a, address, Tuple::InsertBefore, where);
}

// @ 0x1021dc80 exact
void __fastcall PogoMdGenProbeCall(Tuple *t, Tuple *cookie, Tuple *args, POGO_VECTOR_ENUM v)
{
    const char *name = g_10021b5c[v];
    Tuple *target;
    if (!name) {
        char *state = tls_8;
        __assume(state != 0);                   // keeps the address in a register of its own
        unsigned short size = (unsigned short)((TupleType *)(state + 0xdc98))->bits & 0xfff;
        int offset = size * v;
        target = Tuple::MakeSym(0x4fd, g_103fa294,
                                SymMakeEquiv(SymMakeUserVar(libentry("__PogoRuntimeVector", 0, 0)), g_103fa294, 0, offset));
    } else {
        target = Tuple::MakeUserAddr(libentry(name, 0, 0));
    }
    Tuple *call = Tuple::MakeCall(0x18, g_103fa294, 0, target, 0, Tuple::InsertAfter, t);
    if (cookie)
        PogoMdPassProbeCookie(cookie, call);
    if (args)
        Tuple::InsertListAfter(t, args, 0);
    if (v >= 3 && v <= 5) {
        Tuple::AppendDst(call, Tuple::MakePhysReg(0xd, g_103fa294));
        if (v != 3)
            Tuple::AppendSrc(call, Tuple::MakePhysReg(0xd, g_103fa294));
    }
    Tuple::AppendDst(call, Tuple::MakeRegSet(tls_119dc));
}

// @ 0x1021ddc0 forced conv ?csize@@YIHPAUtagFUNC@@PAVTuple@@@Z dead=0; frame align pad
void __fastcall PogoMdInlinePathProbeThunk(tagFUNC *func, Tuple *t)
{
    PATHPROBE *probe = (PATHPROBE *)t->field_28;
    Tuple *leaf;
    if (probe->isConst)
        leaf = Tuple::MakeIntConst(g_103fa298, probe->value);
    else
        leaf = Tuple::MakeSym(SymExtractOpcode[tls_107e8->storage], g_103fa298, tls_107e8);
    Tuple *reg = Tuple::MakePhysReg(0xc, g_103fa294);
    csize(func, Tuple::MakeUnary(LoMOVorLEA(leaf), g_103fa29c, reg, leaf, Tuple::InsertBefore, t));
    leaf = Tuple::MakeIntConst(g_103fa298, ((PATHPROBE *)t->field_28)->id);
    reg = Tuple::MakePhysReg(0xb, g_103fa294);
    SzoRetypeLeaf(reg, g_103fa298, 0);
    csize(func, Tuple::MakeUnary(LoMOVorLEA(leaf), g_103fa298, reg, leaf, Tuple::InsertBefore, t));
}

// @ 0x1021e000 forced frame align on
void __fastcall PogoMdLowerMultiProbe(Tuple *t, Tuple *instr, unsigned n)
{
    Tuple::MakeUnary(LoMOVorLEA(t), g_103fa294, t, Tuple::MakeIntConst(g_103fa294, n * 8), Tuple::InsertAfter, instr);
}

// @ 0x1021e050 forced frame align on
void __fastcall PogoMdLowerPathProbe(tagFUNC *func, Tuple *t)
{
    PATHPROBE *probe = (PATHPROBE *)t->field_28;
    Tuple *leaf;
    if (probe->isConst)
        leaf = Tuple::MakeIntConst(g_103fa294, probe->value);
    else
        leaf = Tuple::MakeSym(SymExtractOpcode[tls_107e8->storage], g_103fa294, tls_107e8);
    Tuple *reg = Tuple::MakePhysReg(0xc, g_103fa294);
    Tuple::MakeUnary(LoMOVorLEA(leaf), g_103fa294, reg, leaf, Tuple::InsertBefore, t);
    leaf = Tuple::MakeIntConst(g_103fa294, ((PATHPROBE *)t->field_28)->id);
    reg = Tuple::MakePhysReg(0xb, g_103fa294);
    Tuple::MakeUnary(LoMOVorLEA(leaf), g_103fa294, reg, leaf, Tuple::InsertBefore, t);
}

// @ 0x1021e160 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,20,17,18,19,21; frame align on
void __fastcall PogoMdLowerProbe(Tuple *t, Tuple *args, tagPOGOVALUETEMPLATE *templ, POGO_VECTOR_ENUM v)
{
    tagPROBEINFO *info = (tagPROBEINFO *)t->field_28;
    Tuple *cookie;
    if (info->kind != 0xd && info->kind != 0xe) {
        unsigned size = info->count;
        if (v >= 0x15 && v <= 0x17)
            v = (POGO_VECTOR_ENUM)(v - 0x12);
        if (v != 3)
            size *= 8;
        if (templ) {
            templ->size = size;
            cookie = Tuple::MakeDataAddr(0x4fd, SymMakeUserVar(PogoEmitTemplateData(templ)));
        } else if (v == 3) {
            cookie = 0;
        } else {
            cookie = Tuple::MakeIntConst(g_103fa294, size);
        }
    } else {
        cookie = info->operand;
    }
    Tuple *next = t->next;
    if ((unsigned)v <= 2)
        PogoMdLowerSimpleProbe(t, cookie);
    else
        PogoMdGenProbeCall(t, cookie, args, v);
    tagREGION *region = t->region;
    if (region) {
        for (Tuple *p = t->next;; p = p->next) {
            if (p == next->prev->next)
                break;
            if ((1 << p->kind) & 0xaffff000)
                p->set_region(region);
        }
    }
}

static __forceinline long ToOffset(__int64 value)
{
    __assume(value == (long)value);             // an offset fits
    return (long)value;
}

// @ 0x1021e240 forced reg s416 esi; reg t338 edx; frame align pad
void __fastcall PogoMdLowerSimpleProbe(Tuple *t, Tuple *counter)
{
    int lock = FPogoSafeMode.value ? 0x2c : 0;  // the locked form of the increment
    if (counter->kind == 7) {
        Tuple *mem = Tuple::MakeIndir(0x4fe, g_103fa294, 0, ToOffset(counter->value), Tuple::MakePhysReg(0xd, g_103fa294), 0, 6, 0xff);
        Tuple::MakeUnary(lock + 0xf7, g_103fa294, mem, mem, Tuple::InsertAfter, t);
        Tuple::Free(counter);
    } else {
        Tuple *mem = Tuple::MakeIndir(0x4ff, g_103fa294, 0, 0, Tuple::MakePhysReg(0xd, g_103fa294),
                                      Tuple::Copy(counter, MEMPOOL_DEFAULT), 6, 0xff);
        char *state = tls_8;
        __assume(state != 0);                   // keeps the address in a register of its own
        Tuple::ChangeToReg(mem->dst, *(tagSYM **)(state + 0x113ec) + 0xc);
        Tuple::MakeUnary(lock + 0xf7, g_103fa294, mem, mem, Tuple::InsertAfter, t);
        Tuple::MakeUnary(LoMOVorLEA(counter), counter->type, mem->dst, counter, Tuple::InsertAfter, t);
    }
}

// @ 0x1021e380 forced frame align pad; reg _move$1 esi
Tuple *__fastcall PogoMdLowerValueProbe(Tuple *a, Tuple *t, POGO_VECTOR_ENUM v)
{
    Tuple *value = t->src;
    Tuple *move;
    if (value->kind == 1 && (unsigned short)(value->type.bits & 0xfff) != 8) {
        unsigned long op = 0x15c + ((value->type.bits & 0x1f000) != 0x1000 ? 5 : 0);
        move = Tuple::MakeUnary(op, g_103fa294, Tuple::MakePhysReg(0xb, g_103fa294), value, 0, 0);
    } else {
        move = Tuple::MakeUnary(LoMOVorLEA(value), g_103fa294, Tuple::MakePhysReg(0xb, g_103fa294), value, 0, 0);
        if (value->kind == 7 && (unsigned short)(value->type.bits & 0xfff) != 8)
            move->src->type = g_103fa294;
    }
    return move;
}

// @ 0x1021e4a0 exact
void __fastcall PogoMdPassProbeCookie(Tuple *cookie, Tuple *call)
{
    Tuple *move = Tuple::MakeUnary(LoMOVorLEA(cookie), g_103fa294, Tuple::MakePhysReg(0xc, g_103fa294), cookie,
                                   Tuple::InsertBefore, call);
    Tuple::AppendSrc(call, move->dst);
    Tuple::AppendSrc(call, Tuple::MakePhysReg(0xb, g_103fa294));
    if (move->opcode != 0x13b)
        return;
    if (cookie->kind == 7 && cookie->value == 0) {
        LoFinalXorRegReg(move, 1);
        return;
    }
    if (((1 << cookie->kind) & 0x18) != 0) {
        if (cookie->kind == 3) {
            tagSUBSYM *sub = cookie->sym->field_4;
            if (sub && sub->kind == 1 && (sub->flags & 0x1000))
                return;
        }
        move->opcode = MapOpcode(0x114);
    }
}

// @ 0x1021e580 forced frame align pad
void __fastcall PogoMdProbeFloatCmp(Tuple *t, Tuple *other)
{
    tagPROBEINFO *from = (tagPROBEINFO *)other->field_28;
    tagPROBEINFO *info = PogoSetBranchInfo(t, PogoBranchOther, from->field_8);
    char *state = tls_8;
    __assume(state != 0);                       // keeps the address in a register of its own
    if (*(int *)(state + 0x10734) == 2) {
        info->first = 0;
        info->second = from->second + from->first;
        info->flags |= 0x10;
    }
    if (PogoBranchInverted(other))
        info->inverse = TupCCInverse[info->inverse];
    unsigned char cc = (from->cc + 0x2d) * 2;
    info->cc = cc;
    Tuple *target = t->src->sym->label;
    __assume(target != 0);                      // keeps the load apart from the compare
    if (target != other->src->sym->label)
        ++cc;
    info->cc = cc;
    info->flags |= 0x20;
    from->flags |= 0x20;
    PogoSetBranchStatusDammit(info, PogoBranchStatusDefault);
}
