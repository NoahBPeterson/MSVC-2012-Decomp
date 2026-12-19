// ecg.obj: extended call graph queries.

#include "tuple.h"

int __fastcall MscIsTupCopy(Tuple *t, int mode);

// Whether the instruction copies a value to its destination. Anything else is referred to MscIsTupCopy, whose
// second argument it never reads, so the tail jump passes edx through.
// @ 0x101ae420 open 100% other: the tail call needs whole-program knowledge. The original ends in a tail jne to
// MscIsTupCopy passing no second argument (the callee never reads it, as the whole-program link sees); a one-file
// build sets edx first, and with the callee's body in an ltcg file the jump targets the local copy. Forcing the
// argument dead (conv) is byte-exact but never counts
int __fastcall ECGIsCopyInstruction(Tuple *t)
{
    switch (t->opcode) {
    case 0x50d:
    case 0x510:
    case 0x514:
    case 0x529:
        return 1;
    }
    return MscIsTupCopy(t, 0);
}
