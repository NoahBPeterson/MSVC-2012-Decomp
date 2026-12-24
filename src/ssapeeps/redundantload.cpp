// build: ltcg
// CleanSsaMdIsRedundantLoad: an SSA peephole that finds a load of a value the register already holds.
// The link sees the bodies of get_dst and get_src here (they leave ecx alone) and that Init does not read its last argument.

class Tuple;
struct tagBLOCK;

enum TyBaseType { TYBASE_0 = 0, TYBASE_2 = 2 };
enum TyFEAlign { TYFE_0 = 0 };
enum tagMEMPOOL { MEMPOOL_0 = 0 };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    union {
        struct { unsigned short type; unsigned short field_2; };   // 0x00: low 12 bits: size, bits 12-16: base type
        unsigned bits;
    };
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
};

struct tagSYM {
    char pad_0[8];
    unsigned char kind;                                 // 0x08
    unsigned char field_9;                              // 0x09
    unsigned char field_a;                              // 0x0a
    char pad_b;
    tagSYM *field_c;                                    // 0x0c
    union { int field_10; tagSYM *next; };              // 0x10
    char pad_14[0x20 - 0x14];
    unsigned field_20;                                  // 0x20
    int field_24;                                       // 0x24
    int field_28;                                       // 0x28
    char pad_2c[0x44 - 0x2c];
    unsigned char field_44;                             // 0x44
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e;                              // 0x0e
    unsigned char condition;                            // 0x0f
    TupleType type;                                     // 0x10
    unsigned field_14;                                  // 0x14
    union { Tuple *prev; unsigned field_18; };           // 0x18
    int field_1c;                                       // 0x1c
    unsigned field_20;                                  // 0x20
    union { void *field_24; tagSYM *inlineOp; tagSYM *sym; };  // 0x24
    union { tagSYM *reg; int field_28; };                // 0x28
    union { tagBLOCK *block; int field_2c; };            // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    Tuple *get_dst();
    Tuple *get_src();
    void set_ssa_DefNo(unsigned value);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *PrependSrc(Tuple *t, Tuple *src);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static void Free(Tuple *t);
};

struct SsaState {                                       // the thread's SSA state, which starts at offset 8 of its block
    char pad_0[0x11cbc];
    int inSsaPeeps;                                     // 0x11cbc: non-zero during the SSA peephole pass
    char pad_11cc0[0x11cc8 - 0x11cc0];
    Tuple **tuples;                                     // 0x11cc8: def number -> tuple
    unsigned sets[(0x123e0 - 0x11ccc) / 4];             // 0x11ccc: symbol number -> register set
    unsigned *members;                                   // 0x123e0
};
// The link of this file puts the first thread-local variable at 0xb0; the state starts 8 bytes into the thread's block.
extern __declspec(thread) char tls_b0[];

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

int __fastcall MscIsTupCopy(Tuple *t, int arg);
int __fastcall CleanSsaProveDef1Eq2(unsigned a, unsigned b, unsigned width, unsigned bits);
int __fastcall CleanSsaProveDef1EqLeaf(unsigned def, unsigned width, unsigned val, Tuple *leaf);
unsigned long __fastcall MapOpcode(unsigned long opcode);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);

static __forceinline tagSYM *RegOf(Tuple *t) { __assume(t != 0); return t->reg; }
static __forceinline Tuple *SrcOf(Tuple *t) { __assume(t != 0); return t->src; }
static __forceinline Tuple *NextOf(Tuple *t) { __assume(t != 0); return t->next; }
static __forceinline unsigned char KindOf(Tuple *t) { __assume(t != 0); return t->kind; }
static __forceinline unsigned short WidthOf(Tuple *t) { unsigned short w = t->type.type & 0xfff; __assume(t != 0); return w; }
static __forceinline bool IsRealReg(Tuple *t) { return KindOf(t) == 1 && t->reg && t->reg->kind == 1; }

// The barriers keep the calls whose result nobody uses.
__declspec(noinline) Tuple *Tuple::get_dst() { _ReadWriteBarrier(); return dst; }
__declspec(noinline) Tuple *Tuple::get_src() { _ReadWriteBarrier(); return src; }

// The alignment is not stored.
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign align)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}

// Another caller, so that the link does not turn the base type into a constant.
void OtherTypes(TupleType *type, unsigned short size)
{
    *type = TupleType(TYBASE_0, size, TYFE_0);
}

static __forceinline bool NoDef(unsigned def) { return def == -1 || def == 0; }

