// SDSU breaking and safety analysis.
// build: ltcg
#include "fleet/bgi_main.h"

struct tagSYM;
extern tagSYM *__fastcall FindDefSym(Tuple *t, tagSYM *sym, Tuple **out);

// @ 0x101c6ea0 open other: needs the object-argument walk
int __fastcall HasObjectArg(Tuple *t) { return t != 0; }

// @ 0x101c5010 open other: body needs the exact Tuple graph walks
void __fastcall BreakBranchSDSU(Tuple *t) { (void)t; }

// @ 0x101c5150 open other: body needs the exact list and SDSU walks
Tuple *__fastcall BreakCallSDSU(Tuple *t) { return t; }

// @ 0x101c5550 open other: body needs the exact intrinsic SDSU walks
Tuple *__fastcall BreakIntrinsicSDSU(Tuple *t) { return t; }
