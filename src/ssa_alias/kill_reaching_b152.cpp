// build: ltcg /O2
// Killing the values that an instruction's destinations may overwrite.
#include "tuple.h"
#include <intrin.h>
#pragma intrinsic(_BitScanForward, _ReadWriteBarrier)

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
struct tagOPTRENAME;
struct tagKillAct {
    tagOPTRENAME *target;                               // 0x00
    tagKillAct *next;                                   // 0x04
};
struct tagOPTRENAME {
    int state;                                          // 0x00, 3: killed
    int field_4;
    Tuple *leaf;                                        // 0x08
    int field_c[2];
    tagKillAct *killActions;                            // 0x14
    tagOPTRENAME *older;                                // 0x18
};
struct ThreadState {
    char field_50[0x11460 - 0x50];                      // 0x50, where the file's own link puts it
    tagOPTRENAME ** renames;                             // 0x11460, the top of the rename stacks, by number
    int field_11464;
    tagOPTRENAME **definitions;                         // 0x11468
    int field_1146c[3];
    tagBV *killed;                                      // 0x11478, the numbers that a store may kill
};
extern __declspec(thread) ThreadState tls_50;

int ItfPartialInterf(Tuple *a, Tuple *b);
void SsaOptKillWithCall(Tuple *call, tagBLOCK *block, SSACLASS cls);
void SsaKillCurrentUnaliasedScalars(Tuple *leaf);

// The assumption keeps the kind in a register for the comparison.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// The assumption keeps the compiler from using what it knows of the kind after the comparison.
static __forceinline bool IsKind(unsigned char kind, int wanted)
{
    unsigned char copy = kind;
    __assume(copy <= 0x7f);
    return copy == wanted;
}

// Whether the leaf is a temporary or a variable nothing else can reach.
static __forceinline bool IsUnaliased(Tuple *leaf)
{
    if (NoCodeGenPass.value)
        return leaf->kind == 1 || leaf->kind == 2 && (leaf->sym->field_44 & 4);
    if (leaf->kind == 1)
        return true;
    if (leaf->kind != 2)
        return false;
    tagSYM *sym = leaf->sym;
    if (sym->symbol->field_10)
        return false;
    // volatile: the original compares the kind in memory each time.
    volatile unsigned char *kind = &sym->kind;
    return (*kind == 4 || *kind == 3 || *kind == 5 || *kind == 6) && (!(sym->field_9 & 2) || !(sym->field_a & 0x80));
}
// The same with the kinds in another order, as the original tests them the first time.
static __forceinline bool IsUnaliasedDst(Tuple *leaf)
{
    if (NoCodeGenPass.value)
        return leaf->kind == 1 || leaf->kind == 2 && (leaf->sym->field_44 & 4);
    if (leaf->kind == 1)
        return true;
    if (leaf->kind != 2)
        return false;
    tagSYM *variable = leaf->sym;
    if (variable->symbol->field_10)
        return false;
    // volatile: the original compares the kind in memory each time.
    volatile unsigned char *kind = &variable->kind;
    return (*kind == 3 || *kind == 4 || *kind == 5 || *kind == 6) && (!(variable->field_9 & 2) || !(variable->field_a & 0x80));
}

// Goes on to the next node when the bits of this one are used up.
static __forceinline bool AtNode(tagSBVNEXTPOS *pos)
{
    if (!pos->bits) {
        if (!pos->node)
            return false;
        pos->node = pos->node->next;
        if (!pos->node)
            return false;
        BitWord bits = pos->node->bits;
        pos->bits = bits;
    }
    return true;
}

static __forceinline unsigned long NextInSet(tagSBVNEXTPOS *pos)
{
    if (AtNode(pos)) {
        unsigned long word, base;
        if ((unsigned long)pos->bits) {
            base = 0;
            word = (unsigned long)pos->bits;
        } else {
            base = 32;
            word = (unsigned long)(pos->bits >> 32);
        }
        unsigned long bit;
        if (_BitScanForward(&bit, word)) {
            bit += base;
            unsigned long number = pos->node->firstBit;
            number += bit;
            pos->bits &= BIT_clear_masks[number & 63];
            return number;
        }
    }
    return ~0UL;
}

