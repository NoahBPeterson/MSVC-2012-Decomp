// Lists which source of the instruction must share its destination's register, and gives how many pairs there are.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct LOOPEQS {
    int dst;
    int src;
};
extern const __int64 Opcode_dope[];
static __forceinline bool IsPaired(unsigned opcode)
{
    if (opcode == 0x126)
        return true;
    if (opcode <= 0x2b1)
        return false;
    if (opcode <= 0x2b3)
        return true;
    return false;
}
// @ 0x10196860 forced 0,1,2,4,5,8,3,6,7,9,10
int LoMdGetOpeqPairs(Tuple *t, LOOPEQS *pairs)
{
    unsigned opcode = t->opcode;
    if (Opcode_dope[opcode] & 0x40) {
        if (opcode >= 0x22) {
            if (opcode <= 0x31) {
                pairs->dst = 1;
                pairs->src = 3;
                return 1;
            }
            if (IsPaired(opcode)) {
                pairs[0].dst = 1;
                pairs[0].src = 1;
                pairs[1].dst = 2;
                pairs[1].src = 2;
                return 2;
            }
        }
        pairs->dst = 1;
        pairs->src = 1;
        return 1;
    }
    return 0;
}
