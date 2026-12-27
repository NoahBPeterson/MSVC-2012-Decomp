// src/cgintrin/decls.h as fleet session s032 wrote it; its files build with this one
// Declarations of the helpers that the files in src/cgintrin/ call.
#pragma once
#include "fleet/tuple_s032.h"

class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled { public: T value; operator T() const { return value; } };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern __declspec(thread) int tls_dcfc;
extern __declspec(thread) int tls_dcf4;
extern unsigned g_103fa5c4, g_103fa5c8, g_103fa5cc, g_103fa5e4, g_103fa5e8, g_103fa5ec, g_103fa608;

struct tagSYM;
struct tagSYMBOL;

void CgiTransferPAS(Tuple *to, Tuple *from);
Tuple *LoMakeTmpVarReg(TupleType type);
int MscMoveFMA3Src3(Tuple *t, int);
Tuple *CgiGenIndirectionResult(Tuple *a, TupleType type, Tuple *b, int);
Tuple *CgiVmInstrGenerateDst(Tuple *instr, Tuple *result);
Tuple *CgiIncAddGS(Tuple *a, Tuple *b, Tuple *c, TupleType type);