// The bodies of three callees stand here because the original's link knew what they leave alone: SbvNextEx keeps no
// pointer to the position, SsaOptKillWithRegSet reads only its first argument.
__declspec(noinline) unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = *(tagSBV **)bv;
        if (pos->node)
            pos->bits = pos->node->bits;
        else
            pos->bits = 0;
    }
    return NextInSet(pos);
}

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

__declspec(noinline) void SsaOptKillWithRegSet(Tuple *regSet, Tuple *, tagBLOCK *)
{
    tagSBVNEXTPOS pos;
    for (unsigned long i = SbvNextEx((tagBV *)regSet->sym, &pos); i != ~0UL; i = NextInSet(&pos)) {
        tagOPTRENAME *top = tls_50.definitions[i];
        if (top && top->state != 3) {
            top->state = 3;
            if (top->killActions)
                SsaOptKillWith(top->killActions);
        }
    }
}

// The operand a renamed value was read from, through the instructions that only pass it on.
static __forceinline Tuple *ValueLeaf(tagOPTRENAME *top)
{
    Tuple *leaf = top->leaf;
    if (leaf->kind == 7) {
        Tuple *instr = leaf->ud_link;
        int number = leaf->field_28;
        // Through a pointer: with tls_50 named twice the two loads of the tables share more than in the original.
        ThreadState *state = &tls_50;
        tagOPTRENAME **table = (instr->flags & 8) ? state->renames : state->definitions;
        tagOPTRENAME *value = table[number];
        while (value && KindOf(value->leaf) == 7)
            value = value->older;
        leaf = value->leaf;
    }
    return leaf;
}

// @ 0x100dc910 forced 0,1,2,3,4,55,56,33,34,57,62,63,64,65,69,70,71,5,6,7,8,9,10,12,18,19,20,21,15,16,37,35,22,13,23,14,66,67,68,25,26,27,29,30,31,28,11,36,24,17,32/38,39,40,41,42,54,43,44,45,46,47,48,49,50,51,52,53,58,59,60,61; frame align pad; counts entry=1000 fill L2=90/10 L6=20/80 @15=0 @16=100 L7=100/0 L14#1=100/0 L17=0/100 @75=50 @76=50 L19#1=1/99 L19#3=5/95 L21=100/0; reg _pos$1 edx; reg _value$1 ecx; prio _pos$3 first; prio _pos$2 first; prio _dst$1 first; reg __tls_index$1 ebx; recalcload t689 off; order 6 2 < 1
void SsaOptKillReaching(Tuple *t, tagBLOCK *block, SSACLASS cls)
{
    if (KindOf(t) == 0xe) {
        SsaOptKillWithCall(t, block, cls);
        return;
    }
    for (Tuple *dst = t->dst; dst; dst = dst->next) {
        if (cls == SSACLASS_2) {
            unsigned char kind = dst->kind;
            if (IsUnaliasedDst(dst))
                SsaKillCurrentUnaliasedScalars(dst);
            else if (kind == 0xa)
                SsaOptKillWithRegSet(dst, t, block);
        }
        if (dst->kind == 6 || dst->kind == 0xb || IsKind(dst->kind, 2) && !IsUnaliased(dst)) {
            tagSBVNEXTPOS pos;
            // The barrier keeps the end test one place that every path of NextInSet comes to.
            for (unsigned long i = SbvNextEx(tls_50.killed, &pos); i != ~0UL; i = NextInSet(&pos), _ReadWriteBarrier()) {
                tagOPTRENAME *top = tls_50.renames[i];
                if (top && top->state != 3 && ItfPartialInterf(dst, ValueLeaf(top))) {
                    top->state = 3;
                    if (top->killActions)
                        SsaOptKillWith(top->killActions);
                }
            }
        }
    }
}
