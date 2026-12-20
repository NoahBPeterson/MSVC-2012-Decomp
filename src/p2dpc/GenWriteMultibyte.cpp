// Declared locally: this file only needs the members used below.
class Tuple;
template <int N, class T> class UTCPoolAllocator;
namespace std {
template <class T, class A> class vector { public: void push_back(T const &); };
}
struct VecOwner7 {
    char field_0[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *vec;
};

struct tagSYMOWNER { char pad[0x50]; unsigned char field_50; };
struct tagSYMDEF { char pad[0xc]; tagSYMOWNER *field_c; char pad2[0x28 - 0x10]; int field_28; };
class Tuple {
public:
    char pad[0x10];
    unsigned short field_10;
    char pad2[0x24 - 0x12];
    tagSYMDEF *field_24;
};

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        void NewLine();
    };
    char field_0[0xc];
    Tuple *first;                                   // +0xc, pushed to the output vector
    void *symmap;                                   // +0x10
    VecOwner7 *tupleVecOwner;                       // +0x14, its +0x7c is the vector
    TextBuffer text;                                // +0x18
    char field_19[0xec - 0x18 - 1];
    unsigned field_ec;

protected:
    void GenMemResourceStoreStart(Tuple *, unsigned, int);
    void GenMemResourceStoreComplete();
    void GenArrayUse(Tuple *, unsigned, int);
    void GenWriteMultibyte(Tuple *, Tuple *);
};

// @ 0x10233b20 open 95% other: whole body; original does signed /4 as push 4/pop ebx/idiv and reuses bl for the &4 test, stock build emits cdq/and/add/sar and an immediate test; same as 0x101cea50
void DPCCodeEmitter::GenWriteMultibyte(Tuple *dst, Tuple *src)
{
    unsigned size = src->field_10 & 0xfff;
    int base = src->field_24->field_28 / 4;
    if (src->field_24->field_c->field_50 & 4) {
        for (unsigned i = 0; i < size >> 2; i++) {
            if (field_ec) {
                GenMemResourceStoreStart(dst, i, 1);
                GenArrayUse(src, base + i, 1);
                GenMemResourceStoreComplete();
                tupleVecOwner->vec->push_back(first);
                text.NewLine();
            }
        }
    }
    for (unsigned j = 0; j < size >> 2; j++) {
        GenMemResourceStoreStart(dst, j, 0);
        GenArrayUse(src, base + j, 0);
        GenMemResourceStoreComplete();
        tupleVecOwner->vec->push_back(first);
        text.NewLine();
    }
}
