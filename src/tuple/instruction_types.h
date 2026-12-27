#include "context.h"
#pragma once
struct tagSYM {
    char field_0[8];
    unsigned char storage;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;
    char field_35[6];
    unsigned flags;
};
#pragma pack(pop)
struct tagMOD {
    char field_0[0x364];
    unsigned char vex;
    char field_365[0x33];
    unsigned char flags;
};
enum tagMEMPOOL { MP_HEAP = 0 };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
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
    char field_14[12];
    unsigned short line, field_22;

    Tuple(unsigned char k) : kind(k) {}
    static Tuple *UseLeaf(Tuple *);
    static void CompleteInstr(Tuple *, Tuple *, Insert);
    static Tuple *MakeInstr(unsigned long, TupleType, Insert, Tuple *);
    static Tuple *MakeInstrNoSrc(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeUnaryNoDst(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeTernary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeQuestion(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, unsigned char, Insert, Tuple *);
    static Tuple *MakeUserAddr(tagSYMBOL *);
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakePragma(unsigned long);
    static Tuple *MakeExcept(unsigned long, TupleType);
};
class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    char field_24[12];
    Tuple *src, *dst;
    unsigned field_38;
    unsigned char predicate;
    OpTuple(unsigned char k = 12) : Tuple(k) {}
};
class QuestionTuple : public OpTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    QuestionTuple() : OpTuple(16) {}
};
unsigned long MapOpcode(unsigned long);
