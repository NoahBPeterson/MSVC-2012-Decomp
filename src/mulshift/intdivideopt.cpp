// mulshift.obj: when an integer divide by a constant can be rewritten as a multiply and shifts.

class Tuple {
public:
    char field_0[4];
    Tuple *next;                    // 0x04: the divisor
    char field_8[0x28 - 0x08];
    int low;                        // 0x28: the low word of the divisor's value
    int high;                       // 0x2c
    Tuple *src;                     // 0x30
};

inline int Abs(int v)
{
    if (v < 0)
        return -v;
    return v;
}

// The rewrite needs a divisor that is not zero and not a power of two.
// @ 0x101583c0 open 72% schedule: the original's two negations are cold blocks after the returns, reached by js with the common case falling through, and its zero test is a signed jle; no force of this build places them so
int __fastcall MsIntDivideOptimization(Tuple *t)
{
    Tuple *d = t->src->next;
    if ((d->low | d->high) == 0)
        return 0;
    int v = d->low;
    if (Abs(v) == 0)
        return 1;
    if ((Abs(v) & (Abs(v) - 1)) == 0)
        return 0;
    return 1;
}
