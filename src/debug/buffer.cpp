// Buffer debug output in a per-file string stream.
// build: /Zc:wchar_t-
// @ 0x101c09e0 exact
// @ 0x101bf970 exact
#include <map>
#include <sstream>
#include <ostream>
#include "pool.h"

struct _iobuf;

typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, UTCPoolAllocator<48, wchar_t> > WStream;
typedef std::map<_iobuf *, WStream, std::less<_iobuf *>, UTCPoolAllocator<48, std::pair<_iobuf *, WStream> > > StreamMap;
extern __declspec(thread) StreamMap *tls_6ac;             // per-thread stream table

// @ 0x101c04d0 open 63% regalloc: frame align on still lacks the shared zero in edi for the stream conversion and terminator test; reg k0 edi is not reached
int __fastcall dboutputToBuffer(_iobuf *file, unsigned short const *s)
{
    WStream *ss = &(*tls_6ac)[file];
    std::basic_ostream<wchar_t, std::char_traits<wchar_t> > *os = ss;
    *os << s;
    // Measure from one past the start since the scan consumes the terminator.
    const unsigned short *start = s + 1;
    while (*s++ != L'\0')
        ;
    return s - start;
}
