// Select the loop containing the start of a nonzero-weight range.
// Ties in loop depth retain the earlier range. See minrange.cpp for the tables.
struct tagLOOP;
struct tagBLOCK {
    char pad_0[0xac];
    tagLOOP *loop;
};

struct tagNCOLRANGE {
    unsigned start, end;
    unsigned firstAppear, lastAppear;
    unsigned weight;
    int stopsInside;
};

extern __declspec(thread) tagNCOLRANGE *tls_f668;
extern __declspec(thread) unsigned *tls_f670;        // tuple -> loop depth
extern __declspec(thread) unsigned *tls_f650;        // tuple -> block number
extern __declspec(thread) tagBLOCK **tls_f64c;

// @ 0x10190d10 forced 0,1,2,5,6,7,3,4
tagLOOP *NColFindDeepestRange(int count)
{
    tagLOOP *best = 0;
    unsigned depth = 0;
    tagNCOLRANGE *range = tls_f668;
    if (count > 0) {
        do {
            if (range->weight && tls_f670[range->start] > depth) {
                depth = tls_f670[range->start];
                best = tls_f64c[tls_f650[range->start]]->loop;
            }
            ++range;
        } while (--count);
    }
    return best;
}
