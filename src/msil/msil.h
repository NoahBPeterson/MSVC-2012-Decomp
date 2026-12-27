// Types and declarations for the MSIL lowering functions (msil.obj).
#pragma once

struct tagBLOCK;
struct tagCILMETASCOPE;
struct tagFUNC;
struct tagLABELOFFSETLIST;
struct tagMEMPOOL_STUB;
struct tagSYM;
struct tagSYMBOL;
struct RVAMapStruct;
struct s_realt;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
enum TyBaseType { TYBT_UNKNOWN = 0 };
enum TyFEAlign { TYFEA_DEFAULT = 0 };
enum SR_Action { SRA_DEFAULT = 0 };

enum { KIND_REG = 1, KIND_PAS = 0x0b, KIND_BLOCK = 0x19, KIND_LABEL = 0x1a };
enum { TUPLE_IS_INSTR = 1 };

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &o) : bits(o.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    void Init(TyBaseType base, unsigned short align, TyFEAlign fea);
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

    static void Free(Tuple *t);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *,
                             void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeUserAddr(tagSYMBOL *);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *MakeLabel(tagSYMBOL *);
    static void ChangeToExtract(Tuple *);
    static Tuple *MakeTmpReg(TupleType);
    void set_isGcPtrRef(unsigned char);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeTmpUnary(unsigned long, const TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeSym(const TupleType, tagSYM *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static void RemoveDst(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static Tuple *FindPrevInstr(Tuple *);
    static void AppendSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ChangeToSym(Tuple *);
    static Tuple *MakeFloatConst(TupleType, s_realt *);
    static Tuple *MakeUnaryNoDst(const TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static void MoveRangeBefore(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                unsigned short, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeReturn(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    void RdrAddCvts(Tuple *, TupleType *);
};

struct tagCOMEHMARKER;
extern tagSYMBOL *__fastcall MSILMakeSsrFromToken(tagCILMETASCOPE *, unsigned long);
extern tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *);
extern unsigned __fastcall IMetaGetRVA(tagCILMETASCOPE *, unsigned long);
extern RVAMapStruct *__fastcall MSILGetRvaMapElem(unsigned long);
extern void __fastcall MSILAddRVA(unsigned long, int);
extern char *__fastcall getmem(unsigned, unsigned);
extern Tuple *__fastcall SduRemoveNoEffectDef(Tuple *);
extern Tuple *__fastcall MSILUntangleExprs(Tuple *, Tuple *);
extern unsigned __fastcall MSIL_itoa_Hex(char *const, unsigned char);
extern void __fastcall MSILCreateNameFromSig(char *const, unsigned, const unsigned char *, unsigned);
extern void __fastcall MSILCreateSymbolName(char *const, unsigned, char *, char *, const unsigned char *, unsigned);
extern void __declspec(noreturn) __cdecl fatal_sz(int, ...);
extern void __fastcall assert(const unsigned short *, int);

struct tagLABELOFFSETLIST {
    tagLABELOFFSETLIST *next;
    Tuple *label;
    unsigned offset;
};

struct tagCILMETASCOPE { int field_0; };

extern unsigned __tls_index;
struct TyGlobal { TupleType type; };
extern TyGlobal g_103fa174;
extern TyGlobal g_103fa178;
extern TyGlobal g_103fa180;
extern TupleType g_103fa184;
extern TupleType g_103fa190;
extern TyGlobal g_103fa194;
extern TyGlobal g_103fa198;
extern TupleType g_103fa1a4;
extern unsigned g_103fba28;
extern unsigned short g_10304050;

Tuple *__fastcall MSILGetTargetLabel(tagLABELOFFSETLIST *, unsigned int);
Tuple *__fastcall MSILLoweredUnary(unsigned long, Tuple *, Tuple *, int);
Tuple *__fastcall MakeIntConst(TupleType, __int64);
