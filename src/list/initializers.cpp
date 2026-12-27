// Global initialisers from list.obj: each clears the global it names. The
// functions carry their addresses. The globals are volatile, or a wrapper with
// a volatile value: that keeps the store a `mov` where size would give `and`.
#include "startup.h"

struct _iobuf;
struct tagMOD;
extern rwlock *ListingBufferSpillLock;

class LISTER_BUFFER {
public:
    static LockedAccess<unsigned, ListingBufferSpillLock> TotalListingBufferByteCount;
};

// @ 0x10283ed0 exact
LockedAccess<unsigned, ListingBufferSpillLock> LISTER_BUFFER::TotalListingBufferByteCount;

// @ 0x10283ee0 exact
AccessControlled<_iobuf *, ValidateNoWorkerWrite> g_103e7f54;

// @ 0x10283ef0 exact
AccessControlled<tagMOD *, ValidateNoWorkerWrite> g_103e7f50;

// @ 0x10283f00 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7f64;

// @ 0x10283f10 exact
LockedAccess<_iobuf *, ListingBufferSpillLock> ListingBufferSpillFile;

// @ 0x10283f20 exact
LockedAccess<int, ListingBufferSpillLock> ListingBufferSpillFileOffset;

// @ 0x10283f30 exact
AccessControlled<char, ValidateNoWorkerWrite> chMdComment;
