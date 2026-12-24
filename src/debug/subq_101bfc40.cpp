// build: /EHs-c- /Zc:wchar_t-
// @ 0x101bfc40 forced inline ??$?0ABQAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@?$pair@PAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@std@@QAE@ABQAU_iobuf@@$$QAV?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@1@PAPAX@Z no; inline ??$insert@U?$pair@PAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@std@@@?$_Tree@V?$_Tmap_traits@PAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@U?$less@PAU_iobuf@@@3@V?$UTCPoolAllocator@$0DA@U?$pair@PAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@std@@@@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@QAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@std@@@std@@@std@@@1@V?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@QAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@std@@@std@@@std@@@1@$$QAU?$pair@PAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@1@@Z no; conv ??$?0ABQAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@?$pair@PAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@std@@QAE@ABQAU_iobuf@@$$QAV?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@1@PAPAX@Z dead=3; conv ??0?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@QAE@H@Z dead=1,2; conv ??R?$less@PAU_iobuf@@@std@@QBE_NABQAU_iobuf@@0@Z dead=0; frame align pad
// std::map<_iobuf *, std::basic_stringstream<unsigned short,
//     std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> > >::operator[]
// from debug.obj.
#include <map>
#include <sstream>
#include <cstdio>
#include "pool.h"

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > Stream;
typedef std::pair<_iobuf *, Stream> IobufPair;
typedef std::pair<_iobuf *const, Stream> IobufEntry;
typedef std::map<_iobuf *, Stream, std::less<_iobuf *>,
    UTCPoolAllocator<48, IobufPair> > IobufMap;
typedef std::_Tree_val<std::_Tree_simple_types<IobufEntry> > IobufVal;

// The comparator and the iterators' operator== are calls in the original.
namespace std {
template<> __declspec(noinline) bool less<_iobuf *>::operator()(_iobuf *const &left, _iobuf *const &right) const
{
    return left < right;
}
template<> __declspec(noinline) bool _Tree_const_iterator<IobufVal>::operator==(
    const _Tree_const_iterator<IobufVal> &right) const
{
    return this->_Ptr == right._Ptr;
}
}

template Stream &IobufMap::operator[](_iobuf *const &);
