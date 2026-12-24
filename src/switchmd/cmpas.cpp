// Size saved by turning comparisons into subtractions.
// @ 0x10165bb0 open 90% layout: with `counts entry=1000 bi@17.0=0:0:0 fill; speed off` and the block order two things are left: the original tests v < prev between the two halves of the 64-bit compare with (long)lo (low, jl, high), and extends the sign from edx (lo) where ours takes esi (v). Branch counts and other spellings of the three tests do not change either.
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
        long v = (long)node->lo;
        if (v < prev)
            return 0;
        long diff = v - prev;
        if (diff == 1)
            ++saved;
        if (node->lo != (signed char)node->lo && (signed char)diff == diff)
            saved += tp.size() - 1;
        node = node->next;
        prev = v;
    }
    return saved;
}
