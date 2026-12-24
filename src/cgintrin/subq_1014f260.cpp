// Expands an intrinsic memcmp of a constant length into loads and compares of up to 8 bytes.
#include "accessors.h"

struct tagSYM;
class Tuple;
enum TyBaseType { UnsignedType = 2 };
enum TyFEAlign { DefaultAlign = 0 };

class TupleType {
    // noalias as the whole-program link knows it: calls leave the types this has filled in alone.
    __declspec(noalias) void Init(TyBaseType, unsigned short size, TyFEAlign);
public:
    union {
        unsigned bits;                              // bits 0..11: the size, bits 12..16: the base type
        unsigned short lowBits;
    };
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, DefaultAlign); }
    TupleType(const TupleType &other) : bits(other.bits) {}
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;                                   // 0x37
};
#pragma pack(pop)
struct SymbolBase {
    char field_0[0x10];
    int field_10;
};
struct tagSYM {
    char field_0[0xc];
    SymbolBase *base;                               // 0xc
    char field_10[8];
    Tuple *def;                                     // 0x18
};

typedef void (*Insertion)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;                                     // 0x8
    unsigned char kind;
    char field_d[3];
    TupleType type;                                 // 0x10
    char field_14[0x10];
    union { tagSYM *sym; tagSYMBOL *label; };       // 0x24
    unsigned __int64 value;                         // 0x28
    Tuple *src;                                     // 0x30
    Tuple *dst;

    static Tuple *AppendDst(Tuple *, Tuple *);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeBranch(unsigned long, unsigned char condition, Tuple *label, Tuple *flags, Tuple *compare,
                             Insertion, Tuple *where);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *base, long offset, Tuple *, Tuple *, unsigned pasIndex,
                            unsigned char);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakePhysReg(unsigned long reg, TupleType);
    static Tuple *MakePhysRegTmpReg(unsigned long reg, TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, Insertion, Tuple *where);
    static void RemoveBranch(Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *old, Tuple *);
};

extern TupleType g_103fa5bc, g_103fa608;            // the types of a pointer and of the flags
extern const unsigned char TupCCUnsigned[];

unsigned char CCPTupCondcode(Tuple *);
void CCPChangeCC(Tuple *, unsigned char);
Tuple *CgiEnsureAlignedArg(Tuple *def, Tuple *arg);
void CgiMemcmpReplaceMemcmpDst(Tuple *instr, Tuple *);
unsigned long LoMOVorLEA(Tuple *);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned long MapOpcode(unsigned long);
unsigned MscGetSrcNPasIndex(Tuple *, int);
unsigned MscGetSrcPasIndex(Tuple *);
void SymSetSyDef(tagSYM *, Tuple *);
tagSYMBOL *newlabel();

enum { REG_FLAGS = 0x161 };
// What the program does with the result of the memcmp.
enum { USE_VALUE = 0, USE_DIFFERENCE = 1, USE_COMPARE = 2, USE_JUMP_IF_EQUAL = 3, USE_JUMP_IF_NOT_EQUAL = 4 };

CHECKED_READ(def)

// Whether a leaf names a symbol; the mask stays in a local, as c2 keeps the `and`.
static __forceinline int NamesSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned SizeOf(const TupleType &type) { return type.bits & 0xfff; }

