// Allocates and initializes a TypeSystem::Merger instance in pool 0x25.
#include "pool.h"
#include <unordered_map>
#include <utility>
#include <vector>

char *__fastcall getmem(unsigned int pool, unsigned int size);

template <unsigned int Pool, class T>
T *__fastcall Allocate();

template <unsigned int Pool, class T, class A1>
T *__fastcall Allocate(A1 &&a1);

namespace TypeSystem {
struct MergedTR {};

typedef std::vector<MergedTR, UTCPoolAllocator<0x25, MergedTR> > MergedVec;
typedef std::unordered_multimap<unsigned int, unsigned int, std::hash<unsigned int>,
                                std::equal_to<unsigned int>,
                                UTCPoolAllocator<0x25, std::pair<unsigned int, unsigned int> > >
    MergedMap;

class Merger {
public:
    MergedVec *vec;       // 0x00
    unsigned int field_4; // 0x04
    MergedMap *map;       // 0x08
    char *buf;            // 0x0c
    unsigned int bufSize; // 0x10

    static Merger *__fastcall New();
};

// @ 0x1012e040 exact
Merger *__fastcall Merger::New()
{
    Merger *m = (Merger *)getmem(0x25, sizeof(Merger));
    int buckets = 0x11;
    m->map = Allocate<0x25, MergedMap>(static_cast<int &&>(buckets));
    m->buf = getmem(0x25, 0x10000);
    m->bufSize = 0x10000;
    m->vec = Allocate<0x25, MergedVec>();
    m->field_4 = 0;
    return m;
}
} // namespace TypeSystem
