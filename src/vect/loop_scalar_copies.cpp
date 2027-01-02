// A vector temporary for each invariant value that a loop reads from a structure.
#include "loopinfo.h"
#include <map>
#include <utility>
#include "pool.h"
#include "context.h"

typedef std::pair<Tuple *, Tuple *> TuplePair;
typedef std::pair<int, TuplePair> NumberedPair;
typedef std::map<int, TuplePair, std::less<int>, UTCPoolAllocator<33, NumberedPair> > TuplePairMap;

template <int Pool, class T> T *__fastcall Allocate();
extern template TuplePairMap *__fastcall Allocate<33, TuplePairMap>();
extern template class std::_Tree<std::_Tmap_traits<int, TuplePair, std::less<int>, UTCPoolAllocator<33, NumberedPair>,
                                                   false> >;

bool __fastcall VECT_IsInvariantStructAccess(Tuple *t, Tuple *loop);
TupleType __fastcall VECT_CgVectorizeType(TupleType type, int width, TupleType *element);

// The block after `block` in a loop (the same as NextBlock in loopinfo.h, which reads the label through a member that moved).
static __forceinline tagBLOCK *NextBlockOf(tagBLOCK *block)
{
    if (block->end->prev->kind == 0x1f)
        return block->end->prev->next->blockOf;
    return block->next;
}

// @ 0x101619b0 forced 0,1,3,4,7,8,9,11,12,2~,5,6,13,10; reg info edx
void __fastcall sub_101619b0(Tuple *loop, int width)
{
    ((TuplePairMap *&)tlsContext.tls_f5c4) = Allocate<33, TuplePairMap>();
    LoopInfo *info = InfoOf(loop);
    tagBLOCK *end = info->last->blockOf;
    for (tagBLOCK *block = info->first->blockOf; block != end; block = NextBlockOf(block)) {
        for (Tuple *t = block->start->next; t != block->end; t = t->next) {
            if (t->flags & TUPLE_IS_INSTR && !VECT_IsAddressInstruction(t) && VECT_IsInvariantStructAccess(t, loop)) {
                Tuple *dst = t->dst;
                int number = dst->sym->number_int;
                TupleType type = VECT_CgVectorizeType(dst->type, width, 0);
                Tuple *copy = Tuple::MakeTmpVar(type);
                ((TuplePairMap *)tlsContext.tls_f5c4)->insert(NumberedPair(number, TuplePair(dst, copy)));
            }
        }
    }
}
