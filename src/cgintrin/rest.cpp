// The remaining cgintrin expansions.
typedef unsigned short wchar16;
struct tagSYM;
class Tuple;

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned Size() const { return bits & 0xfff; }
};
struct tagSYM {
    char field_0[0xc];
    tagSYM *root;
    tagSYM *nextEquiv;
    int field_14;
    Tuple *def;
    char field_1c[8];
    long size;
    long offset;
    char field_2c[0x38];
};
typedef void (*Insertion)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned memFlags;
    int line;
    tagSYM *sym;
    union {
        struct { tagSYM *reg, *indirect; };
        __int64 value;
    };
    Tuple *src;
    Tuple *dst;

    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static Tuple *AppendDst(Tuple *t, Tuple *leaf);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeInstrNoSrc(unsigned long, TupleType, Tuple *dst, Insertion, Tuple *where);
    static Tuple *MakeTmpInstrNoSrc(unsigned long, TupleType, Insertion, Tuple *where);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *base, long offset, Tuple *, Tuple *, unsigned,
                            unsigned char);
    static Tuple *MakeMultiSrc(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, Insertion,
                               Tuple *where);
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *MakeSymSet(unsigned);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeUnaryNoDst(unsigned long, TupleType, Tuple *, Insertion, Tuple *where);
};

class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> GenFiber;
extern TupleType g_103fa5c4, g_103fa5e4, g_103fa5e8, g_103fa608; // types of constants, operands and the flags

// The state of the thread, reached through a pointer to its offset 8.
struct ThreadState {
    char field_0[0xdc98];
    TupleType addressType;
    char field_dc9c[0x3750];
    tagSYM *registers;
};
extern __declspec(thread) char tls_8[];
// The same, from the start of the thread's block.
struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
extern __declspec(thread) char tls_0[];
extern __declspec(thread) int tls_dcf4;

void __declspec(noreturn) assert(const wchar16 *file, int line);
void __cdecl error(int, ...);
void CgiTransferPAS(Tuple *to, Tuple *from);
Tuple *CgiLoadPrecolored(unsigned long reg, TupleType, Tuple *value, Tuple *where);
Tuple *CgiWriteCR(unsigned long reg, Tuple *instr, Tuple **args);
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *where);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned MscGetSrcPasIndex(Tuple *);
unsigned MscGetDstPasIndex(Tuple *);
tagSYM *RegGetSubReg(tagSYM *, int bits, int offset);

// Whether the operand names a symbol: a register or a variable. The mask stays a value, not a test.
static __forceinline int HasSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x102492a0 forced frame align pad
Tuple *CgiBinaryImmInstr(Tuple *instr, Tuple **args, unsigned long opcode)
{
    Tuple *source = args[0];
    Tuple *immediate = args[1];
    Tuple *dst = instr->dst;
    Tuple *flags = Tuple::MakePhysReg(0x161, g_103fa608);
    TupleType type = instr->type;
    if (!HasSymbol(dst))
        assert((const wchar16 *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\cgintrin.c", 0x2faa);
    Tuple *t = Tuple::MakeBinary(opcode, type, dst, source, immediate, Tuple::InsertBefore, instr);
    Tuple::AppendDst(t, flags);
    return t;
}

// @ 0x1024efa0 forced frame align pad
Tuple *CgiSqrt(Tuple *instr, Tuple **args)
{
    TupleType type = instr->type;
    Tuple *result = LoMakeTmpVarReg(type);
    unsigned short size = type.Size();
    unsigned long estimate = size == 8 ? 0x296 : 0x297;
    Tuple::MakeUnary(estimate, type, result, args[0], Tuple::InsertBefore, instr);
    unsigned long move = size == 8 ? 0x154 : 0x159;
    return Tuple::MakeUnary(move, type, instr->dst, result, Tuple::InsertBefore, instr);
}

// @ 0x1024d9b0 exact
Tuple *CgiMulH(unsigned long opcode, Tuple *instr, Tuple **args)
{
    if (!instr->dst)
        return instr->next;
    TupleType type = instr->type;
    ThreadState *state = (ThreadState *)tls_8;
    tagSYM *reg = RegGetSubReg(state->registers + 1, type.Size() * 8, 0);
    Tuple *high = Tuple::MakeReg(0x4fb, type, reg, reg);
    Tuple *t = Tuple::MakeBinary(opcode, type, high, args[0], args[1], Tuple::InsertBefore, instr);
    Tuple::AppendDst(t, instr->dst);
    return t;
}

// @ 0x10249a60 exact
Tuple *CgiEnableDisable(unsigned long opcode, Tuple *instr)
{
    Tuple *flags = Tuple::MakePhysReg(0x161, g_103fa608);
    Tuple *t = Tuple::MakeInstrNoSrc(opcode, g_103fa608, flags, Tuple::InsertBefore, instr);
    if (tls_dcf4 && !FWvmSafe.value) {
        Tuple::AppendSrc(t, Tuple::MakeSymSet(MscGetSrcPasIndex(instr)));
        Tuple::AppendDst(t, Tuple::MakeSymSet(MscGetDstPasIndex(instr)));
    }
    return t;
}

// @ 0x1024f130 forced conv ?MakeMultiSrc@Tuple@@SIPAV1@KVTupleType@@PAV1@1111P6IX11@Z1@Z dead=5,6,7
Tuple *CgiStos(Tuple *instr, TupleType type, Tuple **const args)
{
    Tuple *t = Tuple::MakeMultiSrc(0x20f, type, args[0], LoForceOprToType(args[1], type, instr),
                                   LoForceOprToType(args[2], g_103fa5e8, instr), 0, 0, Tuple::InsertBefore, instr);
    if (tls_dcf4 && !FWvmSafe.value)
        Tuple::AppendDst(t, Tuple::MakeSymSet(MscGetDstPasIndex(instr)));
    return t;
}

// Accessors that read through a reference whose address is asserted. The assertion is always true and makes no code, but it
// keeps each read a value of its own: the original compares the constant in memory each time.
static __forceinline unsigned char KindOf(Tuple *t) { auto &kind = t->kind; __assume(&kind != 0); return kind; }
static __forceinline __int64 ValueOf(Tuple *t) { auto &value = t->value; __assume(&value != 0); return value; }

// @ 0x1024fdd0 exact
Tuple *CgiWriteDR(Tuple *instr, Tuple **args)
{
    unsigned long reg = 0x58; // DR0
    Tuple *number = args[0];
    if (KindOf(number) == 7 && ValueOf(number) >= 0 && ValueOf(number) < 8)
        reg += (unsigned long)ValueOf(number);
    else
        error(0x349);
    return CgiWriteCR(reg, instr, args + 1);
}

