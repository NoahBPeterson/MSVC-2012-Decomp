#pragma once
#include "fesymbol.h"
class Tuple;
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;
    char field_1c[0x48];
};
enum tagMEMPOOL { MP_HEAP = 0, MP_LOOP = 33 };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short size() const { return (unsigned short)(bits & 0xfff); }
};
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
    static void *operator new(unsigned, tagMEMPOOL);
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    char field_14[8];
    unsigned operandFlags;
    unsigned short line, field_22;
    tagSYM *sym;

    Tuple(unsigned char k) : kind(k) {}
    static Tuple *UseLeaf(Tuple *);
    static void Free(Tuple *);
    static void CompleteInstr(Tuple *, Tuple *, Insert);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *AddToBranchList(Tuple *, Tuple *);
    static void AppendSrcInstrMemRefRegs(Tuple *);
    static Tuple *MakeReturn(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeSwitch(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeDoLoop(unsigned long, Insert, Tuple *);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeEa(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *);
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeMultiSrc(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
};
struct LoopInfo;
class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    char field_28[8];
    Tuple *src, *dst;
    unsigned field_38;
    union { Tuple *defaultTarget; LoopInfo *loop; };
    OpTuple(unsigned char k = 12) : Tuple(k) {}
};
unsigned long MapOpcode(unsigned long);
char *getmem(unsigned, unsigned);
