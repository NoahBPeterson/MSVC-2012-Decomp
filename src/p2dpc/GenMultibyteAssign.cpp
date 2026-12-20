// Declared locally: this file only needs the members used below.
class Tuple;
template <int N, class T> class UTCPoolAllocator;
namespace std {
template <class T, class A> class vector { public: void push_back(T const &); };
}
struct VecOwnerMA {
    char field_0[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *vec;
};
extern char g_10019430[];
extern char g_1003da20[];
extern char g_1003afdc[];

struct tagSYMOWNERMA { char pad[0x50]; unsigned char field_50; };
struct tagSYMDEFMA { char pad[0xc]; tagSYMOWNERMA *field_c; char pad2[0x28 - 0x10]; int field_28; };
class Tuple {
public:
    char pad[0x10];
    unsigned short field_10;
    char pad2[0x24 - 0x12];
    tagSYMDEFMA *field_24;
};

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template <class T> void Append(T v);
        void NewLine();
    };
    char field_0[0xc];
    Tuple *first;                                   // +0xc, pushed to the output vector
    void *symmap;                                   // +0x10
    VecOwnerMA *tupleVecOwner;                      // +0x14, its +0x7c is the vector
    TextBuffer text;                                // +0x18

protected:
    void GenArrayUse(Tuple *, unsigned, int);
    void GenMultibyteAssign(Tuple *, Tuple *, int);
};

// @ 0x102315b0 open 88% other: original keeps signed /4 as push 4/pop ebx/idiv (ebx reused for both); /O1 here strength-reduces to cdq/and/sar, same as 0x10233b20
void DPCCodeEmitter::GenMultibyteAssign(Tuple *dst, Tuple *src, int isSigned)
{
    unsigned count = (dst->field_10 & 0xfff) >> 2;
    int dstBase = dst->field_24->field_28 / 4;
    int srcBase = src->field_24->field_28 / 4;
    if (isSigned) {
        if (count) {
            isSigned = dstBase - srcBase;
            do {
                GenArrayUse(dst, isSigned + srcBase, 1);
                text.Append<char *>(g_10019430);
                if (src->field_24->field_c->field_50 & 4)
                    GenArrayUse(src, srcBase, 1);
                else
                    text.Append<char *>(g_1003da20);
                text.Append<char *>(g_1003afdc);
                tupleVecOwner->vec->push_back(first);
                text.NewLine();
                srcBase++;
            } while (--count);
        }
    } else if (count) {
        isSigned = dstBase - srcBase;
        do {
            GenArrayUse(dst, srcBase + isSigned, 0);
            text.Append<char *>(g_10019430);
            GenArrayUse(src, srcBase, 0);
            text.Append<char *>(g_1003afdc);
            tupleVecOwner->vec->push_back(first);
            text.NewLine();
            srcBase++;
        } while (--count);
    }
}
