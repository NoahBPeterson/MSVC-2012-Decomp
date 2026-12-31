// Replaces a destination operand and brings the volatile memory sets of the instruction up to date.
#include "tuple.h"
#include "context.h"
struct tagSYM { char field_0[12]; tagSYM *base; char field_10[16]; int number; long size, offset; };
class BottomUpInformation {
};
struct CallSummary { char field_0[0x50]; BottomUpInformation bottomUp; };
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char storage;
    char field_35[2];
    Tuple *label;
    unsigned bits;
    char field_3f[0x19];
    CallSummary *info;
    unsigned field_5c;
};
#pragma pack(pop)
// @ 0x101a2440 forced 0,1,2,3,5,8,10,4/6,7,9; frame align pad
Tuple *Tuple::ReplaceDstVolatile(Tuple *t, Tuple *old, int, Tuple *dst, int)
{
    if (((int &)tlsContext.aliasSym)) {
        int oldVolatile = HasVolatile(old);
        int newVolatile = HasVolatile(dst);
        ReplaceDst(t, old, dst);
        if (HasVolatile(t)) {
            if (newVolatile)
                AddVolatilePAS(t, 0, AppendSrcSymSet);
            else
                RemoveVolatilePASes(t, 1);
            AddVolatilePAS(t, 0, AppendDstSymSet);
        } else {
            RemoveVolatilePASes(t, 0);
            if (oldVolatile)
                RemoveVolatilePASes(t, 1);
        }
        return dst;
    }
    return ReplaceDst(t, old, dst);
}