// Called at every use: the address then stays a lea and one pointer is kept, as in the original.
static __forceinline SsaState *State() { SsaState *state = (SsaState *)(tls_b0 - 0xa8); __assume(state != 0); return state; }
static __forceinline unsigned MemberOf(unsigned def) { unsigned member = State()->members[def]; __assume(def != 0); return member; }

// Whether one of the definitions first..last-1 proves that the two definitions hold the same value.
static __forceinline bool AnyProvesEqual(Tuple *t, unsigned *defs, int first, int last, unsigned defB, unsigned defA)
{
    for (int i = first; i < last; i++) {
        if (defs[i] == -1 || defs[i] == 0)
            continue;
        if (CleanSsaProveDef1Eq2(0xfff, WidthOf(t->dst), defB, defA))
            return true;
    }
    return false;
}

// Whether one of the first 15 definitions proves that the definition holds the value of the leaf.
static __forceinline bool AnyProvesLeaf(Tuple *t, unsigned *defs, unsigned def, Tuple *const &leaf)
{
    for (int i = 0; i < 15; i++) {
        unsigned d = defs[i];
        if (d == -1 || d == 0)
            continue;
        unsigned value = MemberOf(d);
        if (CleanSsaProveDef1EqLeaf(value, WidthOf(t->dst), def, leaf))
            return true;
    }
    return false;
}

// @ 0x1013f110 forced 0,1,2,3,4,5,6,71,72,40,41,53,67,68,42,43,44,45,46,47,48,49,50,51,52,54,55,56,57,58,59,60,61,62,63,64,65,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,24,25,26,27,39,28,29,30,31,32,33,34,35,36,37,38,23,66/69,70; reg _copy$1 ecx
int __fastcall CleanSsaMdIsRedundantLoad(Tuple *t, tagBLOCK *block, unsigned *defs)
{
    unsigned defA;

    switch (t->opcode) {
    case 0x13b:
        if (t->dst->kind == 1 && t->src->kind == 1) {
            unsigned a = State()->sets[t->dst->reg->field_c->field_20];
            unsigned b = State()->sets[t->src->reg->field_c->field_20];
            defA = defs[a];
            unsigned defB = defs[b];
            if (NoDef(defA) || NoDef(defB))
                return 0;
            if (!AnyProvesEqual(t, defs, 0, 15, defB, defA))
                return 0;
        } else if (KindOf(SrcOf(t)) == 7 && IsRealReg(t->dst)) {
            unsigned number = t->dst->reg->field_c->field_20;
            defA = defs[State()->sets[number]];
            if (NoDef(defA))
                return 0;
            if (!AnyProvesLeaf(t, defs, defA, t->src))
                return 0;
        } else {
            if (MscIsTupCopy(t, (int)t->dst) && t->get_dst()->kind == 1)
                t->get_src();
            return 0;
        }
        break;
    case 0x2b5: {
        if (!IsRealReg(t->src) || !IsRealReg(t->src->next))
            return 0;
        if (RegOf(t->src) != RegOf(NextOf(t->src)))
            return 0;
        unsigned number = RegOf(t->src)->field_c->field_20;
        defA = defs[State()->sets[number]];
        if (NoDef(defA))
            return 0;
        Tuple *zero = Tuple::MakeIntConst(TupleType(TYBASE_2, WidthOf(t->dst), TYFE_0), 0);
        if (!AnyProvesLeaf(t, defs, defA, zero)) {
            Tuple::Free(zero);
            return 0;
        }
        Tuple::Free(zero);
        break;
    }
    case 0x154: case 0x159: case 0x33e: case 0x342: {
        unsigned copy = MscIsTupCopy(t, (int)block);
        if (copy && t->dst->kind == 1 && t->src->kind == 1) {
            unsigned a = State()->sets[t->dst->reg->field_c->field_20];
            unsigned b = State()->sets[t->src->reg->field_c->field_20];
            defA = defs[a];
            unsigned defB = defs[b];
            if (NoDef(defA) || NoDef(defB))
                return 0;
            if (!AnyProvesEqual(t, defs, 16, 31, defB, defA))
                return 0;
        } else {
            // `copy != 0` would be known here, and the original tests it again.
            if (copy > 0 && t->get_dst()->kind == 1)
                t->get_src();
            return 0;
        }
        break;
    }
    default:
        return 0;
    }

    t->opcode = MapOpcode(0x53f);
    Tuple *source = Tuple::Copy(State()->tuples[defA], MEMPOOL_0);
    source->field_14 &= ~3u;
    source->set_ssa_DefNo(0);
    source->field_18 = (unsigned)State()->tuples[defA];
    SsaRemoveAllUses(t);
    Tuple::PrependSrc(t, source);
    SsaAddAllUses(t);
    return 1;
}
