// btopt.obj: turn the matched interval groups into split regions.
// Each record in the output array is a SPLIT_REGION: a [low, high] range with
// a cost and a leaf flag, consumed by BtCodeGen.

struct BTINTERVAL {
    __int64 low;                 // 0x00
    __int64 high;                // 0x08
    __int64 field_10;            // 0x10
};

struct SPLIT_REGION {
    __int64 low;                 // 0x00
    __int64 high;                // 0x08
    __int64 count;               // 0x10
    unsigned short isLeaf;       // 0x18
    int field_1c;                // 0x1c
};

class btopt {
    char field_0[0x5c];
    int isUnsigned;              // 0x5c
    char field_60[0x278 - 0x60];
    BTINTERVAL intervals[0x104];  // 0x278
    unsigned short count[2];     // 0x1ad8
    char field_1adc[0x1b00 - 0x1adc];
    SPLIT_REGION out[131];       // 0x1b00
    short outCount;              // 0x2b60
    unsigned short matchMap[2][131];  // 0x2b62
    char field_2d6e[0x2da8 - 0x2d6e];
    int hasProfile;              // 0x2da8

    int less(__int64 a, __int64 b);
    int lesseq(__int64 a, __int64 b);
    void BtCodeGenBasedOnMatch(short group);
};

__declspec(noalias) unsigned __int64 bitMasks(int low, int high);

// @ 0x10043370 open 90% regalloc: the original keeps iv[i].high in edi and low in edx, spills this and hasProfile in the loop and has no register for zero; an entry count, speed off and _mask$2, t357 in ebx, t330 in eax take away about 40% of the difference, the rest are registers and slots
void btopt::BtCodeGenBasedOnMatch(short group)
{
    int i = count[group];
    BTINTERVAL *iv = &intervals[group * 130];
    unsigned short *match = matchMap[group];

    while (--i >= 0) {
        int first = match[i];
        if (first == i) {
            ++outCount;
            SPLIT_REGION *r = &out[outCount];
            r->isLeaf = 0;
            r->count = iv[i].field_10;
            r->low = iv[i].low;
            r->high = iv[i].high;
        } else {
            __int64 low = iv[first].low;
            __int64 high = iv[i].high;
            __int64 shift = 63 - high;
            unsigned __int64 mask = 0;
            __int64 cost = 0;
            for (int j = i; j >= first; --j) {
                mask |= bitMasks((int)(iv[j].low + shift), (int)(iv[j].high + shift));
                if (hasProfile)
                    cost += iv[j].field_10;
                else if (cost < iv[j].field_10)
                    cost = iv[j].field_10;
            }
            __int64 offset;
            if (lesseq(0, low) && less(high, 64)) {
                mask >>= (int)shift;
                offset = 0;
            } else {
                mask >>= (int)(shift + low);
                offset = -low;
            }
            ++outCount;
            SPLIT_REGION *r = &out[outCount];
            r->count = cost;
            r->isLeaf = 1;
            r->low = mask;
            r->high = offset;
        }
        i = first;
    }
}
