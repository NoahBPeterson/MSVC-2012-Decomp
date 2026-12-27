// Lowering: correcting the condition code of a conditional branch.
// This file declares its own Tuple to give the static callee its public name.
#include "context.h"
extern const int TupCCEncode[];
extern const unsigned long MdCCToReg[];
struct tagSYM;

class Tuple {
public:
    void *vtable;           // 0
    Tuple *next;            // 4
    int opcode;             // 8
    unsigned char kind, flags, field_e, condition;   // 0xc
    unsigned type;          // 0x10
    int field_14;           // 0x14
    Tuple *prev;            // 0x18
    void *block;            // 0x1c
    unsigned short line, field_22;   // 0x20
    tagSYM *sym;            // 0x24
    tagSYM *reg;            // 0x28

    static Tuple *__fastcall FindSrcRegInterf(Tuple *t, tagSYM *sym);
};

// @ 0x10081d20 exact
void __fastcall LoCorrectCBranch(Tuple *t, unsigned char cc)
{
    Tuple *src = Tuple::FindSrcRegInterf(t, (tagSYM *)(((char *&)tlsContext.registers) + 0x89e4));
    int reg = MdCCToReg[TupCCEncode[cc]];
    src->reg = (tagSYM *)(((char *&)tlsContext.registers) + reg * 0x64);
}
