// build: /O2
// One-word global initialisers from pogovalop.obj: the tuple types that the file uses. Neither the functions nor their
// globals have public names, so both carry their addresses. Compiled for speed: /O1 would store the zero of
// LtcgNonICFCandidateList with a shorter "and", the original has a plain mov.
class TupleType {
public:
    unsigned bits;      // the base type from bit 12 up, the size in bytes below
};

struct tagSYMLIST;
class rwlock;
extern rwlock *LtcgNonICFCandidateLock;

template <class T, rwlock *&Lock> class LockedAccess {
public:
    T value;
};
extern LockedAccess<tagSYMLIST *, LtcgNonICFCandidateLock> LtcgNonICFCandidateList;

extern TupleType g_103fa290;
extern TupleType g_103fa28c;

// @ 0x102961b0 exact
void sub_102961b0()
{
    LtcgNonICFCandidateList.value = 0;
}

// @ 0x102961c0 exact
void sub_102961c0()
{
    g_103fa290.bits = 0x1004;
}

// @ 0x102961d0 exact
void sub_102961d0()
{
    g_103fa28c.bits = 0x1008;
}
