// build: ltcg /EHs-c- /Zc:wchar_t-
// Library stringstream move ctor from debug.obj.
#include <sstream>
#include "pool.h"

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> > Stream;
typedef std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> > Buf;

namespace std {
// @ 0x101bfa80 forced frame align pad
template<> Stream::basic_stringstream(Stream&& _Right)
    : _Mybase(&_Stringbuffer), _Stringbuffer(ios_base::in | ios_base::out)
{	// construct by moving _Right
    _Assign_rv(_STD forward<Stream>(_Right));
}
}

// Callers so the specialization above is emitted, and the stringbuf's open mode is not the same in every call.
void UseStream(Stream&& _Right, std::ios_base::openmode mode)
{
    Stream _S(_STD move(_Right));
    Buf b(mode);
    b.str();
}
