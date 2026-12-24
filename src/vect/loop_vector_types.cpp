// The vector types of the operands in a loop that was vectorised.
#include "loopinfo.h"

struct tagFUNC;

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern TupleType g_103e7368, g_103e736c, g_103e7370;    // the 8-byte vector types
extern __declspec(thread) int tls_1073c;                // 2: a profile is in use
extern __declspec(thread) int tls_1075c;

void __fastcall sub_1016e4d0(tagFUNC *func, Tuple *t, Tuple *original);

static __forceinline bool FitsXmm(const TupleType &type)
{
    _ReadWriteBarrier();        // each base type's test loads the size again
    return ((unsigned short)type.bits & 0xfff) <= 16;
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

// Gives the vector operands of a vectorised loop their instruction's type, and takes the stride from `original`.
// @ 0x1016e2e0 open
void __fastcall sub_1016e2e0(tagFUNC *func, Tuple *loop, Tuple *original)
{
    LoopInfo *info = InfoOf(loop);
    tagBLOCK *end = BlockOf(info->last);
    for (tagBLOCK *block = BlockOf(info->first); block != end; block = NextLoopBlock(block)) {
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
    if (tls_1073c == 2 && tls_1075c == 0)
        InfoOf(loop)->counts->count *= 2;
    InfoOf(loop)->stride = Tuple::Copy(InfoOf(original)->stride, MEMPOOL_0);
}
