// Wide-string helpers used while parsing command-line flags.
typedef unsigned short WChar;

// @ 0x101edc20 exact
int __fastcall tailmatch(const WChar *a, const WChar *b, int)
{
    int result = 0;
    const WChar *pb = b;
    const WChar *pa = a;
    if (!pa[1])
        return 1;
    while (pa[1])
        ++pa;
    while (pb[1])
        ++pb;
    while (*pb == *pa) {
        --pb;
        --pa;
    }
    if (pa == a && pb >= b)
        result = 1;
    return result;
}
