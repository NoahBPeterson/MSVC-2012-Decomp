// build: /O2
// One-word global initialisers from pogovalop.obj: the tuple types that the file uses. Neither the functions nor their
// globals have public names, so both carry their addresses. Compiled for speed: /O1 would store the zero of
// LtcgNonICFCandidateList with a shorter "and", the original has a plain mov.
#include "startup.h"

struct tagSYMLIST;
extern rwlock *LtcgNonICFCandidateLock;

// @ 0x102961b0 exact
LockedAccess<tagSYMLIST *, LtcgNonICFCandidateLock> LtcgNonICFCandidateList;

// @ 0x102961c0 exact
TupleType g_103fa290(TY_SIGNED, 4);

// @ 0x102961d0 exact
TupleType g_103fa28c(TY_SIGNED, 8);
