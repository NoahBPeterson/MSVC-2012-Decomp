// build: ltcg
// @ 0x10191670 forced 0,1,2,4,8,3/5,6,7; lines docs/forced/10191670.txt
// std::vector<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<
//     std::pair<unsigned long const, std::pair<tagMOD *, tagSYMBOL *> > > > >,
//     std::_Wrap_alloc<UTCPoolAllocator<34, std::_List_unchecked_iterator<...> > > >::_Insert_n
// from typeSysBuild.obj (the unordered_multimap<unsigned long, pair<tagMOD *, tagSYMBOL *> > bucket vector).
#define _HAS_EXCEPTIONS 0      // no try block in the original's _Insert_n
#include "pool.h"
#include <vector>
#include <list>
#include <utility>

struct tagMOD;
struct tagSYMBOL;

typedef std::pair<unsigned long const, std::pair<tagMOD *, tagSYMBOL *> > Value;
typedef std::_List_simple_types<Value> SimpleTypes;
typedef std::_List_val<SimpleTypes> ListVal;
typedef std::_List_unchecked_iterator<ListVal> ListIter;
typedef std::_Wrap_alloc<UTCPoolAllocator<34, ListIter> > WrapAlloc;
typedef std::vector<ListIter, WrapAlloc> VecIter;

template class std::vector<ListIter, WrapAlloc>;
