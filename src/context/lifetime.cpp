#include <stddef.h>
#include "context.h"
struct tagMOD;
struct _iobuf;
class WARNING_TABLE;
template<int Pool, class T> class UTCPoolAllocator;
namespace std {
template<class T> struct char_traits;
template<class T> struct less;
template<class K, class V> struct pair;
template<class C, class Traits, class Alloc> class basic_stringstream;
template<class K, class V, class Compare, class Alloc> class map;
}

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > DiagnosticStream;
typedef std::map<_iobuf *, DiagnosticStream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, DiagnosticStream> > > StreamMap;
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > WarningMap;
extern "C" void *__cdecl memset(void *, int, unsigned);
template<class T> T *HeapAllocate();
template<class T> void HeapDelete(T *);

// @ 0x100fa810 exact
void InitNoResetContextMembers(CContext *context)
{
    context->streams = HeapAllocate<StreamMap>();
    context->warnings = HeapAllocate<WarningMap>();
    context->tls_6f0 = 0;
    context->tls_6f4 = 0;
}

// @ 0x100fa7e0 exact
void AllocateContext()
{
    CContext *context = &tlsContext;
    memset(context, 0, offsetof(CContext, pad_6f8));      // the rest is cleared for each function
    InitNoResetContextMembers(context);
}

// @ 0x100fa110 exact
void FreeContext()
{
    CContext *context = &tlsContext;
    HeapDelete((WarningMap *)context->warnings);
    HeapDelete((StreamMap *)context->streams);
}
