// Declarations used by the lower.obj functions. Each source file is compiled on its own, so this
// snapshot of Tuple and its helpers is independent of the other fleet headers.
#pragma once

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagBV;
enum tagMEMPOOL { MP_HEAP = 0 };

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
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
    union { Tuple *prev; Tuple *ud_link; };
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    union { int field_28; tagSYM *reg; };
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    union { int field_3c; int condSetterList; };
    int field_40;
    int field_44;
    union { unsigned short field_48; unsigned short intrinNum; };
    unsigned short field_4a;
    int field_4c;
    int field_50;
    int field_54;

private:
    static void * __fastcall operator new(unsigned n, tagMEMPOOL pool);
public:
    static Tuple * __fastcall Allocate(unsigned n, tagMEMPOOL pool) {
        return (Tuple *)Tuple::operator new(n, pool);
    }
    static Tuple * __fastcall MakePhysReg(unsigned long reg, TupleType type);
    static Tuple * __fastcall MakeBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                                         void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple * __fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                        void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple * __fastcall MakeReg(unsigned long opcode, TupleType type, tagSYM *a, tagSYM *b);
    static Tuple * __fastcall AppendDst(Tuple *instr, Tuple *dst);
    static Tuple * __fastcall ReplaceSrc(Tuple *instr, Tuple *a, Tuple *b);
    static Tuple * __fastcall ReplaceSrcMemOpt(Tuple *instr, Tuple *a, Tuple *b);
    static Tuple * __fastcall ChangeToReg(Tuple *t, Tuple *where, tagSYM *reg);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static Tuple * __fastcall FindNext(Tuple *t, unsigned char kind);
};

tagSYM * __fastcall SymMakeTmpVar(TupleType type);
unsigned long __fastcall MapOpcode(unsigned long op);
int __fastcall LoIsAlignedLoadCandidate(Tuple *t);
Tuple * __fastcall LoMdLoadOprToReg(Tuple *instr, Tuple *opr);
int __fastcall LoDivBody(Tuple *t, Tuple **out);
tagSYM * __fastcall RegGetSubReg(tagSYM *reg, tagSYM *scratch, int regno, int sub);
void __fastcall LoMakeCmpAdjacent(Tuple *a, Tuple *b);
void __fastcall FindNext(tagFUNC *fn, unsigned char kind);
unsigned __fastcall LoFindArgReg();

extern "C" unsigned __int64 __fastcall allshl(unsigned __int64 value, unsigned char shift);

extern unsigned long __tls_index;

extern TupleType g_103fa7b8;
extern TupleType g_103fa6fc;
extern signed char g_10006909[];
extern const long long Opcode_dope[];
extern const unsigned char TupCCUnsigned[];
extern int g_100068e8[];
extern int g_100068d8[];
extern char g_1002bad4;                         // ??_7RegTuple@@6B@, the RegTuple vtable
