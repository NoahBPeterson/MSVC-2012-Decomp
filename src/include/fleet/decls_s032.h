// src/cgintrin/decls.h as fleet session s032 wrote it; its files build with this one
// Declarations of the helpers that the files in src/cgintrin/ call.
#pragma once
#include "fleet/tuple_s032.h"
#include "context.h"
#include "access.h"

extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern TupleType g_103fa5e8;
extern TupleType g_103fa5ec;
extern TupleType g_103fa608;
extern unsigned g_103fa5c4 , g_103fa5c8, g_103fa5cc, g_103fa5e4;

struct tagSYM;
struct tagSYMBOL;

void CgiTransferPAS(Tuple *to, Tuple *from);
Tuple *LoMakeTmpVarReg(TupleType type);
int MscMoveFMA3Src3(Tuple *t, int);
Tuple *CgiGenIndirectionResult(Tuple *a, TupleType type, Tuple *b, int);
Tuple *CgiVmInstrGenerateDst(Tuple *instr, Tuple *result);
Tuple *CgiIncAddGS(Tuple *a, Tuple *b, Tuple *c, TupleType type);
