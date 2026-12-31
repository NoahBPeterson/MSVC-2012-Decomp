// Decide whether a leave target stays in the same exception-handler scope.
#include "tuple.h"
struct tagCOMEHMARKER {
    unsigned start;
    unsigned length;
    Tuple *region;
    int field_c;
};

// @ 0x101fe610 exact
int MSILLeaveTargetToSameEHScope(int offset, unsigned end, unsigned size, unsigned long forwardCount,
                                 unsigned long backwardCount, tagCOMEHMARKER *markers)
{
    int same = 0;
    int depth = 0;
    offset += size;
    if (offset == 0)
        return 1;
    end -= size;
    __assume(end != 0);                             // keeps the subtraction apart from the sum
    unsigned target = offset + end;
    if (offset > 0) {
        if (forwardCount == 0)
            return 1;
        for (unsigned i = 0; i < forwardCount; ++i) {
            tagCOMEHMARKER *m = &markers[i];
            if (m->start > target)
                break;
            switch (m->region->opcode) {
            case 0x56e:
            case 0x57f:
                --depth;
                break;
            case 0x56d:
            case 0x57d:
                ++depth;
                break;
            }
        }
    } else {
        unsigned i = 0;
        if (i < backwardCount) {
            tagCOMEHMARKER *m = markers - 1;
            do {
                if (m->start <= target)
                    break;
                switch (m->region->opcode) {
                case 0x56e:
                case 0x57f:
                    --depth;
                    break;
                case 0x56d:
                case 0x57d:
                    ++depth;
                    break;
                }
                --m;
                ++i;
            } while (i < backwardCount);
        }
    }
    if (depth == 0)
        same = 1;
    return same;
}
