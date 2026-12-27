// Builds the symbol list of every points-to set that is used.
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    unsigned char pool;
};
struct ITFSTATE {
    char field_0[0xebc4];
    unsigned count;         // 0xebc4
    int *starts;            // 0xebc8
    int field_ebcc;
    unsigned size;          // 0xebd0
    char field_ebd4[0xebf4 - 0xebd4];
    tagBV **vectors;        // 0xebf4
    tagBV *unused;          // 0xebf8
    char field_ebfc[0xec48 - 0xebfc];
    unsigned firstIndir;    // 0xec48
};
extern __declspec(thread) ITFSTATE tls_0;
extern const unsigned __int64 BIT_masks[64];
char *getmem(unsigned pool, unsigned size);
void BuildPASListForIndex(unsigned set, unsigned next);
// SbvGetNode, inlined: the node that holds the bit, or 0.
static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}
static __forceinline bool TestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (!node)
        return false;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}
// @ 0x10052670 forced 0,1,4,5,2,3,6,7,9,10,14,15,11,12,13,8
void BuildPASLists()
{
    unsigned first = tls_0.firstIndir;
    unsigned count = tls_0.count;
    tls_0.size = count + 1 + count / 4;
    tls_0.starts = (int *)getmem(0, tls_0.size * sizeof(int));
    for (unsigned set = 1; set <= count; set++)
        if (TestBit(tls_0.unused, set) && (set >= first || tls_0.vectors[set]))
            BuildPASListForIndex(set, set + 1);
}

