// Copying the blocks a cluster covers into the array of ranges the region is built from.

struct tagNCOLCLUSTER {
    tagNCOLCLUSTER *next;
    unsigned id;                                    // 0x4
    unsigned firstBlock;                            // 0x8
    unsigned lastBlock;                             // 0xc
    unsigned start;                                 // 0x10
    unsigned end;                                   // 0x14
};
// What the clusters have of a block.
struct BlockCluster {
    unsigned entry;                                 // the cluster that has its entry
    unsigned exit;                                  // 0x4, the one that goes on out of it
    unsigned start;                                 // 0x8
    unsigned stop;                                  // 0xc
    int marked;                                     // 0x10
    int passThrough;                                // 0x14
};
struct BlockData {
    char pad_0[0x24];
    unsigned firstPosition;                         // 0x24
    char pad_28[0xc];
};
struct tagNCOLRANGE {
    unsigned start;                                 // 0x0
    unsigned end;                                   // 0x4
    char pad_8[0xc];
    int field_14;                                   // 0x14, set when the range does not run to the end of the block
};

extern __declspec(thread) BlockData *tls_f648;
extern __declspec(thread) BlockCluster *tls_f680;

// @ 0x1018d6a0 open 73% regalloc: the original is 442 bytes against our 356: it spills id and the ranges pointer and holds the loop count in ebx, and lays the whole entry/exit body and the single-block case out of line after the epilogue (profile block order); ours keeps id in ebx and spills the count
int __fastcall NColCopyClusterToRangesArray(tagNCOLRANGE *ranges, tagNCOLCLUSTER *cluster)
{
    unsigned first = cluster->firstBlock;
    unsigned last = cluster->lastBlock;
    unsigned id = cluster->id;
    if (first == last) {
        if (tls_f680[first].entry != id || tls_f680[first].exit != id) {
            ranges->field_14 = tls_f680[first].exit != id;
            ranges->start = cluster->start;
            ranges->end = cluster->end;
            return 1;
        }
    }
    int n = 0;
    tagNCOLRANGE *r = ranges;
    for (unsigned b = first; b <= last; b++) {
        if (tls_f680[b].entry == id) {
            r->start = tls_f648[b].firstPosition;
            if (tls_f680[b].exit == id) {
                if (tls_f680[b].stop) {
                    r->field_14 = 1;
                    r->end = tls_f680[b].stop;
                    n++;
                    r++;
                    r->start = tls_f680[b].start;
                }
                r->field_14 = 0;
                r->end = tls_f648[b + 1].firstPosition - 1;
            } else {
                r->end = tls_f680[b].stop;
                r->field_14 = 1;
            }
            n++;
            r++;
        } else if (tls_f680[b].exit == id) {
            r->field_14 = 0;
            r->start = tls_f680[b].start;
            r->end = tls_f648[b + 1].firstPosition - 1;
            n++;
            r++;
        }
    }
    return n;
}
