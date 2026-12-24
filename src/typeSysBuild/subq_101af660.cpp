// build: ltcg
// @ 0x101af660 forced 0,1,2,4,8,3/5,6,7; lines docs/forced/101af660.txt
// std::vector<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<
//     std::pair<unsigned short *const, TypeSystem::PdbTRP *> > > >,
//     std::_Wrap_alloc<UTCPoolAllocator<37, std::_List_unchecked_iterator<...> > > >::_Insert_n
// from typeSysBuild.obj (the bucket vector of an unordered_map<unsigned short *, PdbTRP *>).
#define _HAS_EXCEPTIONS 0      // no try block in the original's _Insert_n
#include "pool.h"
#include <vector>
#include <list>
#include <utility>

namespace TypeSystem { class PdbTRP; }

typedef std::pair<unsigned short *const, TypeSystem::PdbTRP *> Value;
typedef std::_List_simple_types<Value> SimpleTypes;
typedef std::_List_val<SimpleTypes> ListVal;
typedef std::_List_unchecked_iterator<ListVal> ListIter;
typedef std::_Wrap_alloc<UTCPoolAllocator<37, ListIter> > WrapAlloc;

template class std::vector<ListIter, WrapAlloc>;
