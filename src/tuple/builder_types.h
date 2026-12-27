#include "context.h"
#pragma once

struct tagBV;
struct tagSYM;
enum tagMEMPOOL { MP_HEAP = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
    static void *operator new(unsigned, tagMEMPOOL);
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, field_e, condition;
    Tuple *setter;
    char field_14[12];
    unsigned short line, field_22;
    union { tagSYM *sym; tagBV *regs; };
    char field_28[0x14];
    Tuple *setters;

    void set_isRefPtr(unsigned char);
    void set_isGcPtrRef(unsigned char);
    static void MarkAsManagedPtrType(Tuple *);
    static tagSYM *SetRenameTmpSym(tagSYM *);
    static Tuple *MakePhysRegTmpReg(unsigned long, TupleType);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *MakeRegSet(tagBV *);
    static Tuple *MakeCondSetterList(Tuple *, Tuple *);
    static Tuple *MakeBlock();
    static __int64 FixIval(__int64, TupleType);
    static __int64 MaxValForType(TupleType);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeHshSym(unsigned long, TupleType, Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeHshUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeHshBinary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
};

struct tagSYM {
    TupleType type;
    char field_4[6];
    unsigned char flags, field_b;
    tagSYM *base;
    char field_10[8];
    Tuple *definition;
    char field_1c[8];
    unsigned long field_24;
    long offset;
    tagSYM *rename;
};

struct tagMOD {
    char field_0[0x364];
    unsigned char vex;
    char field_365[0x33];
    unsigned char flags;
};

struct RegisterEntry { char data[100]; };
struct BuilderState {
    char field_0[0x848];
    tagMOD *module;
    char field_84c[0x113ec - 0x84c];
    RegisterEntry *registers;
};
unsigned long MapOpcode(unsigned long);
