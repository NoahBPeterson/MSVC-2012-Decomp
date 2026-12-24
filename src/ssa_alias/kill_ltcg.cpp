// build: ltcg
// Killing the values reaching a call.
#include "tuple.h"
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_clear_masks[];

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;                             // 0x00
    BitWord bits;                                       // 0x04
    tagSBV *next;                                       // 0x0c
};

struct tagSBVNEXTPOS {
    tagSBV *node;                                       // 0x00
    BitWord bits;                                       // 0x04, the bits of the node not visited yet
};
#pragma pack(pop)

enum SSACLASS { SSACLASS_2 = 2 };

struct tagOPTRENAME {
    int state;                                          // 0x00, 3: killed
    int field_4[4];                                     // 0x04
    struct tagKillAct *killActions;                            // 0x14
};

struct tagKillAct {
    tagOPTRENAME *target;                               // 0x00
    tagKillAct *next;                                   // 0x04
};

// This file's link places the thread state at +0x30. Re-read the rename
// stacks on every iteration, as the original does after a recursive kill.
struct tagSYM { char field_0[0x64]; };
struct SsaKillObject { int state; };

struct ThreadState {
    char field_30[0x113f4 - 0x30];
    tagSYM *registers;
    char field_113f8[0x11460 - 0x113f8];
    tagOPTRENAME **volatile renames;
    SsaKillObject **killObjects;
    char field_11468[0x10];
    tagBV *killed;
};
extern __declspec(thread) ThreadState tls_30;

unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
int SsaOptHshRegOrUnaliasedSym(tagSYM *);

// The two callees from peepholes.cpp let LTCG see that only the register
// set argument survives in the call from SsaOptKillWithCall.
__declspec(noinline) void SsaOptKillRegSetElement(tagSYM *sym, Tuple *, Tuple *, tagBLOCK *)
{
    SsaKillObject *obj = tls_30.killObjects[SsaOptHshRegOrUnaliasedSym(sym)];
    if (obj)
        obj->state = 3;
}

__declspec(noinline) void SsaOptKillWithRegSet(Tuple *regSet, Tuple *call, tagBLOCK *block)
{
    tagSBVNEXTPOS pos;
    unsigned long i = SbvNextEx((tagBV *)regSet->sym, &pos);
    while (i != ~0UL) {
        SsaOptKillRegSetElement(&tls_30.registers[i], regSet, call, block);
        i = SbvNextEx(0, &pos);
    }
}

// Its own code is in peepholes.cpp; here it tells the link which registers a call of it leaves alone.
__declspec(noinline) void SsaOptKillWith(tagKillAct *actions)
{
    while (actions) {
        tagOPTRENAME *top = actions->target;
        if (!top || top->state == 3)
            return;
        top->state = 3;
        if (top->killActions)
            SsaOptKillWith(top->killActions);
        actions = actions->next;
    }
}

static __forceinline unsigned long GetNextSetPos(BitWord bits)
{
    unsigned long word = (unsigned long)bits;
    unsigned long base;
    if (word) {
        base = 0;
    } else {
        word = (unsigned long)(bits >> 32);
        base = 32;
    }
    unsigned long pos;
    if (_BitScanForward(&pos, word))
        return pos + base;
    return ~0UL;
}

static __forceinline unsigned long NextBit(tagSBV *&node, BitWord &bits)
{
    if (!bits) {
        if (!node)
            return ~0UL;
        node = node->next;
        if (!node)
            return ~0UL;
        bits = node->bits;
    }
    unsigned long bit = GetNextSetPos(bits);
    if (bit != ~0UL) {
        bit += node->firstBit;
        bits &= BIT_clear_masks[bit & 63];
    }
    return bit;
}

// @ 0x10188670 open 85% layout: the original jumps back to the shared sentinel check and puts the register-set walk in a cold block
void SsaOptKillWithCall(Tuple *call, tagBLOCK *block, SSACLASS cls)
{
    if (cls == SSACLASS_2) {
        for (Tuple *dst = call->dst; dst; dst = dst->next) {
            if (dst->kind == 0xa)
                SsaOptKillWithRegSet(dst, call, block);
        }
    }
    tagSBVNEXTPOS pos;
    unsigned long i = SbvNextEx(tls_30.killed, &pos);
    if (i == ~0UL)
        return;
    tagSBV *node = pos.node;
    BitWord bits = pos.bits;
    do {
        tagOPTRENAME *top = tls_30.renames[i];
        if (top && top->state != 3) {
            top->state = 3;
            if (top->killActions)
                SsaOptKillWith(top->killActions);
        }
        i = NextBit(node, bits);
    } while (i != ~0UL);
}
