// build: ltcg
// Size checks for tuple operands, intrinsic pointers and typed elements.
struct tagSYM;
class Tuple {
public:
    void *field_0;
    Tuple *next;
    char field_8[0x28];
    Tuple *src, *dst;
    char field_38[0x10];
    unsigned short intrinsic;
};

#include "pool.h"
#include <map>

enum BASE_TYPE_ID_TYPE { BT_DOUBLE_SIZE = 5 };
template <int N, class T> class UTCPoolAllocator;
namespace std {
template <class T, class A> class vector { public: void push_back(T const &); };
}
struct VecOwner7 {
    char field_0[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *vec;
};
// Keep the operand selector visible: the math-size query reuses its input.
extern "C" __declspec(noinline) Tuple *sub_10234230(Tuple *t, unsigned which)
{
    switch (t->intrinsic) {
    case 0x94e:
    case 0x96d: case 0x96e: case 0x96f: case 0x970: case 0x971: case 0x972:
    case 0xb7e: case 0xb7f: case 0xb80: case 0xb81:
        return t->src;
    case 0x9d1: case 0xa18:
        return t->src->next->next;
    case 0xb7c: case 0xb7d:
        return which == 1 ? t->src : t->src->next;
    case 0x96c: case 0x982: case 0x98e: case 0x9b9: case 0x9c1: case 0x9c7:
    case 0x9d8: case 0xa00: case 0xa08: case 0xa0e: case 0xa1f:
        return t->src->next;
    }
    return 0;
}

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template <class T> void Append(T);
        void __cdecl Format(const char *, ...);
        void NewLine();
    };
    char field_0[0xc];
    Tuple *first;
    void *symmap;
    VecOwner7 *tupleVecOwner;
    TextBuffer text;
    char field_19[0xe8 - 0x19];
    unsigned field_e8;
protected:
    template <int N> void GenSizeCheck(Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    void GenVarUse(Tuple *, int, int, int);
    static unsigned GetTupHLSLSize(Tuple *);
    static unsigned GetMathOpPtrToSize(Tuple *);
    static unsigned GetSymHLSLSize(tagSYM *);
};


// The compiler's integer template-argument encoding is unusual: N=0 becomes
// $0A and N=1..4 become $00..$03.
template <int N>
void DPCCodeEmitter::GenSizeCheck(Tuple *t, unsigned key, BASE_TYPE_ID_TYPE bt, unsigned count)
{
    typedef std::map<unsigned, long, std::less<unsigned>,
                     UTCPoolAllocator<8, std::pair<unsigned, long> > > Map;
    Map::iterator it;
    Tuple *tv;
    unsigned tupsize;
    unsigned symsize;
    if (N < 2) {
        tv = (N == 1 ? t->dst : t->src)->src;
        tupsize = GetTupHLSLSize(t);
    } else {
        tv = sub_10234230(t, N == 4 ? 2 : 1);
        if (N == 2)
            tupsize = 4;
        else if (N == 3)
            tupsize = GetMathOpPtrToSize(t);
        else
            tupsize = (bt == BT_DOUBLE_SIZE ? 8 : 4) * count;
    }
    it = ((Map *)symmap)->find(key);
    // The map's payload sits 0x34 into its tree node; read the symbol key from there.
    struct SymbolNode { char pad[0x34]; tagSYM *sym; };
    SymbolNode *node = (SymbolNode *)it._Ptr;
    symsize = GetSymHLSLSize(node->sym);
    if (field_e8) {
        symsize >>= 2;
        tupsize >>= 2;
    }
    text.Append("if(");
    GenVarUse(tv, 1, 0, 0);
    text.Format("<=%d) {", symsize - tupsize);
    tupleVecOwner->vec->push_back(first);
    text.NewLine();
}

// @ 0x10227fd0 forced frame align pad
template void DPCCodeEmitter::GenSizeCheck<1>(Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
// @ 0x10228070 forced frame align pad
template void DPCCodeEmitter::GenSizeCheck<2>(Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
// @ 0x10228110 forced frame align pad
template void DPCCodeEmitter::GenSizeCheck<3>(Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
// @ 0x102281b0 exact
template void DPCCodeEmitter::GenSizeCheck<4>(Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
// @ 0x10228260 forced frame align pad
template void DPCCodeEmitter::GenSizeCheck<0>(Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
