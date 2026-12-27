// Removes the four restricted registers from a function or funclet's usable set.
#include "tuple.h"
#include "context.h"
struct tagBV;
struct tagREGION {
    int field_0;
    unsigned kind;
};
struct RegInfo {
    char pad_0[0x598];
    unsigned long index;
    char pad_59c[0x640 - 0x59c];
};
struct FuncState {
    char pad_0[0x80];
    int field_80;
    int field_84;
    char pad_88[0xe4 - 0x88];
    unsigned flags;
};
void __fastcall SbvClrBit(tagBV *, unsigned long);

tagREGION *__fastcall RgnFindContainingFunclet(tagREGION *);

// @ 0x10069320 forced 0,8/1,2,3,4,5,6,7; reg t227 esi
void __fastcall NColMdTrimUseableRegisters(tagBV *bv, Tuple *t, Tuple *)
{
    FuncState *fn = ((FuncState *&)tlsContext.func);
    if (fn->field_84 == fn->field_80)
        return;
    if (!(fn->flags & 0x80000)) {
        unsigned kind = RgnFindContainingFunclet((tagREGION *)t->block)->kind;
        if (kind != 5 && kind != 6 && kind != 7 && kind != 8)
            return;
        SbvClrBit(bv, ((RegInfo *&)tlsContext.registers)[0].index);
    } else
        SbvClrBit(bv, ((RegInfo *&)tlsContext.registers)[0].index);
    SbvClrBit(bv, ((RegInfo *&)tlsContext.registers)[1].index);
    SbvClrBit(bv, ((RegInfo *&)tlsContext.registers)[2].index);
    SbvClrBit(bv, ((RegInfo *&)tlsContext.registers)[3].index);
}
