// Questions about a function's frame after lowering.
#include "func.h"
class Tuple;


// @ 0x1016d920 exact
bool StackHasOnlyArgumentArea(tagFUNC *func)
{
    return ((func->argumentArea + 0xf) & ~0xf) + 8 == func->frameSize;
}

// The symbol a frame operand refers to, as far as GetArgAreaOffset reads it.
struct FrameSym { int field_0[6]; long offset; };
struct FrameSymRef { int field_0; FrameSym *sym; };
struct FrameLeafInfo { int field_0[3]; FrameSymRef *ref; };
struct FrameLeaf { char pad_0[0x24]; FrameLeafInfo *info; };
struct FuncFrame {
    char pad_0[0x70];
    long frameSize;
    char pad_74[0xa8 - 0x74];
    long savedArea;
};

// @ 0x1016db80 exact
long GetArgAreaOffset(tagFUNC *func, Tuple *leaf)
{
    FuncFrame *f = (FuncFrame *)func;
    return ((FrameLeaf *)leaf)->info->ref->sym->offset - f->savedArea - f->frameSize - 8;
}
