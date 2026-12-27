// src/include/pogomd.h as fleet session s063 wrote it; its files build with this one
// Declarations for the machine-probe (PGO) lowering object. Nothing here changes the layout of a shared type.
#pragma once
#include "fleet/tuple_s063.h"

struct tagBV { int field_0; unsigned char field_4; };
struct tagFUNCBody { char pad[0x1c]; Tuple *first; };
struct tagFUNC { char pad[8]; struct { tagFUNCBody *body; } *field_8; };
struct tagREGION;
struct tagSYM;
struct tagSYMBOL;
struct tagPOGOVALUETEMPLATE;
struct tagPROBEINFO {
    char pad0[0x14];
    unsigned char cc;
    unsigned char inverse;
    unsigned short flags;
    char pad18[8];
    __int64 first;
    __int64 second;
};
struct BranchCounts { char pad[0xd0]; __int64 value; };
struct tagPOGOVALUETEMPLATE { int field_0; };

enum POGOBRANCHTYPE { PogoBranchDefault, PogoBranchTaken, PogoBranchNotTaken, PogoBranchOther };
enum POGOBRANCHSTATUS { PogoBranchStatusDefault, PogoBranchStatusKnown, PogoBranchStatusUnknown };
enum POGO_VECTOR_ENUM { PogoVectorNone = 0, PogoVectorXmm = 1, PogoVectorYmm = 2, PogoVectorZmm = 3 };
enum POGOCALLPROBETYPES { PogoCallBefore, PogoCallAfter };

extern const unsigned SymAddressOpcode[];
extern const unsigned SymExtractOpcode[];

extern TupleType g_103fa294;
extern TupleType g_103fa298;
extern TupleType g_103fa29c;
extern TupleType g_103fa2a0;
extern unsigned g_103fa2a8;
extern unsigned g_10021b5c[];

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_10734;
extern __declspec(thread) int tls_107f4;
extern __declspec(thread) char *tls_107e8;
extern __declspec(thread) char *tls_113f4;
extern __declspec(thread) char *tls_113ec;
extern __declspec(thread) tagBV *tls_119dc;

int __fastcall PogoIsLocalUnwind(Tuple *t);
int __fastcall PogoBranchInverted(Tuple *t);
tagPROBEINFO *__fastcall PogoSetBranchInfo(Tuple *t, POGOBRANCHTYPE type, unsigned count);
void __fastcall PogoSetBranchStatusDammit(tagPROBEINFO *info, POGOBRANCHSTATUS status);
tagSYMBOL *__fastcall PogoEmitTemplateData(tagPOGOVALUETEMPLATE *templ);
void __fastcall PogoMdLowerSimpleProbe(Tuple *a, Tuple *b);
void __fastcall PogoMdGenProbeCall(Tuple *a, Tuple *b, Tuple *c, POGO_VECTOR_ENUM v);
void __fastcall PogoMdPassProbeCookie(Tuple *a, Tuple *b);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
unsigned long __fastcall MapOpcode(unsigned long op);
int __fastcall csize(tagFUNC *func, Tuple *t);
Tuple *__fastcall SzoRetypeLeaf(Tuple *a, Tuple *b, TupleType type, int n);
void __fastcall LoFinalXorRegReg(Tuple *t, int n);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *sym);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long n, long off);
unsigned long __fastcall LoMOVorLEA(Tuple *t);
tagSYMBOL *__fastcall libentry(const char *name, int type, unsigned long flags);
unsigned __cdecl __allmul(unsigned a, unsigned b, unsigned c, unsigned d);
