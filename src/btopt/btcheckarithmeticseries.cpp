// Looks for a group of single values that lie a power of two apart; gives its index or -1.
struct CaseRange {
    unsigned __int64 low;
    unsigned __int64 high;
    __int64 count;
};
class btopt {
    char field_0[0x278];
    CaseRange groups[2][130];
    unsigned short counts[2];
    char field_1adc[0x24];
    unsigned __int64 base;
    unsigned __int64 span;
    unsigned __int64 step;
    short BtCheckArithmeticSeries();
};
// @ 0x10043900 forced 0,1,13,14,16,17,2,3,4,5,6,7,8,9,10,11,12,15
short btopt::BtCheckArithmeticSeries()
{
    for (short i = 0; i < 2; i++) {
        CaseRange *cases = groups[i];
        unsigned short n = counts[i];
        if (n < 3u)
            continue;
        if (cases[0].low != cases[0].high)
            continue;
        __int64 delta = cases[1].low - cases[0].low;
        if (delta & (delta - 1))
            continue;
        unsigned j;
        for (j = 1; j < n; j++) {
            if (cases[j].low != cases[j].high)
                break;
            if (cases[j].low - cases[j - 1].low != delta)
                break;
        }
        if (j != n)
            continue;
        base = cases[0].low;
        span = cases[n - 1].low - cases[0].low;
        step = delta;
        return i;
    }
    return -1;
}
