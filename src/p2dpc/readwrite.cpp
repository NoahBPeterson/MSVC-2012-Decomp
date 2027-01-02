#include "tuple.h"

struct ptrInfo;
class DPCCodeEmitter {
protected:
    static int UseDwordType(Tuple *);
    void GenReadDword(Tuple *, Tuple *);
    void GenReadDouble(Tuple *, Tuple *);
    void GenReadMultibyte(Tuple *, Tuple *);
    template<int N> void GenReadWrite(int, unsigned, const ptrInfo &, Tuple *);
};

template <int N>
void DPCCodeEmitter::GenReadWrite(int a, unsigned int b, const ptrInfo &pi, Tuple *t)
{
    Tuple *operand = t->src;
    Tuple *dst = t->dst;
    Tuple *src = operand->src;
    if (UseDwordType(dst))
        GenReadDword(dst, a ? src : 0);
    else if (dst->type.bits == 0x5008)
        GenReadDouble(dst, src);
    else
        GenReadMultibyte(dst, src);
}

// @ 0x10227ef0 forced frame align pad; reg t edx
template void DPCCodeEmitter::GenReadWrite<1>(int, unsigned int, const ptrInfo &, Tuple *);
