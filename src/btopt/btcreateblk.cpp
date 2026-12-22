// Makes the compare and jump blocks for one region of a split.
struct SPLIT_REGION {
    __int64 low;
    __int64 high;
    __int64 count;
    unsigned short isLeaf;
    int field_1c;
};
class btopt {
    int field_0[2];
    __int64 high;
    __int64 low;
    char field_18[0x2d58];
    int current;
    int target;
    int fallthrough;
    char field_2d7c[0x1c];
    __int64 total;
    char field_2da0[8];
    int hasProfile;
    void BtCreateBlk(long index);
    void BtCreateCmpJccBlk(SPLIT_REGION *, unsigned long, unsigned char, __int64, __int64);
};
// @ 0x10043560 forced 0,2,3,6,7,8,9,17,18,19,20,22,1,4,5,10,11,13,14,15,16,12/21; frame align pad
void btopt::BtCreateBlk(long index)
{
    int saved = target;
    SPLIT_REGION *region = (SPLIT_REGION *)this + (index + 0xd8);
    if (region->isLeaf) {
        BtCreateCmpJccBlk(region, 0x53e, 3, region->low, region->high);
    } else if (region->low == region->high) {
        BtCreateCmpJccBlk(region, 0x53d, 1, region->low, 0);
    } else if (region->low == low || region->high == high) {
        if (region->high != high) {
            BtCreateCmpJccBlk(region, 0x53d, 5, region->high, 0);
            target = current;
        }
        if (region->low != low)
            BtCreateCmpJccBlk(region, 0x53d, 6, region->low, 0);
    } else {
        BtCreateCmpJccBlk(region, 0x52d, 5, region->low, region->high);
    }
    if (hasProfile)
        total += region->count;
    target = saved;
    fallthrough = current;
}
