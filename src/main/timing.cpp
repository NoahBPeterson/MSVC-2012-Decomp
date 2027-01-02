// Per-function performance counters in the work queue.
#include "largeinteger.h"
struct tagSYMBOL;
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER *);

template<int Pool, class T> class UTCPoolAllocator;
namespace std {
template<class T> struct less;
template<class A, class B> struct pair { A first; B second; };
template<class K, class V, class Compare, class Alloc> class map {
public:
    V &operator[](const K &);
};
}

class WorkQueue {
    typedef std::pair<_LARGE_INTEGER, _LARGE_INTEGER> Timing;
    char field_4[0x40];
    std::map<tagSYMBOL *, Timing, std::less<tagSYMBOL *>,
             UTCPoolAllocator<48, std::pair<tagSYMBOL *, Timing> > > timings;
    virtual void StartTiming(tagSYMBOL *);
    virtual void EndTiming(tagSYMBOL *);
};

// @ 0x10095e80 exact
void WorkQueue::StartTiming(tagSYMBOL *function)
{
    QueryPerformanceCounter(&timings[function].first);
}

// @ 0x10095e60 exact
void WorkQueue::EndTiming(tagSYMBOL *function)
{
    QueryPerformanceCounter(&timings[function].second);
}
