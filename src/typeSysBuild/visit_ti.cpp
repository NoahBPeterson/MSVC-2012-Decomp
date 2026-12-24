#include "pool.h"
#include <unordered_map>
namespace TypeSystem {
enum TIDependencyFlags { ClearIndex = 1 };
typedef std::unordered_map<unsigned, unsigned long, std::hash<unsigned>,
    std::equal_to<unsigned>, UTCPoolAllocator<36, std::pair<unsigned, unsigned long> > > IndexMap;
typedef std::_Umap_traits<unsigned, unsigned long, std::_Uhash_compare<unsigned, std::hash<unsigned>,
    std::equal_to<unsigned> >, UTCPoolAllocator<36, std::pair<unsigned, unsigned long> >, false> IndexTraits;
typedef std::_Hash<IndexTraits> IndexHash;

// The library's find with its helpers spelled out: the original has all of it inlined. Its key, the iterator it
// found and the caller's copy of that iterator share one stack slot, so they are one variable here.
struct IndexLookup : IndexHash {
    typedef std::_List_node<std::pair<const unsigned, unsigned long>, void *> Node;

    __forceinline iterator Find(unsigned &slot)
    {
        const unsigned key = slot;
        unsigned hash = 0x811c9dc5;
        for (unsigned i = 0; i < sizeof(slot); ++i)
            hash = 0x1000193 * (hash ^ ((const unsigned char *)&slot)[i]);
        unsigned bucket = hash & _Mask;
        if (_Maxidx <= bucket)
            bucket -= (_Mask >> 1) + 1;
        for (_Unchecked_iterator where = _Begin(bucket); where._Mynode() != (_Vec[2 * bucket]._Mynode() == _List._Myhead
                ? _List._Myhead : _Vec[2 * bucket + 1]._Mynode()->_Next); ++where)
            if (!((IndexTraits &)*this)(_Kfn(*where), key)) {
                // The library chooses between end() and this node here, and the compiler sees too late that the keys
                // are equal: the read through an address stays. Static, or the unused end() gets a stack slot.
                static Node *none;
                return _Make_iter(_Unchecked_iterator(*(((IndexTraits &)*this)(key, _Kfn(*where))
                    ? &(none = (Node *)_List._Myhead)
                    : &((Node *&)slot = (Node *)where._Mynode())), &_List));
            }
        return end();
    }
};

class TIMappingVisitor {
    IndexMap *mapping;
public:
    void VisitTI(unsigned long &, TIDependencyFlags);
};

// @ 0x10131710 forced 0,1,2,3,4,6,7,9,10,11,13,14,16,15,12,5,8
void TIMappingVisitor::VisitTI(unsigned long &index, TIDependencyFlags flags)
{
    if (!(flags & ClearIndex)) {
        if (index >= 0x1000) {
        unsigned slot = index;
        IndexMap::iterator it = ((IndexLookup *)(IndexHash *)mapping)->Find(slot);
        *(void *volatile *)&slot = it._Ptr;     // the original stores the iterator, though nothing reads it
        index = it->second;
        }
    } else
        index = 0;
}
}
