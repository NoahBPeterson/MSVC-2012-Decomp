// build: ltcg
#include "fleet/p2dpc_s016.h"

// The whole-program link knows that the two class tests (p2dpc.obj helpers, not yet matched: 0x102347e0, 0x102348f0)
// leave edx alone, so the opcode stays in edx over both calls. The bodies below stand in for them: they read the
// intrinsic's class from its attribute record and touch only eax and ecx.
struct IntrinsicAttrs {
    unsigned flags;                                 // bits 0..3: the class
    char field_4[0x14];
};
extern IntrinsicAttrs Intrin_attrs[];

__declspec(noinline) int __fastcall sub_102347e0(unsigned short op)
{
    return (Intrin_attrs[op].flags & 0xf) == 9;
}

__declspec(noinline) int __fastcall sub_102348f0(unsigned short op)
{
    unsigned cls = Intrin_attrs[op].flags & 0xf;
    return cls == 0xa || cls == 0xb;
}

// @ 0x10234920 exact
int IsDPWrappedIntrinsic(Tuple *t)
{
    int result = 0;
    if ((unsigned char)t->kind == 0x12) {
        unsigned short op = *(unsigned short *)((char *)t + 0x48);
        if ((sub_102347e0(op) || sub_102348f0(op)) &&
            op != 0x985 && op != 0x985 - 0x21 && op != 0x953)
            result = 1;
    }
    return result;
}
