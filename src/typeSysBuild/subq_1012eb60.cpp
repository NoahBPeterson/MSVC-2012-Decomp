// build: ltcg
// @ 0x1012eb60 forced 0,1,2,4,8,3/5,6,7; lines docs/forced/1012eb60.txt
// std::vector<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<
//     std::pair<unsigned int const, std::pair<int, long> > > > >,
//     std::_Wrap_alloc<UTCPoolAllocator<36, std::_List_unchecked_iterator<...> > > >::_Insert_n
// from typeSysBuild.obj (the unordered_map<unsigned int, pair<int, long> > bucket vector).
#define _HAS_EXCEPTIONS 0      // no try block in the original's _Insert_n
#include "pool.h"
#include <vector>
#include <list>
#include <utility>

typedef std::pair<unsigned int const, std::pair<int, long> > Value;
typedef std::_List_simple_types<Value> SimpleTypes;
typedef std::_List_val<SimpleTypes> ListVal;
typedef std::_List_unchecked_iterator<ListVal> ListIter;
typedef std::_Wrap_alloc<UTCPoolAllocator<36, ListIter> > WrapAlloc;

template class std::vector<ListIter, WrapAlloc>;
