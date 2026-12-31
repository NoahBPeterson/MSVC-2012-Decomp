#include "tuple.h"
struct tagSYM { TupleType type; };
struct ptrInfo {
    char pad[0x20];
    tagSYM *sym;
};
extern TupleType g_103fa598;
class DPCCodeEmitter {
    char pad[0xd8];
    unsigned limit;
protected:
    template<int N> void GenReadWrite(int, unsigned, const ptrInfo &, Tuple *);
    static int UseDwordType(Tuple *);
    void GenWriteDword(Tuple *, Tuple *, TupleType);
    void GenWriteDouble(Tuple *, Tuple *, const char *, unsigned);
    void GenWriteMultibyte(Tuple *, Tuple *);
};

// @ 0x10227f50 forced frame align pad
template<int N>
void DPCCodeEmitter::GenReadWrite(int useOffset, unsigned id, const ptrInfo &p, Tuple *t)
{
    Tuple *offset = t->dst->src;
    Tuple *src = t->src;
    if (UseDwordType(src)) {
        const TupleType &type = id <= limit ? g_103fa598 : p.sym->type;
        Tuple *address = useOffset ? offset : 0;
        GenWriteDword(address, src, type);
    } else if (src->type.bits == 0x5008)
        GenWriteDouble(offset, src, 0, 0);
    else
        GenWriteMultibyte(offset, src);
}

template void DPCCodeEmitter::GenReadWrite<0>(int, unsigned, const ptrInfo &, Tuple *);
