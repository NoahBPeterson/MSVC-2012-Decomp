// Buffer debug output in a per-file string stream.
// build: /Zc:wchar_t-
// @ 0x101c09e0 exact
// @ 0x101bf970 exact
#include <map>
#include <sstream>
#include <ostream>
#include <string.h>
#include "pool.h"
#include "context.h"
#pragma intrinsic(wcslen)

struct _iobuf;

typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, UTCPoolAllocator<48, wchar_t> > WStream;
typedef std::map<_iobuf *, WStream, std::less<_iobuf *>, UTCPoolAllocator<48, std::pair<_iobuf *, WStream> > > StreamMap;

// @ 0x101c04d0 forced frame align on
int __fastcall dboutputToBuffer(_iobuf *file, unsigned short const *s)
{
    WStream *ss = &(*((StreamMap *&)tlsContext.streams))[file];
    std::basic_ostream<wchar_t, std::char_traits<wchar_t> > *os = ss;
    *os << s;
    return wcslen(s);
}
