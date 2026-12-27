// tuple.h as fleet session s026 wrote it; its files build with this one (to be merged into tuple.h)
// The instruction list. Offsets are read off the code of 17.00.61030; say in the pull request which function shows a new one.
#include "context.h"
#pragma once

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagLABELOFFSETLIST;
struct tagCILMETASCOPE;
struct tagCOMEHMARKER;
struct tagSYMLIST;
struct Tuple;
struct tagLABELOFFSETLIST {
    char field_0[4];
    tagLABELOFFSETLIST *next;
    char field_8[0x20];
    unsigned int field_28;
};
struct SymInfo {
    Tuple *sym;
    char field_4[6];
    unsigned char gcFlags;
    char field_b[0xd];
    Tuple *definer;             // +0x18
};
struct tagFUNC {
    char field_0[0x40];
    int field_40;
};
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

// Tuple::kind
enum {
    KIND_REG = 1,          // a register operand
    KIND_PAS = 0x0b,       // the set of memory locations a call or store may touch
    KIND_BLOCK = 0x19,     // start of a basic block
    KIND_LABEL = 0x1a,
};

// Tuple::flags
enum { TUPLE_IS_INSTR = 1 };

enum TyBaseType { TY_UNKNOWN = 0, TY_U1 = 1, TY_I1 = 2, TY_U2 = 3, TY_I2 = 4, TY_U4 = 5, TY_I4 = 6 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0, TY_ALIGN_1 = 1, TY_ALIGN_2 = 2, TY_ALIGN_4 = 4, TY_ALIGN_8 = 8 };

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    void __thiscall Init(TyBaseType, unsigned short, TyFEAlign);
};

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
    SymInfo *field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static Tuple *FindNextBB(Tuple *t, unsigned char kind);
    static Tuple *FindLeafPrev(Tuple *list, Tuple *leaf);
    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static Tuple *FindNextInstrSegment(Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *InsertSrc2(Tuple *instr, Tuple *leaf);
    static void ClearLinenumbers(Tuple *first, Tuple *end);

    // Helpers used by msil.obj, declared here so their calls keep the compiler's public names.
    typedef void (__fastcall *PFN)(Tuple *, Tuple *);
    static Tuple * __fastcall MakeTmpReg(TupleType);
    static Tuple * __fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, PFN, Tuple *);
    static Tuple * __fastcall MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, PFN, Tuple *);
    static Tuple * __fastcall MakeTmpMbUnary(unsigned long, TupleType, Tuple *, Tuple *, PFN, Tuple *);
    static Tuple * __fastcall MakeIntConst(TupleType, __int64);
    static Tuple * __fastcall MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                            unsigned short, PFN, Tuple *);
    static Tuple * __fastcall Copy(Tuple *, tagMEMPOOL);
    static Tuple * __fastcall MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, tagSYM *,
                                        unsigned int, unsigned char);
    static Tuple * __fastcall MakeSwitch(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, PFN, Tuple *);
    static Tuple * __fastcall MakeCaseListNext(Tuple *, Tuple *, long, long, Tuple *);
    static Tuple * __fastcall MakeLabel(tagSYMBOL *);
    static Tuple * __fastcall ChangeToExtract(Tuple *);
    static void __fastcall Free(Tuple *);
    int field_38;
    int field_3c;
    int field_40;
    void __cdecl set_isGcPtrRef(unsigned char);
};

tagSYMBOL * __fastcall funcnewlabel(tagFUNC *);
Tuple * __fastcall RdrAddCvts(Tuple **, TupleType, Tuple **);
tagSYM * __fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
Tuple * __fastcall MSILGetTargetLabel(tagLABELOFFSETLIST *, unsigned int);

