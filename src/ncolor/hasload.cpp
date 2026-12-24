// Whether there is a load of the candidate at a point in the lifetime.
// As in fixuplifetime.cpp, an AT_START load refers to a block instead of a tuple number.
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    char pad_4[0xc];
    unsigned block;
    unsigned position;
    unsigned defPosition;
    unsigned flags;
};
enum { AT_START = 1 };

struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0x1c];
    tagNCOLLOAD *loads;
};

struct tagNCOLLIFETIME {
    char pad_0[8];
    tagNCOLREGION *regions;
};

struct BlockData {
    char pad_0[0x24];
    unsigned start;
    char pad_28[0x34 - 0x28];
};

extern __declspec(thread) BlockData *tls_f648;

// @ 0x100c6580 forced 0,1,2,8,9,10,12,13,3,5,6,7,4,11
int NColHasLoadAtPoint(tagNCOLLIFETIME *life, unsigned point)
{
    for (tagNCOLREGION *region = life->regions; region; region = region->next) {
        for (tagNCOLLOAD *load = region->loads; load; load = load->next) {
            if (load->flags & AT_START) {
                if (tls_f648[load->block].start == point)
                    return 1;
            } else if (load->position == point) {
                return 1;
            }
        }
    }
    return 0;
}
