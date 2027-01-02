// Types and declarations for the MSIL lowering functions (msil.obj).
#pragma once
#include "tuple.h"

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
