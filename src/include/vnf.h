// Declarations for the vect_vnf.obj routine names.
#pragma once
#include "func.h"
#include "tuple.h"


void __fastcall VNF_RepairDoLoops(tagFUNC *func);
Tuple *__fastcall VNF_TransformToTuple(tagFUNC *func, Tuple *t);
typedef Tuple *(__fastcall *VNFWalkCallback)(tagFUNC *, Tuple *);
void __fastcall VNF_WalkLoopsHelper(tagFUNC *func, Tuple *t, VNFWalkCallback callback);
void __fastcall GoptRebuildFlowGraph(tagFUNC *func, unsigned char rebuild);
void __fastcall VNF_SimpleDeadStores(tagFUNC *func);
void __fastcall SsaColor(tagFUNC *func);
void __fastcall GoptCleanUp(tagFUNC *func);
void __fastcall VNF_ConstructDoLoopGraph(tagFUNC *func, unsigned char);
void __fastcall VNF_InitStmtForm(tagFUNC *func);

Tuple *__fastcall sub_101ebd20(tagFUNC *, Tuple *);
Tuple *__fastcall sub_101ebc00(tagFUNC *, Tuple *);
