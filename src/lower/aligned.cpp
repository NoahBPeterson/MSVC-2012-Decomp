// Lowering: aligned loads and stores.
class Tuple;
enum tagMEMPOOL { MP_HEAP = 0 };
enum TyBaseType { TY_UINT = 2 };
enum TyFEAlign { ALIGN_DEFAULT = 0 };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    unsigned bits;                                          // bits 0..11: size, 12..16: base type
    __forceinline TupleType() {}
    __forceinline TupleType(TyBaseType base, unsigned short size) { Init(base, size, ALIGN_DEFAULT); }
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType &operator=(const TupleType &other) { bits = other.bits; return *this; }
    __forceinline unsigned BaseType() const { return bits >> 12 & 0x1f; }
    __forceinline bool IsBase(unsigned base) const { return (bits & 0x1f000) == base << 12; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    __forceinline unsigned Bytes() const { return bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

struct tagSYM { char pad_0[0x64]; };                        // one entry of the register table
typedef void (__fastcall *Insert)(Tuple *, Tuple *);

class Tuple {
public:
    int vtable;
    Tuple *next;                                            // 0x04
    unsigned long opcode;                                   // 0x08
    unsigned char kind, flags, field_e, condition;          // 0x0c
    TupleType type;                                         // 0x10
    int field_14;
    Tuple *prev;                                            // 0x18
    unsigned operandFlags;                                  // 0x1c
    unsigned short line, field_22;                          // 0x20
    tagSYM *sym;                                            // 0x24
    int field_28;
    Tuple *parameters;                                      // 0x2c
    Tuple *src;                                             // 0x30
    Tuple *dst;                                             // 0x34
    int offset;                                             // 0x38: of an address

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *ChangeToReg(Tuple *t, tagSYM *reg);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *MakeInstrNoSrc(unsigned long op, TupleType type, Tuple *dst, Insert insert, Tuple *where);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src, Insert insert, Tuple *where);
    static Tuple *MakeBinary(unsigned long op, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Insert insert,
                             Tuple *where);
    static Tuple *MakePhysReg(unsigned long number, TupleType type);
    static Tuple *MakeReg(unsigned long op, TupleType type, tagSYM *sym, tagSYM *reg);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *src);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *dst);
};

struct tagBLOCK { char pad_0[0x1c]; Tuple *firstTuple; };   // 1c
struct tagFLOWGRAPH { tagBLOCK *first; };
struct tagFUNC { char pad_0[8]; tagFLOWGRAPH *graph; };     // 8

extern __declspec(thread) int tls_116bc;                    // argument registers taken so far
extern __declspec(thread) tagSYM *tls_113f4;                // the register symbols, by number
extern int g_100068e8[];                                    // register numbers for the arguments of base type 5
extern int g_100068d8[];                                    // register numbers for the other arguments
extern TupleType g_103fa6fc;                                // the type of the condition codes
extern TupleType g_103fa7a8;                                // the type of a shift count
extern TupleType g_103fa7c4, g_103fa7c8, g_103fa7cc;        // three vector types
int LoFindArgReg();
tagSYM *RegGetSubReg(tagSYM *reg, int bits, int offset);
Tuple *LoMakeTmpVarReg(TupleType type);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
void assert(const unsigned short *file, int line);
extern const unsigned short g_1003efe0[];                   // the name of this source file

static __forceinline void SetsFlags(Tuple *t) { Tuple::AppendDst(t, Tuple::MakePhysReg(0x161, g_103fa6fc)); }

// Makes the operand of a load or store the piece of `size` bytes at `offset`.
static __forceinline void MakePiece(Tuple *leaf, TupleType type, unsigned size, int offset)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    if (kind == 6)
        leaf->offset += offset;
    else
        leaf->sym = SymMakeEquiv(leaf->sym, type, size, offset);
    leaf->type = type;
}

// @ 0x102515f0 exact
void LoMakeFormalRegisterParamsExplicit(tagFUNC *func)
{
    Tuple *entry = Tuple::FindNext(func->graph->first->firstTuple, 0x17);
    tls_116bc = 0;
    for (Tuple *arg = entry->parameters; arg; arg = arg->next) {
        int n = LoFindArgReg();
        if (n == -1)
            break;
        unsigned type = arg->type.bits;
        tagSYM *reg;
        if ((type & 0x1f000) == 0x5000)
            reg = RegGetSubReg(&tls_113f4[g_100068e8[n]], (type & 0xfff) * 8, 0);
        else
            reg = RegGetSubReg(&tls_113f4[g_100068d8[n]], (type & 0xfff) * 8, 0);
        Tuple::ChangeToReg(arg, reg);
    }
}

