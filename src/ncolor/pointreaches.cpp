// Does one tup reach another? Tups in the same block need the intra-block picture too.
extern __declspec(thread) unsigned *tls_f650;       // tup -> block
extern __declspec(thread) unsigned *tls_f670;       // tup -> enclosing loop level (loopstart.cpp)

int NColBlReachesBl(unsigned, unsigned);

// @ 0x100c9ff0 forced 0,1,2,3,5,4
int NColPointReachesPoint(unsigned from, unsigned to)
{
    unsigned b1 = tls_f650[from];
    unsigned b2 = tls_f650[to];
    if (b1 != b2)
        return NColBlReachesBl(b1, b2);
    // Equal or earlier positions in this block require a loop back edge.
    return from < to ? 1 : tls_f670[from] != 0;
}
