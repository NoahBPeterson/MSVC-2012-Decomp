// Adds up the code that known arguments save in a list of a callee's compares.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
#pragma pack(push, 1)
struct tagPARAMCMP {
    unsigned char condition;        // 0x00
    unsigned char known : 1;        // 0x01
    unsigned char isUnsigned : 1;
    unsigned char inLoop : 1;
    unsigned char inOuterLoop : 1;
    unsigned char param;            // 0x02
    int value;                      // 0x03
    char field_7[8];
    unsigned short falseBytes;      // 0x0f
    unsigned short trueBytes;       // 0x11
    unsigned short trueCount;       // 0x13
    unsigned short falseCount;      // 0x15
    tagPARAMCMP (*trueList)[];      // 0x17
    tagPARAMCMP (*falseList)[];     // 0x1b
};
#pragma pack(pop)
struct tagINLSAVINGS {
    unsigned long foldBytes;        // 0x00
    unsigned long numCmps;          // 0x04
    int field_8;
    unsigned long field_c;
    unsigned long loopCmps;         // 0x10
    unsigned long field_14[4];
    tagPARAMCMP *cmps[1];           // 0x24
};
int GoptIntCmpEval(__int64 a, __int64 b, int isUnsigned, unsigned size, unsigned char condition);
// The bytes, scaled by how often the code runs.
static __forceinline unsigned Scale(unsigned short bytes, unsigned long scale)
{
    if (bytes)
        return (unsigned short)(bytes * scale / 0xfffe);
    return 0;
}
// @ 0x10100f60 forced 0,21,1,2,3,4,6,8,9,10,12,17,18,19,20,13,14,16,15,5,7,11
void InlBenefitForScope(tagPARAMCMP (*list)[], unsigned long count, Tuple *args[], tagINLSAVINGS *savings, unsigned long scale)
{
    if (!count)
        return;
    tagPARAMCMP *compare = *list;
    do {
        Tuple *arg = args[compare->param];
        if (arg && compare->known) {
            savings->cmps[savings->numCmps++] = compare;
            if (compare->inOuterLoop)
                savings->loopCmps++;
            if (compare->inLoop)
                savings->loopCmps++;
            if (GoptIntCmpEval(arg->value, compare->value, compare->isUnsigned, (unsigned short)arg->type.bits & 0xfff, compare->condition)) {
                savings->foldBytes += Scale(compare->trueBytes, scale);
                InlBenefitForScope(compare->trueList, compare->trueCount, args, savings, scale);
            } else {
                savings->foldBytes += Scale(compare->falseBytes, scale);
                InlBenefitForScope(compare->falseList, compare->falseCount, args, savings, scale);
            }
        } else {
            InlBenefitForScope(compare->falseList, compare->falseCount, args, savings, scale);
            InlBenefitForScope(compare->trueList, compare->trueCount, args, savings, scale);
        }
        compare++;
    } while (--count);
}
