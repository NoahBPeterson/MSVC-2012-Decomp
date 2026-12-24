// Local declarations for the fgopt.obj decision routines.  The compiler's internal records are known only from
// the code that reads them, so member names are inferred; the public function names and their mangled types are
// exactly those of c2.dll 17.00.61030.
#pragma once
#include "tuple.h"

struct tagFUNC;
struct tagBLOCK;
struct tagSYM;
struct tagSYMBOL;
struct tagDAGGRAPH;
struct tagDAGNODE;
struct tagGRAPH;
struct tagGRAPHEDGE;
struct tagGRAPHNODE;
struct tagARC;

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_10734;
extern __declspec(thread) int tls_1077c;
extern __declspec(thread) int tls_dccc;
extern __declspec(thread) int tls_dc50;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) int tls_dd24;
extern __declspec(thread) int tls_dc60;
extern __declspec(thread) int tls_10748;
extern __declspec(thread) int tls_107fc;
extern __declspec(thread) int tls_dca8;
class ValidateNoWorkerWrite;
// A global that only the main thread writes; read through its conversion.
template <class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// Free helpers (the public names fix the signatures).
int  __fastcall MdmCanShrinkWrap(tagFUNC *f);
unsigned char __fastcall FgMdInstrsMatch(Tuple *a, Tuple *b);
void __fastcall FgMergeInterferenceInfo(Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *e);
void __fastcall FgRelocateLabelsForMerge(Tuple *a, Tuple *b, Tuple *c, Tuple *d, unsigned long e, int f);
void __fastcall FgRemoveDeadRelocatedLabels();
void __fastcall PogoFgFixMerge(Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *e);
int  __fastcall PogoOptExtendCodesegAfterTuple(Tuple *t);
void __fastcall PogoFgSetSegmentLoc(tagFUNC *f);
tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall MakeLabel(tagSYMBOL *sym);
Tuple *__fastcall FgSkipExceptBlock(Tuple *t);
unsigned char __fastcall AreSameFinalLeaf(Tuple *a, Tuple *b);
int  __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
void __fastcall FgRemoveBranch(Tuple *t);
void __fastcall FgJumpInvert(tagBLOCK *a, tagBLOCK *b, tagFUNC *f);
void __fastcall FgMergeBlock(tagFUNC *f, tagBLOCK *a, tagBLOCK *b);
void __fastcall FgAddArc(tagARC *a, tagFUNC *f, tagBLOCK *b, tagBLOCK *c);
void __fastcall FgRemoveDeadCodeBeforeBranch(Tuple *t);
unsigned __fastcall FgRemoveDeadCodeAfterBranchOrReturn(tagFUNC *f, Tuple *t);
int  __fastcall FgFixInvertedBranches(Tuple *t);
void __fastcall FgInvertAndSwapBranches(Tuple *a, Tuple *b);
int  __fastcall FgCantCoalesceLabel(Tuple *t);
void __fastcall FgCoalesceLabelGroup(Tuple *a, Tuple *b);
void __fastcall FgCoalesceLabelGroupBlks(Tuple *a, Tuple *b, tagFUNC *f);
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *a, tagGRAPHNODE *b);
void __fastcall GrDeleteEdge(tagGRAPH *g, tagGRAPHEDGE *e);
Tuple *__fastcall FgMakeGoto(Tuple *a, Tuple *b, Tuple *c);
int  __fastcall FgRemoveJumpToNextInstr(Tuple *t, Tuple **out);
int  __fastcall FgTailMergeWithoutCheck(Tuple *a, Tuple *b);
int  __fastcall LoCheckCallRetToJmp(Tuple *a, tagFUNC *f, Tuple *b, Tuple **c, Tuple ***d);
void __fastcall PogoTupCondToUncondBranch(Tuple *t, int flag);
int  __fastcall csize(tagFUNC *f, Tuple *t);
unsigned long __fastcall MapOpcode(unsigned long op);
void __fastcall RemoveSwitch(Tuple *t);
Tuple *__fastcall FgCanMoveCode(Tuple *a, Tuple *b, Tuple *c, tagFUNC *f);
void __fastcall sub_10178a20();
