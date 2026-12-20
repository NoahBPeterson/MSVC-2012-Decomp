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

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(unsigned b) : bits(b) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

struct tagSYMOWNER { char pad[0x50]; unsigned char field_50; };
class Tuple {
public:
    char pad[0xc];
    unsigned char field_c;
    char pad2[0x24 - 0xd];
    tagSYMOWNER *field_24;
};

extern TupleType g_103fa598;
extern char g_1002bb2c[];
extern char g_1002853c[];

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template <class T> void Append(T);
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
    void GenReinterpreter(TupleType);
    void GenVarUse(Tuple *, int, int, int);
    static int UseDwordType(TupleType);
    void GenWriteDword(Tuple *, Tuple *, TupleType);
};

// @ 0x10233a10 open 93% schedule: whole body; only the temp passed to GenReinterpreter differs (orig: push ecx before test, value in eax, ecx=esp; ours loads value into ecx, 1 byte longer)
void DPCCodeEmitter::GenWriteDword(Tuple *dst, Tuple *src, TupleType type)
{
    if (((1 << src->field_c) & 6) && (src->field_24->field_50 & 1) && field_ec) {
        GenMemResourceStoreStart(dst, 0, 1);
        GenReinterpreter(g_103fa598);
        text.Append<char *>(g_1002bb2c);
        GenVarUse(src, 1, 1, 0);
        text.Append<char *>(g_1002853c);
        GenMemResourceStoreComplete();
        tupleVecOwner->vec->push_back(first);
        text.NewLine();
    }
    GenMemResourceStoreStart(dst, 0, 0);
    GenReinterpreter(UseDwordType(type) ? type.bits : g_103fa598.bits); // builds the temp from bits: the copy-ctor forms came out larger
    text.Append<char *>(g_1002bb2c);
    GenVarUse(src, 1, 0, 0);
    text.Append<char *>(g_1002853c);
    GenMemResourceStoreComplete();
    tupleVecOwner->vec->push_back(first);
    text.NewLine();
}
