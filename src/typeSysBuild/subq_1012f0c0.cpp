// build: ltcg
// @ 0x1012f0c0 forced 0,1,2,4,8,3/5,6,7; lines docs/forced/1012f0c0.txt
// std::vector<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<
//     std::pair<unsigned int const, unsigned int> > > >,
//     std::_Wrap_alloc<UTCPoolAllocator<38, std::_List_unchecked_iterator<...> > > >::_Insert_n
// from typeSysBuild.obj (the bucket vector of an unordered_map<unsigned int, unsigned int>).
#define _HAS_EXCEPTIONS 0      // no try block in the original's _Insert_n
#include "pool.h"
#include <vector>
#include <list>
#include <utility>

typedef std::pair<unsigned int const, unsigned int> Value;
typedef std::_List_simple_types<Value> SimpleTypes;
typedef std::_List_val<SimpleTypes> ListVal;
typedef std::_List_unchecked_iterator<ListVal> ListIter;
typedef std::_Wrap_alloc<UTCPoolAllocator<38, ListIter> > WrapAlloc;

template class std::vector<ListIter, WrapAlloc>;