// @ 0x1014f260 open 90%
Tuple *CgiMemcmpUnroll(Tuple *instr, Tuple **args, int size, int unaligned, int use, Tuple *compare, Tuple *consumer)
{
    TupleType type = instr->type;
    Tuple **arg = args;
    for (Tuple *leaf = instr->src; leaf; leaf = leaf->next) {
        if (NamesSymbol(leaf) && Read_def(leaf->sym)) {
            *arg = CgiEnsureAlignedArg(Read_def(leaf->sym), *arg);
            arg++;
        }
    }

    Tuple *left = LoMakeTmpVarReg(g_103fa5bc);
    Tuple::MakeUnary(LoMOVorLEA(args[0]), g_103fa5bc, left, args[0], Tuple::InsertBefore, instr);
    unsigned leftPas = MscGetSrcPasIndex(instr);
    Tuple *right = LoMakeTmpVarReg(g_103fa5bc);
    Tuple::MakeUnary(LoMOVorLEA(args[1]), g_103fa5bc, right, args[1], Tuple::InsertBefore, instr);
    unsigned rightPas = MscGetSrcNPasIndex(instr, 2);
    unsigned __int64 count = args[2]->value;
    Tuple *result = 0;
    unsigned __int64 piece = (__int64)(unaligned ? 8 : size);

    if (use == USE_COMPARE) {
        // One load of all bytes will do when there is a register of that size.
        for (unsigned __int64 whole = piece; whole >= (unsigned __int64)(__int64)size; whole >>= 1) {
            if (count * (__int64)size == whole) {
                TupleType wholeType(UnsignedType, (unsigned short)whole);
                Tuple *a = Tuple::MakeIndir(0x4fe, wholeType, 0, 0, left, 0, leftPas, 0xff);
                Tuple *b = Tuple::MakeIndir(0x4fe, wholeType, 0, 0, right, 0, rightPas, 0xff);
                Tuple *value = LoMakeTmpVarReg(wholeType);
                Tuple *load = Tuple::MakeUnary(0x13b, wholeType, value, a, Tuple::InsertBefore, instr);
                Tuple::ReplaceSrc(compare, compare->src, value);
                Tuple::ReplaceSrc(compare, compare->src->next, b);
                compare->type = wholeType;
                CCPChangeCC(consumer, TupCCUnsigned[CCPTupCondcode(consumer)]);
                return load;
            }
        }
        use = USE_DIFFERENCE;
    }

    Tuple *differ = use == USE_JUMP_IF_NOT_EQUAL ? consumer->src->label->label : Tuple::MakeLabel(newlabel());
    Tuple *last;
    unsigned __int64 rest = count * (__int64)size;
    for (; piece >= (unsigned __int64)(__int64)size; piece >>= 1) {
        TupleType pieceType(UnsignedType, (unsigned short)piece);
        while (rest >= piece) {
            int offset = (int)count * size - (int)rest;
            Tuple *a = Tuple::MakeIndir(0x4fe, pieceType, 0, offset, left, 0, leftPas, 0xff);
            Tuple *b = Tuple::MakeIndir(0x4fe, pieceType, 0, offset, right, 0, rightPas, 0xff);
            if (use == USE_DIFFERENCE) {
                if (SizeOf(pieceType) > SizeOf(type)) {
                    CgiMemcmpReplaceMemcmpDst(instr, LoMakeTmpVarReg(pieceType));
                    type = pieceType;
                }
                Tuple *value = LoMakeTmpVarReg(type);
                if (!result)
                    result = LoMakeTmpVarReg(type);
                unsigned long opcode;
                switch ((int)piece) {
                case 1:
                    opcode = 0x160;
                    break;
                case 2:
                    opcode = 0x162;
                    break;
                case 4:
                    opcode = (type.lowBits & 0xfff) > 4 ? 0x161 : 0x13b;
                    break;
                default:
                    opcode = 0x13b;
                    break;
                }
                Tuple::MakeUnary(opcode, type, result, a, Tuple::InsertBefore, instr);
                Tuple::MakeUnary(opcode, type, value, b, Tuple::InsertBefore, instr);
                last = Tuple::MakeBinary(0x29e, type, result, result, value, Tuple::InsertBefore, instr);
                if (rest > piece) {
                    Tuple *flags = Tuple::MakePhysRegTmpReg(REG_FLAGS, g_103fa608);
                    Tuple::AppendDst(last, flags);
                    flags->sym->def = last;
                    Tuple::MakeBranch(0xff, 2, differ, flags, last, Tuple::InsertBefore, instr);
                }
            } else {
                Tuple *value = LoMakeTmpVarReg(pieceType);
                Tuple::MakeUnary(0x13b, pieceType, value, a, Tuple::InsertBefore, instr);
                Tuple *flags = Tuple::MakePhysRegTmpReg(REG_FLAGS, g_103fa608);
                last = Tuple::MakeBinary(0x32, pieceType, flags, value, b, Tuple::InsertBefore, instr);
                flags->sym->def = last;
                if (use == USE_JUMP_IF_EQUAL && rest <= piece)
                    Tuple::MakeBranch(0xff, 1, consumer->src->label->label, flags, last, Tuple::InsertBefore, instr);
                else
                    Tuple::MakeBranch(0xff, 2, differ, flags, last, Tuple::InsertBefore, instr);
            }
            rest -= piece;
        }
    }

    if (use == USE_JUMP_IF_EQUAL || use == USE_DIFFERENCE) {
        Tuple::InsertBefore(instr, differ);
    } else if (use != USE_JUMP_IF_NOT_EQUAL) {
        // 0 when all was equal, else -1 or 1 from the carry.
        result = LoMakeTmpVarReg(type);
        Tuple::MakeUnary(0x13b, type, result, Tuple::MakeIntConst(type, 0), Tuple::InsertBefore, instr);
        Tuple *done = Tuple::MakeLabel(newlabel());
        Tuple::MakeBranch(0x103, 0, done, 0, 0, Tuple::InsertBefore, instr);
        Tuple::InsertBefore(instr, differ);
        Tuple::MakeUnary(0x10a, type, result, Tuple::MakePhysReg(REG_FLAGS, g_103fa608), Tuple::InsertBefore, instr);
        last = Tuple::MakeBinary(0x16d, type, result, result, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, instr);
        Tuple::InsertBefore(instr, done);
    }

    if (use == USE_JUMP_IF_NOT_EQUAL || use == USE_JUMP_IF_EQUAL) {
        compare->opcode = MapOpcode(0x4f6);
        Tuple::RemoveBranch(consumer);
    } else {
        last = Tuple::MakeUnary(0x13b, type, instr->dst, result, Tuple::InsertBefore, instr);
        Tuple *dst = last->dst;
        if (NamesSymbol(dst) && dst->sym->def) {
            if (dst->sym->base->field_10)
                SymSetSyDef(dst->sym, last);
            else
                dst->sym->def = last;
        }
    }
    return last;
}
