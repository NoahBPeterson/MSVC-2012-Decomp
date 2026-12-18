// The instruction list. Offsets are read off the code of 17.00.61030; say in the pull request which function shows a new one.
#pragma once

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagPROBEINFO;
struct tagREGION;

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
    // 0x38..0x57: what the code of several objects reads there (globopt, vect, pogoopt). Where two pull requests
    // disagreed, the type here is the one every user compiles with.
    int field_38;
    int field_3c;                                   // a vectoriser record (vect.h), a label number (pogoopt), ...
    int field_40;
    int field_44;
    unsigned short field_48;                        // switched on by globopt/fold.cpp
    unsigned short field_4a;
    int field_4c;
    int field_50;
    int field_54;

    static Tuple *FindNextBB(Tuple *t, unsigned char kind);
    static Tuple *FindLeafPrev(Tuple *list, Tuple *leaf);
    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static Tuple *FindNextInstrSegment(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *InsertSrc2(Tuple *instr, Tuple *leaf);
    static void ClearLinenumbers(Tuple *first, Tuple *end);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *UnlinkDst(Tuple *t, Tuple *dst);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void Free(Tuple *t);
    static Tuple *FindNextInstrBB(Tuple *t);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static tagBLOCK *FindBlock(Tuple *t);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static tagSYMBOL *GetCallFeSym(Tuple *t);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                               void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeUnaryNoDst(unsigned long opcode, TupleType type, Tuple *t,
                                 void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeExcept(unsigned long code, TupleType type);
    static Tuple *Copy(Tuple *t, int pool);
    static Tuple *AppendSrc(Tuple *t, Tuple *a, Tuple *b);
    void set_isGcPtrRef(unsigned char v);
    static Tuple *InsertSrc1(Tuple *instr, Tuple *leaf);
    static int IsBeforeTup(Tuple *a, Tuple *b);
    static Tuple *FindAnAdjacentLabel(Tuple *t);
    static Tuple *FindPrevBB(Tuple *t, unsigned char kind);
    static Tuple *FindPrevPragmaEBB(Tuple *t);
    static Tuple *MakeProbeWithInfo(tagPROBEINFO *info);
    static unsigned char SkipPas(Tuple **p);

    // More of Tuple's own helpers, used by pogoopt.obj. Declarations only; no change to the layout above.
    static Tuple *FindPrevInstrBB(Tuple *t);
    static Tuple *FindNextLabelOrInstr(Tuple *t);
    static Tuple *FindNextOpcodeBB(Tuple *t, unsigned, unsigned);
    static Tuple *FindNextInstr(Tuple *t);
    static Tuple *FindPrevInstr(Tuple *t);
    static void MoveAfter(Tuple *where, Tuple *t);
    static void MoveBefore(Tuple *where, Tuple *t);
    static void InvertCBranch(Tuple *t);
    static void ReplaceBranchTarget(Tuple *t, Tuple *dest, int);
    static int HasBranchLabel(Tuple *t);
    static int HasFallThrough(Tuple *t);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static int ListUsesReg(Tuple *t, struct tagSYM *);

    // The makers of register and symbol operands, and the setter of a tuple's region: what ncolormd.obj calls to
    // put a physical register into the instruction stream. Declarations only, as above; the public names give the
    // signatures.
    static Tuple *MakeReg(unsigned long reg, TupleType type, tagSYM *a, tagSYM *b);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    void set_region(tagREGION *region);

    // What interf.obj calls to give a tuple the symbol sets of a PAS. Declarations only, as above.
    static Tuple *AppendSrcSymSet(Tuple *t, unsigned pas);
    static Tuple *AppendDstSymSet(Tuple *t, unsigned pas);

};
