// Looks for a group of values that one mask test tells from the others.
struct CaseRange {
    __int64 low;
    __int64 high;
    __int64 count;
};
class btopt {
    char field_0[0x40];
    unsigned __int64 mask;                          // 0x40: the bits of the tested type
    char field_48[0x230];
    CaseRange groups[2][130];                       // 0x278: the values that lead to either target
    unsigned short counts[2];                       // 0x1ad8
    char field_1adc[0x24];
    unsigned __int64 sunflowerMask;                 // 0x1b00
    unsigned __int64 field_1b08;
    __int64 offset;                                 // 0x1b10

    int isPowerOfTwo(unsigned __int64);
    int lesseq(__int64, __int64);
    int BtIsSunflower(unsigned __int64, unsigned __int64);
    int BtFindMissingFloret(unsigned __int64, unsigned __int64);
    short BtSunflowerCheck();
};
unsigned __int64 leftShiftOne(unsigned short);
int PosOfHighBit(unsigned __int64);

// Each step sums into the shifted half, so the two names take turns.
static __forceinline unsigned CountHalf(unsigned x)
{
    unsigned y = (x >> 1) & 0x55555555;
    y += x & 0x55555555;
    x = (y >> 2) & 0x33333333;
    x += y & 0x33333333;
    y = (x >> 4) & 0x0f0f0f0f;
    y += x & 0x0f0f0f0f;
    x = (y >> 8) & 0x00ff00ff;
    x += y & 0x00ff00ff;
    return (x >> 16) + (x & 0xffff);
}

static __forceinline unsigned CountBits(unsigned __int64 bits)
{
    unsigned low = (unsigned)bits;
    unsigned high = (unsigned)(bits >> 32);
    unsigned n = CountHalf(low);
    __assume(n <= 32);
    unsigned m = CountHalf(high);
    __assume(m <= 32);
    return m + n;
}

// Gives the group (0 or 1) whose values are exactly those with fixed bits under a mask, 2 or 3 when one value is
// missing from it, or -1.
// @ 0x10044390 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,34,35,36,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,37,38,39,40,41,42,46,47,43,32,33,13/44,45,48; speed off; conv ?isPowerOfTwo@btopt@@AAEH_K@Z dead=0; reg _total$1 edi; reg _i$1 edi; counts entry=1000 fill L11#1=999/1 L16#2=0/1 L26#1=1/9 L34#1=99/1 L39#1=9/1 L5#1=9/1 L59#1=9/1
short btopt::BtSunflowerCheck()
{
    for (int i = 0; i < 2; i++) {
        CaseRange *cases = groups[i];
        unsigned short m = counts[i];
        if (m <= 1u)
            return -1;
        unsigned __int64 total = 0;
        unsigned n = m;
        for (unsigned j = 0; j < n; j++)
            total += cases[j].high - cases[j].low + 1;
        if (total == 2) {
            if (BtIsSunflower(cases[0].low, cases[1].low))
                return i;
            continue;
        }
        if (!isPowerOfTwo(total) && !isPowerOfTwo(total + 1))
            continue;
        __int64 base = cases[0].low;
        for (unsigned j = 0; j < n; j++) {
            if (lesseq(0, cases[j].low)) {
                base = cases[j].low;
                break;
            }
        }
        unsigned __int64 varying = 0;
        if (n != 0) {
            unsigned __int64 bitsOfType = mask;
            CaseRange *p = cases;
            unsigned left = n;
            do {
                unsigned __int64 low = (p->low - base) & bitsOfType;
                unsigned __int64 high = (p->high - base) & bitsOfType;
                unsigned __int64 changed = low ^ high;
                if (changed)
                    varying |= (leftShiftOne(PosOfHighBit(changed) + 1) - 1) | low;
                else
                    varying |= high;
                p++;
            } while (--left);
        }
        unsigned __int64 bits = mask & varying;
        if (bits == ~(unsigned __int64)0)
            continue;
        unsigned __int64 size = leftShiftOne(CountBits(bits));
        if (size > total + 1)
            continue;
        bits ^= mask;
        __assume(bits <= mask);         // always true; keeps the xor in the registers of bits
        sunflowerMask = bits;
        offset = base;
        if (size == total)
            return i;
        for (CaseRange *p = groups[i == 0]; ; p++) {
            unsigned __int64 low = (p->low - offset) & mask;
            unsigned __int64 high = (p->high - offset) & mask;
            int found;
            if (low <= high)
                found = BtFindMissingFloret(low, high);
            else
                found = BtFindMissingFloret(0, high) || BtFindMissingFloret(low, mask);
            if (found)
                return i + 2;
        }
    }
    return -1;
}