// The value is put together from pieces of `size` bytes, each of them aligned.
// @ 0x102510e0 open 86% regalloc: with conv Init dead=3, frame align on, spill _op$1, prio s347 first, order 0 14<6 and reg s692 ecx one thing is left: the original loads `offset` into ecx once before the test of the leaf's kind, ours loads it again at each use. With MakePiece's offset a `short` that load is there (plus a movsx); a copy of it (local, struct, union, const reference, barrier, copyprop off) joins offset's register range again
Tuple *LoDoAlignedLoad(Tuple *t, Tuple *src, unsigned size)
{
    TupleType type = src->type;
    unsigned left = type.Bytes();
    TupleType wide;
    wide = TupleType(TY_UINT, left);
    Tuple *result = LoMakeTmpVarReg(wide);
    SetsFlags(Tuple::MakeInstrNoSrc(0x110, wide, result, Tuple::InsertBefore, t));
    unsigned long op;
    switch (size) {
    case 1:
        op = 0x160;
        break;
    case 2:
        op = 0x162;
        break;
    default:
        assert(g_1003efe0, 0x112a);
    case 4:
        op = 0x161;
        break;
    }
    TupleType part;
    part = TupleType(TY_UINT, size);
    unsigned offset = 0;
    for (; left; left -= size) {
        Tuple *piece = LoMakeTmpVarReg(wide);
        MakePiece(Tuple::MakeUnary(op, wide, piece, src, Tuple::InsertBefore, t)->src, part, size, offset);
        if (offset)
            SetsFlags(Tuple::MakeBinary(0x288, wide, piece, piece, Tuple::MakeIntConst(g_103fa7a8, offset * 8),
                                        Tuple::InsertBefore, t));
        SetsFlags(Tuple::MakeBinary(0x16d, wide, result, result, piece, Tuple::InsertBefore, t));
        offset += size;
    }
    if (!type.IsBase(5))
        return Tuple::ReplaceSrc(t, src, result);
    Tuple *var = Tuple::MakeTmpVar(wide);
    Tuple::MakeUnary(0x13b, wide, var, result, Tuple::InsertBefore, t);
    return Tuple::ReplaceSrc(t, src, Tuple::MakeSym(0x4fc, type, SymMakeEquiv(var->sym, type, type.Size(), 0)));
}

static __forceinline bool IsVector(TupleType type, unsigned base)
{
    return base == 0xf || TupleType::EquivType(type, g_103fa7c4) || TupleType::EquivType(type, g_103fa7c8)
        || TupleType::EquivType(type, g_103fa7cc);
}

// @ 0x10251350 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg s759 edx; reg s748 ecx; reg s763 eax; reg _offset$1 eax; spill _result$1; order 0 16 < 11
Tuple *LoDoAlignedStore(Tuple *t, Tuple *dst, unsigned size)
{
    TupleType type = dst->type;
    unsigned bytes = type.Bytes();
    unsigned base = type.BaseType();
    if (IsVector(type, base) || base == 0xc && type.Size() <= 0x10
        || base == 0xd && type.Size() <= 0x10 || base == 0xe && type.Size() <= 0x10)
        return t;
    TupleType wide;
    wide = TupleType(TY_UINT, bytes);
    Tuple *value = LoMakeTmpVarReg(wide);
    TupleType part;
    part = TupleType(TY_UINT, size);
    unsigned offset = 0;
    Tuple *where = t;
    for (; bytes; bytes -= size) {
        Tuple *piece = LoMakeTmpVarReg(wide);
        Tuple *instr = Tuple::MakeUnary(0x13b, wide, piece, value, Tuple::InsertAfter, where);
        if (offset) {
            instr = Tuple::MakeBinary(0x28a, wide, piece, piece, Tuple::MakeIntConst(g_103fa7a8, offset * 8),
                                      Tuple::InsertAfter, instr);
            SetsFlags(instr);
        }
        where = Tuple::MakeUnary(0x13b, part, dst,
                                 Tuple::MakeReg(0x4fb, part, SymMakeEquiv(piece->sym, part, size, 0), 0),
                                 Tuple::InsertAfter, instr);
        MakePiece(where->dst, part, size, offset);
        offset += size;
    }
    if (base != 5)
        return Tuple::ReplaceDst(t, dst, value);
    Tuple *var = Tuple::MakeTmpVar(wide);
    Tuple *result = Tuple::ReplaceDst(t, dst, Tuple::MakeSym(0x4fc, type, SymMakeEquiv(var->sym, type, type.Size(), 0)));
    Tuple::MakeUnary(0x13b, wide, value, var, Tuple::InsertAfter, t);
    return result;
}
