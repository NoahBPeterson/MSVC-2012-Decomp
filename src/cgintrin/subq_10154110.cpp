// Expands a memcpy of a constant size into a loop that moves 128 bytes at a time through an XMM register.
#include "accessors.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class Tuple;
class TupleType;
enum TyBaseType { IntegerType = 1, UnsignedType = 2, XmmType = 0xc };
enum TyFEAlign { DefaultAlign = 0 };
class TupleType {
    // noalias: the call does not keep the address, so a TupleType's stack slot is free again after its last use.
    __declspec(noalias) void Init(TyBaseType, unsigned short size, TyFEAlign);
public:
    unsigned bits;
    TupleType(TyBaseType base, int size) { Init(base, size, DefaultAlign); }
    TupleType(const TupleType &other) : bits(other.bits) {}
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x47];
    unsigned short labelFlags;                     // 0x47
};
#pragma pack(pop)
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;                             // 0x18
    char field_1c[0x48];
};
typedef void (*Insertion)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;                                // 0x10
    char field_14[0x10];
    tagSYM *sym;                                   // 0x24
    union {
        struct {
            tagSYM *reg;                           // 0x28
            tagSYMBOL *label;                      // 0x2c
        };
        unsigned __int64 value;
    };

    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *ChangeToCall(Tuple *, unsigned long opcode, Tuple *address, unsigned char);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeBranch(unsigned long, unsigned char condition, Tuple *target, Tuple *flags, Tuple *,
                             Insertion, Tuple *where);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *base, long offset, Tuple *, Tuple *, unsigned pasIndex,
                            unsigned char);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeUserAddr(tagSYMBOL *);
};

struct tagMOD {
    char field_0[0x363];
    unsigned char fastUnaligned;                   // 0x363: the target moves unaligned XMM data fast
};
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) unsigned tls_dca0;       // the type of an address: a TupleType, which cannot be a thread variable
extern __declspec(thread) tagSYM *tls_113f4;       // the registers
extern TupleType g_103fa5e8, g_103fa608;           // of an index, and of the flags
enum { REG_FLAGS = 353 };

Tuple *CgiUnrollBlockIntrin(Tuple *, Tuple **const args);
Tuple *CgiUnrollXMMBlockIntrin(Tuple *, Tuple **const args);
void CgiBlockIntrinToCallRemoveExtraSources(Tuple *);
Tuple *LoLowerCall(Tuple *);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned long LoMoveOpcode(TupleType);
unsigned long LoUnalignedMoveOpcode(TupleType);
unsigned MscGetDstPasIndex(Tuple *);
unsigned MscGetSrcPasIndex(Tuple *);
tagSYM *SymMakeTmpVar(TupleType);
tagSYMBOL *libentry(const char *name, int, unsigned long);
tagSYMBOL *newlabel();

#define ADDRESS_TYPE (*(TupleType *)&tls_dca0)

CHECKED_READ(fastUnaligned)


// The size of the block, read again at each use.
static __forceinline const unsigned __int64 &ValueOf(Tuple *t)
{
    __assume(t != 0);
    return t->value;
}

// The flags that a comparison sets.
static __forceinline Tuple *SetFlags(Tuple *compare)
{
    Tuple *flags = LoMakeTmpVarReg(g_103fa608);
    flags->reg = &tls_113f4[REG_FLAGS];
    Tuple::AppendDst(compare, flags);
    flags->sym->definition = compare;
    return flags;
}

// Moves one piece through a register.
static __forceinline void MoveXmm(const TupleType &type, Tuple *to, Tuple *from, int fastUnaligned, Tuple *instr)
{
    Tuple *reg = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), 0);
    if (fastUnaligned) {
        Tuple::MakeUnary(LoUnalignedMoveOpcode(type), type, reg, from, Tuple::InsertBefore, instr);
        Tuple::MakeUnary(LoUnalignedMoveOpcode(type), type, to, reg, Tuple::InsertBefore, instr);
    } else {
        Tuple::MakeUnary(LoMoveOpcode(type), type, reg, from, Tuple::InsertBefore, instr);
        Tuple::MakeUnary(LoMoveOpcode(type), type, to, reg, Tuple::InsertBefore, instr);
    }
}

