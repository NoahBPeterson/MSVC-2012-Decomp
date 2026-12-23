// Vector members from dbg.obj (std::vector<_List_unchecked_iterator<...> >).
#include <vector>
#include <list>
#include <utility>
#include "pool.h"

typedef std::pair<const char *const, unsigned int> StringEntry;
typedef std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<StringEntry> > > StringEntryIter;
typedef std::_Wrap_alloc<UTCPoolAllocator<4, StringEntryIter> > StringEntryIterAlloc;

// @ 0x100fe740 exact
template class std::vector<StringEntryIter, StringEntryIterAlloc>;
