// build: /Zc:wchar_t-
// @ 0x101bf610 forced reg __Node$1 edi; reg _this$1 ebx
// std::_Tree<...>::_Insert_at for the diagnostic stream map in debug.obj:
// map<_iobuf *, basic_stringstream<unsigned short, char_traits<unsigned short>,
// UTCPoolAllocator<48, unsigned short> >, less<_iobuf *>,
// UTCPoolAllocator<48, pair<_iobuf *, basic_stringstream<...> > > >.
// The stream is not copyable, so only the member template is instantiated.
#include <sstream>
#include <map>
#include "pool.h"

struct _iobuf;

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > Stream;

typedef std::map<_iobuf *, Stream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, Stream> > > StreamMap;

typedef std::_Tmap_traits<_iobuf *, Stream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, Stream> >, false> StreamTraits;
typedef std::_Tree<StreamTraits> StreamTree;

// The original keeps the node destroyer out of line.
template <> __declspec(noinline) void StreamTree::_Destroy_if_not_nil(StreamTree::_Nodeptr _Pnode)
{
    _Pnode->_Myval.~value_type();
}

template StreamTree::iterator StreamTree::_Insert_at<StreamMap::value_type &, StreamTree::_Nodeptr>(
    bool, StreamTree::_Nodeptr, StreamMap::value_type &, StreamTree::_Nodeptr);
