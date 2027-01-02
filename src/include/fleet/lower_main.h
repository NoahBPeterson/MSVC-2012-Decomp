// Declarations used by the lower.obj functions. Each source file is compiled on its own, so this
// snapshot of Tuple and its helpers is independent of the other fleet headers.
#pragma once
#include "tuple.h"

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagBV;
enum tagMEMPOOL { MP_HEAP = 0 };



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
extern const long long Opcode_dope[];
extern const unsigned char TupCCUnsigned[];
extern int g_100068e8[];
extern int g_100068d8[];
extern char g_1002bad4;                         // ??_7RegTuple@@6B@, the RegTuple vtable
