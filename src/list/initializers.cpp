// Global initialisers from list.obj: each clears the global it names. The
// functions carry their addresses. The globals are volatile, or a wrapper with
// a volatile value: that keeps the store a `mov` where size would give `and`.
struct _iobuf;
struct tagMOD;
class rwlock;
extern rwlock *ListingBufferSpillLock;

// A value guarded by a lock.
template <class T, rwlock *&Lock> class LockedAccess {
public:
    volatile T value;
};

class LISTER_BUFFER {
public:
    static LockedAccess<unsigned, ListingBufferSpillLock> TotalListingBufferByteCount;
};

extern LockedAccess<_iobuf *, ListingBufferSpillLock> ListingBufferSpillFile;
extern LockedAccess<int, ListingBufferSpillLock> ListingBufferSpillFileOffset;
extern _iobuf *volatile g_103e7f54;             // the open listing file
extern tagMOD *volatile g_103e7f50;             // the module it belongs to
extern volatile int g_103e7f64;                 // a listing was asked for
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
extern AccessControlled<char, ValidateNoWorkerWrite> chMdComment;

// @ 0x10283ed0 exact
void sub_10283ed0()
{
    LISTER_BUFFER::TotalListingBufferByteCount.value = 0;
}

// @ 0x10283ee0 exact
void sub_10283ee0()
{
    g_103e7f54 = 0;
}

// @ 0x10283ef0 exact
void sub_10283ef0()
{
    g_103e7f50 = 0;
}

// @ 0x10283f00 exact
void sub_10283f00()
{
    g_103e7f64 = 0;
}

// @ 0x10283f10 exact
void sub_10283f10()
{
    ListingBufferSpillFile.value = 0;
}

// @ 0x10283f20 exact
void sub_10283f20()
{
    ListingBufferSpillFileOffset.value = 0;
}

// @ 0x10283f30 exact
void sub_10283f30()
{
    chMdComment.value = 0;
}
