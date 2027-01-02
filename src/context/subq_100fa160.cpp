// build: ltcg
// @ 0x100fa160 exact
// HeapDelete<WarningMap> from context.obj: destroy the map and free its storage.
#include "pool.h"
#include <map>
#include <stdlib.h>
#include "warningtable.h"

struct tagMOD;
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > WarningMap;

template<class T> void HeapDelete(T *p)
{
    if (p) {
        delete p;
        free(p);
    }
}

template void HeapDelete<WarningMap>(WarningMap *);
