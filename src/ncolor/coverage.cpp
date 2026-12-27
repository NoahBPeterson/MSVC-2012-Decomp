// Testing whether the ranges of a loop give lousy coverage.
#include "fleet/tuple_s003.h"

extern "C" int __tls_index;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) char *tls_f648;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

struct tagNCOLREGION;
struct Indexed { char pad[0xb8]; unsigned idx; };
struct tagLOOP { char pad[0x14]; Indexed *first; Indexed *second; };

tagLOOP *__fastcall NColFindDeepestRange(int);
int __fastcall NColRangesCover(unsigned, unsigned, int, tagNCOLREGION *);
int __fastcall NColEstablishBounds(tagNCOLREGION *, int, unsigned, unsigned, unsigned *, unsigned *);

// @ 0x10190c70 exact
int __fastcall NColIsLousyCoverage(tagNCOLREGION *region, int n, unsigned *p1, unsigned *p2, unsigned a5, unsigned a6)
{
    if (!tls_dcf4 || FWvmSafe.value)
        return 0;
    tagLOOP *loop = NColFindDeepestRange(n);
    if (!loop)
        return 0;
    unsigned lo = *(unsigned *)((char *)tls_f648 + loop->first->idx * 0x34 + 0x24);
    unsigned hi = *(unsigned *)((char *)tls_f648 + loop->second->idx * 0x34 + 0x58) - 1;
    if (a5 > lo || a6 < hi)
        return 0;
    if (NColRangesCover(lo, hi, n, region))
        return 0;
    NColEstablishBounds(region, n, lo, hi, p1, p2);
    return 1;
}
