// The vector types of the operands in a loop that was vectorised.
#include "loopinfo.h"
#include "context.h"

struct tagFUNC;

extern const TupleType g_103e7370;
extern const TupleType g_103e736c;
extern const TupleType g_103e7368;    // the 8-byte vector types

void __fastcall sub_1016e4d0(tagFUNC *func, Tuple *t, Tuple *original);

static __forceinline bool FitsXmm(const TupleType &type)
{
    // volatile: each base type's test loads the size again
    return (*(const volatile unsigned short *)&type.bits & 0xfff) <= 16;
}

// A type of at most 16 bytes?
static __forceinline bool IsNarrowVector(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned base = type.BaseType();
    return (base == 12 && FitsXmm(type)) || (base == 13 && FitsXmm(type)) || (base == 14 && FitsXmm(type));
}

// The block after `block` in a loop, as NextLoopBlock in loopinfo.h has it; that one reads the label through a member that moved.
static __forceinline tagBLOCK *NextLoopBlockOf(tagBLOCK *block)
{
    if (KindOf(PrevOf(block->end)) == 0x1f)
        return PrevOf(block->end)->next->blockOf;
    return block->next;
}

// Gives the vector operands of a vectorised loop their instruction's type, and takes the stride from `original`.
// @ 0x1016e2e0 forced 0,1,2,3,4,5,19,20,34,21,22,23,24,27,26,28,30,33,35,36,38,39,40,41,43,44,45,46,49,6,7,8,9,12,11,13,15,18,37,17/10,14,16,25,29,31,32,42,47,48; conv ?sub_1016e4d0@@YIXPAUtagFUNC@@PAVTuple@@1@Z dead=2; frame align pad
void __fastcall sub_1016e2e0(tagFUNC *func, Tuple *loop, Tuple *original)
{
    LoopInfo *info = InfoOf(loop);
    tagBLOCK *end = info->last->blockOf;
    for (tagBLOCK *block = info->first->blockOf; block != end; block = NextLoopBlockOf(block)) {
        Tuple *next, *stop = block->end;
        for (Tuple *t = block->start->next; t != stop; t = next) {
            next = t->next;
            if (t->flags & TUPLE_IS_INSTR) {
                for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
                    if (IsNarrowVector(leaf->type))
                        Tuple::ChangeLeafType(leaf, t->type);
                }
                for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
                    if (IsNarrowVector(leaf->type))
                        Tuple::ChangeLeafType(leaf, t->type);
                }
                if (t->opcode == 0x558 || t->opcode == 0x557)
                    sub_1016e4d0(func, t, original);
            }
        }
    }
    if (tlsContext.profileMode == 2 && tlsContext.tls_1075c == 0)
        InfoOf(loop)->counts->count *= 2;
    InfoOf(loop)->stride = Tuple::Copy(InfoOf(original)->stride, MEMPOOL_0);
}
