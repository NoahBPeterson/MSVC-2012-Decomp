// build: /O2
// Killing the values that an instruction's destinations may overwrite.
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

struct tagSYMBOL {
    char field_0[0x10];
    int field_10;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;                                 // 0x08
    unsigned char field_9;
    unsigned char field_a;
    char field_b;
    tagSYMBOL *symbol;                                  // 0x0c
    char field_10[0x34];
    unsigned char field_44;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

enum SSACLASS { SSACLASS_2 = 2 };
struct tagKillAct;
struct tagOPTRENAME {
    int state;                                          // 0x00, 3: killed
    int field_4;
    Tuple *leaf;                                        // 0x08
    int field_c[2];
    tagKillAct *killActions;                            // 0x14
    tagOPTRENAME *older;                                // 0x18
};
struct ThreadState {
    char field_0[0x11460];
    tagOPTRENAME **renames;                             // 0x11460, the top of the rename stacks, by number
    int field_11464;
    tagOPTRENAME **definitions;                         // 0x11468
    int field_1146c[3];
    tagBV *killed;                                      // 0x11478, the numbers that a store may kill
};
extern __declspec(thread) ThreadState tls_0;

unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
int ItfPartialInterf(Tuple *a, Tuple *b);
void SsaOptKillWith(tagKillAct *actions);
void SsaOptKillWithCall(Tuple *call, tagBLOCK *block, SSACLASS cls);
void SsaOptKillWithRegSet(Tuple *regSet, Tuple *t, tagBLOCK *block);
void SsaKillCurrentUnaliasedScalars(Tuple *leaf);

// Whether the leaf is a temporary or a variable nothing else can reach.
static __forceinline bool IsUnaliased(Tuple *leaf)
{
    if (NoCodeGenPass.value)
        return leaf->kind == 1 || leaf->kind == 2 && (leaf->sym->field_44 & 4);
    return leaf->kind == 1
        || leaf->kind == 2 && !leaf->sym->symbol->field_10
            && (leaf->sym->kind == 4 || leaf->sym->kind == 3 || leaf->sym->kind == 5 || leaf->sym->kind == 6)
            && (!(leaf->sym->field_9 & 2) || !(leaf->sym->field_a & 0x80));
}
// The same with the kinds in another order, as the original tests them the first time.
static __forceinline bool IsUnaliasedDst(Tuple *leaf)
{
    if (NoCodeGenPass.value)
        return leaf->kind == 1 || leaf->kind == 2 && (leaf->sym->field_44 & 4);
    return leaf->kind == 1
        || leaf->kind == 2 && !leaf->sym->symbol->field_10
            && (leaf->sym->kind == 3 || leaf->sym->kind == 4 || leaf->sym->kind == 5 || leaf->sym->kind == 6)
            && (!(leaf->sym->field_9 & 2) || !(leaf->sym->field_a & 0x80));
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

static __forceinline unsigned long NextBit(tagSBVNEXTPOS &pos)
{
    if (!pos.bits) {
        if (!pos.node)
            return ~0UL;
        pos.node = pos.node->next;
        if (!pos.node)
            return ~0UL;
        pos.bits = pos.node->bits;
    }
    unsigned long bit = GetNextSetPos(pos.bits);
    if (bit != ~0UL) {
        bit += pos.node->firstBit;
        pos.bits &= BIT_clear_masks[bit & 63];
    }
    return bit;
}

// The operand a renamed value was read from, through the instructions that only pass it on.
static __forceinline Tuple *ValueLeaf(tagOPTRENAME *top)
{
    Tuple *leaf = top->leaf;
    if (leaf->kind == 7) {
        tagOPTRENAME *value = (leaf->ud_link->flags & 8) ? tls_0.renames[leaf->field_28]
                                                         : tls_0.definitions[leaf->field_28];
        while (value && value->leaf->kind == 7)
            value = value->older;
        leaf = value->leaf;
    }
    return leaf;
}

// @ 0x100dc910 open 81%
void SsaOptKillReaching(Tuple *t, tagBLOCK *block, SSACLASS cls)
{
    if (t->kind == 0xe) {
        SsaOptKillWithCall(t, block, cls);
        return;
    }
    for (Tuple *dst = t->dst; dst; dst = dst->next) {
        if (cls == SSACLASS_2) {
            if (IsUnaliasedDst(dst))
                SsaKillCurrentUnaliasedScalars(dst);
            else if (dst->kind == 0xa)
                SsaOptKillWithRegSet(dst, t, block);
        }
        if (dst->kind == 6 || dst->kind == 0xb || dst->kind == 2 && !IsUnaliased(dst)) {
            tagSBVNEXTPOS pos;
            for (unsigned long i = SbvNextEx(tls_0.killed, &pos); i != ~0UL; i = NextBit(pos)) {
                tagOPTRENAME *top = tls_0.renames[i];
                if (top && top->state != 3 && ItfPartialInterf(dst, ValueLeaf(top))) {
                    top->state = 3;
                    if (top->killActions)
                        SsaOptKillWith(top->killActions);
                }
            }
        }
    }
}
