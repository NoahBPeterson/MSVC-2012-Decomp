// Lowering: correcting the condition code of a conditional branch.
// This file declares its own Tuple to give the static callee its public name.
#include "tuple.h"
#include "context.h"
extern const int TupCCEncode[];
extern const unsigned long MdCCToReg[];
struct tagSYM;


// @ 0x10081d20 exact
void __fastcall LoCorrectCBranch(Tuple *t, unsigned char cc)
{
    Tuple *src = Tuple::FindSrcRegInterf(t, (tagSYM *)(((char *&)tlsContext.registers) + 0x89e4));
    int reg = MdCCToReg[TupCCEncode[cc]];
    src->reg = (tagSYM *)(((char *&)tlsContext.registers) + reg * 0x64);
}
