// @ 0x101b2e20 exact
// TypeSystem::MergedTRP::New from typeSysBuild.obj: allocates a merged type-record provider
// and points it at the merged-record vector.
#include "type_records.h"

namespace TypeSystem {

struct MergedTR {
    unsigned int field_0;
    unsigned int field_4;
};

} // namespace TypeSystem

char *getmem(unsigned pool, unsigned size);

template<int Pool, class T> T *Allocate()
{
    char *storage = getmem(Pool, sizeof(T));
    if (storage)
        return new (storage) T;
    return 0;
}

template TypeSystem::MergedTRP *Allocate<37, TypeSystem::MergedTRP>();

TypeSystem::MergedTRP *TypeSystem::MergedTRP::New(std::vector<TypeSystem::MergedTR, UTCPoolAllocator<37, TypeSystem::MergedTR> > *v)
{
    MergedTRP *p = Allocate<37, MergedTRP>();
    p->records = (TypeSystem::TypeRecord **)v;
    p->merged = 0;
    p->indices = 0;
    p->field_c = 0;
    return p;
}
