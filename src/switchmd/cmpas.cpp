// Size saved by turning comparisons into subtractions.
// @ 0x10165bb0 forced 0,1,2,3,6,7,8,9,10,11,12,13,14,18,4,5,15,16,17; counts entry=1000 bi@17.0=0:0:0 @1=1 @2=99 @5=1 @6=99 @13=99 @14=1 @17=50 @18=50 @21=1 @22=99 @25=1000 @26=0 @29=900 @30=100 @33=99 @34=1 @37=90 @38=10 @41=50 @42=50 fill; speed off
class TupleType {
public:
    unsigned bits;
    __forceinline unsigned short size() const { return bits & 0xfff; }
};

struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    __int64 lo, hi;
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern __declspec(thread) int tls_dcf4;

unsigned long __fastcall SwMdDoCmpAsSub(casenode_st *node, int n, TupleType tp)
{
    unsigned long saved = 0;
    long prev = 0;
    if (!tls_dcf4 || FWvmSafe.value || tp.size() > 8)
        return 0;
    while (n) {
        --n;
        if (node->lo != node->hi || node->lo != (long)node->lo)
            return 0;
        if ((long)node->lo < prev)
            return 0;
        long diff = (long)node->lo - prev;
        if (diff == 1)
            ++saved;
        if (node->lo != (signed char)node->lo && (signed char)diff == diff)
            saved += tp.size() - 1;
        prev = (long)node->lo;
        node = node->next;
    }
    return saved;
}
