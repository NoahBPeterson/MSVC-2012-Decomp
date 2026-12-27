// Expands a bit scan: stores the index through the first argument and the zero flag as the result.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    union { tagBLOCK *block; unsigned leafFlags; };
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeTmpReg(TupleType);
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    short field_a;
    tagSYM *first;
    int field_10;
    int field_14;
    Tuple *def;
    int field_1c[3];
    int offset;
    char field_2c[0x38];
};
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
template <class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
// Reads a field through a pointer that is known to be set.
template <class T> static __forceinline tagSYM *SymOf(T *leaf) { __assume(leaf != 0); return leaf->sym; }
template <class T> static __forceinline unsigned char KindOf(T *leaf) { __assume(leaf != 0); return leaf->kind; }
static __forceinline bool IsKind(unsigned char kind, int wanted) { return kind == wanted && kind == wanted; }
Tuple *LoMakeTmpVarReg(TupleType type);
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *);
unsigned MscGetDstPasIndex(Tuple *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
extern const unsigned long SymExtractOpcode[];
extern TupleType g_103fa5dc;
extern TupleType g_103fa5e4;
extern TupleType g_103fa5e8;
extern TupleType g_103fa608;
static __forceinline unsigned short Size(TupleType type)
{
    unsigned short size = type.bits & 0xfff;
    __assume(size <= 0xfff);
    return size;
}
// @ 0x10249400 forced frame align pad
Tuple *CgiBitScan(Tuple *instr, TupleType type, unsigned long opcode, Tuple **args)
{
    int hasResult = instr->dst && !IsKind(instr->dst->kind, 0xb);
    Tuple *index = LoMakeTmpVarReg(type);
    Tuple *t = Tuple::MakeUnary(opcode, type, index, LoForceOprToType(args[1], type, instr), Tuple::InsertBefore, instr);
    Tuple *flags;
    if (hasResult) {
        flags = Tuple::MakeTmpReg(g_103fa608);
        SymOf(flags)->def = t;
        flags->reg = &State()->registers[353];
        Tuple::AppendDst(t, flags);
    }
    if (KindOf(args[0]) == 3) {
        TupleType wordType = g_103fa5e4;
        tagSYM *sym = SymOf(args[0]);
        tagSYM *target = SymMakeEquiv(sym, wordType, (wordType.bits & 0xfff), 0);
        t = Tuple::MakeUnary(0x13b, wordType, Tuple::MakeSym(SymExtractOpcode[sym->kind], wordType, target),
            Tuple::MakeReg(0x4fb, wordType, SymMakeEquiv(SymOf(index), wordType, Size(wordType), 0), 0), Tuple::InsertBefore, instr);
    } else {
        Tuple *address = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, address, args[0], Tuple::InsertBefore, instr);
        unsigned pas = State()->optimizing && !FWvmSafe.value ? MscGetDstPasIndex(instr) : 0;
        t = Tuple::MakeUnary(0x13b, g_103fa5e4, Tuple::MakeIndir(0x4fe, g_103fa5e4, 0, 0, address, 0, pas, 0xff),
            Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(SymOf(index), g_103fa5e4, 4, 0), 0), Tuple::InsertBefore, instr);
    }
    if (hasResult)
        t = Tuple::MakeUnary(0x27b, g_103fa5dc, Tuple::MakeReg(0x4fb, g_103fa5dc, SymMakeEquiv(SymOf(instr->dst), g_103fa5dc, 1, 0), 0), flags, Tuple::InsertBefore, instr);
    return t;
}
