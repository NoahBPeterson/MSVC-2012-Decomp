// Whether there is a load of the candidate at a point in the lifetime.
// As in fixuplifetime.cpp, an AT_START load refers to a block instead of a tuple number.
#include "ncolregion.h"
#include "ncolload.h"
#include "ncollifetime.h"
#include "context.h"
enum { AT_START = 1 };

struct BlockData {
    char pad_0[0x24];
    unsigned start;
    char pad_28[0x34 - 0x28];
};

// @ 0x100c6580 forced 0,1,2,8,9,10,12,13,3,5,6,7,4,11
int NColHasLoadAtPoint(tagNCOLLIFETIME *life, unsigned point)
{
    for (tagNCOLREGION *region = life->regions; region; region = region->next) {
        for (tagNCOLLOAD *load = region->loads; load; load = load->next) {
            if (load->flags & AT_START) {
                if (tlsContext.blockData[load->block].start == point)
                    return 1;
            } else if (load->position == point) {
                return 1;
            }
        }
    }
    return 0;
}
