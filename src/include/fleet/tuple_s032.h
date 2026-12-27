// src/include/tuple.h as fleet session s032 wrote it; its files build with this one
// The instruction list. Offsets are read off the code of 17.00.61030; say in the pull request which function shows a new one.
#pragma once

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;

// Tuple::kind
enum {
    KIND_REG = 1,          // a register operand
    KIND_PAS = 0x0b,       // the set of memory locations a call or store may touch
    KIND_BLOCK = 0x19,     // start of a basic block
    KIND_LABEL = 0x1a,
};

// Tuple::flags
enum { TUPLE_IS_INSTR = 1 };

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple;
typedef void (__fastcall *TupleInsertion)(Tuple *where, Tuple *t);
enum tagMEMPOOL;
enum { REG_FLAGS = 0x161 };     // the machine register of the flags, for MakePhysReg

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
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static Tuple *FindNextBB(Tuple *t, unsigned char kind);
    static Tuple *FindLeafPrev(Tuple *list, Tuple *leaf);
    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static Tuple *FindNextInstrSegment(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *AppendSrc(Tuple *instr, Tuple *src);
    static Tuple *AppendDst(Tuple *instr, Tuple *dst);
    static void SwapSrcs(Tuple *instr);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeInstr(unsigned long opcode, TupleType type, TupleInsertion insert, Tuple *where);
    static Tuple *MakeInstrNoSrc(unsigned long opcode, TupleType type, Tuple *dst, TupleInsertion insert, Tuple *where);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, TupleInsertion insert, Tuple *where);
    static Tuple *MakeUnaryNoDst(unsigned long opcode, TupleType type, Tuple *src, TupleInsertion insert, Tuple *where);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakePhysRegTmpReg(unsigned long reg, TupleType type);
    static Tuple *MakeSymSet(unsigned set);
    static Tuple *InsertSrc2(Tuple *instr, Tuple *leaf);
    static void ClearLinenumbers(Tuple *first, Tuple *end);
};