// @ 0x10154110 forced 0,1,2,3,5,37,6,7,9,10,12,13,15,17,18,19,20,21,22,24,25,26,27,28,29,33,34,35,36,14,16,30,31,32/4,8,11,23; frame align on; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?MakeUserAddr@Tuple@@SIPAV1@PAUtagSYMBOL@@@Z align; reg t1526 eax; reg t1539 eax
Tuple *CgiXmmLoopForBlockIntrin(Tuple *instr, Tuple **const args, int *isCall)
{
    int fastUnaligned = Read_fastUnaligned(tls_850);
    Tuple *size = args[2];
    unsigned __int64 iterations = ValueOf(size) >> 7;
    int rest = (int)(ValueOf(size) & 0x7f);
    if (ValueOf(size) <= 0x80) {
        _ReadWriteBarrier();                       // the original reads the pointer again
        if (tls_850->fastUnaligned)
            return CgiUnrollXMMBlockIntrin(instr, args);
        return CgiUnrollBlockIntrin(instr, args);
    }

    unsigned dstPas = MscGetDstPasIndex(instr);
    unsigned srcPas = MscGetSrcPasIndex(instr);
    TupleType xmm(XmmType, 16);
    Tuple *to = LoMakeTmpVarReg(ADDRESS_TYPE);
    Tuple::MakeUnary(0x13b, ADDRESS_TYPE, to, args[0], Tuple::InsertBefore, instr);
    Tuple *from = LoMakeTmpVarReg(ADDRESS_TYPE);
    Tuple::MakeUnary(0x13b, ADDRESS_TYPE, from, args[1], Tuple::InsertBefore, instr);

    Tuple *call;
    if (!fastUnaligned) {
        // Data that is not aligned goes to memcpy.
        Tuple *both = LoMakeTmpVarReg(ADDRESS_TYPE);
        Tuple::MakeUnary(0x13b, ADDRESS_TYPE, both, from, Tuple::InsertBefore, instr);
        Tuple::MakeBinary(0x16d, ADDRESS_TYPE, both, both, to, Tuple::InsertBefore, instr);
        Tuple *test = Tuple::MakeBinary(0xa, g_103fa5e8, both, both, Tuple::MakeIntConst(g_103fa5e8, 0xf),
                                        Tuple::InsertBefore, instr);
        Tuple *flags = SetFlags(test);
        call = Tuple::MakeLabel(newlabel());
        Tuple::MakeBranch(0xff, 2, call, flags, test, Tuple::InsertBefore, instr);
    }

    Tuple *counter = LoMakeTmpVarReg(g_103fa5e8);
    Tuple::MakeUnary(0x13b, g_103fa5e8, counter, Tuple::MakeIntConst(g_103fa5e8, iterations), Tuple::InsertBefore,
                     instr);
    Tuple *loop = Tuple::MakeLabel(newlabel());
    loop->label->labelFlags |= 4;
    Tuple::InsertBefore(instr, loop);
    unsigned toBias = 0;
    unsigned fromBias = 0;
    for (unsigned offset = 0; offset < 0x80; offset += 16) {
        TupleType type = xmm;
        Tuple *target = Tuple::MakeIndir(0x4fe, type, 0, offset - toBias, to, 0, dstPas, 0xff);
        Tuple *source = Tuple::MakeIndir(0x4fe, type, 0, offset - fromBias, from, 0, srcPas, 0xff);
        MoveXmm(type, target, source, fastUnaligned, instr);
        // The pointers advance before the last moves, whose offsets become negative.
        if (offset == 0x60) {
            toBias = 0x80;
            Tuple::MakeBinary(3, g_103fa5e8, to, to, Tuple::MakeIntConst(g_103fa5e8, toBias), Tuple::InsertBefore,
                              instr);
        }
        if (offset == 0x70) {
            fromBias = 0x80;
            Tuple::MakeBinary(3, g_103fa5e8, from, from, Tuple::MakeIntConst(g_103fa5e8, fromBias), Tuple::InsertBefore,
                              instr);
        }
    }
    Tuple *decrement = Tuple::MakeUnary(0x75, g_103fa5e8, counter, counter, Tuple::InsertBefore, instr);
    Tuple *flags = SetFlags(decrement);
    Tuple *result = Tuple::MakeBranch(0xff, 2, loop, flags, decrement, Tuple::InsertBefore, instr);

    if (rest) {
        int offset = 0;
        for (int piece = 16; piece >= 16; piece /= 2) {
            TupleType pieceType(XmmType, piece);
            while (rest >= piece) {
                TupleType type = pieceType;
                Tuple *target = Tuple::MakeIndir(0x4fe, type, 0, offset, to, 0, dstPas, 0xff);
                Tuple *source = Tuple::MakeIndir(0x4fe, type, 0, offset, from, 0, srcPas, 0xff);
                MoveXmm(type, target, source, fastUnaligned, instr);
                rest -= piece;
                offset += piece;
            }
        }
        for (int piece = 8; piece >= 1; piece /= 2) {
            TupleType pieceType(UnsignedType, piece);
            while (rest >= piece) {
                TupleType type = pieceType;
                Tuple *target = Tuple::MakeIndir(0x4fe, type, 0, offset, to, 0, dstPas, 0xff);
                Tuple *source = Tuple::MakeIndir(0x4fe, type, 0, offset, from, 0, srcPas, 0xff);
                result = Tuple::MakeUnary(0x13b, type, target, source, Tuple::InsertBefore, instr);
                rest -= piece;
                offset += piece;
            }
        }
    }
    if (!fastUnaligned) {
        *isCall = 1;
        Tuple *done = Tuple::MakeLabel(newlabel());
        Tuple::MakeBranch(0x103, 0, done, 0, 0, Tuple::InsertBefore, instr);
        Tuple::InsertBefore(instr, call);
        Tuple::InsertAfter(instr, done);
        CgiBlockIntrinToCallRemoveExtraSources(instr);
        tagSYMBOL *symbol = libentry("memcpy", 0, 0);
        return LoLowerCall(Tuple::ChangeToCall(instr, 0x18, Tuple::MakeUserAddr(symbol), 0));
    }
    return result;
}
