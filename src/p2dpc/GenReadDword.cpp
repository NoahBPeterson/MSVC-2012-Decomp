class Tuple;
template <int N, class T> class UTCPoolAllocator;
namespace std {
template <class T, class A> class vector { public: void push_back(T const &); };
}
struct VecOwner8 {
    char field_0[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *vec;
};
extern char g_10019430[];
extern char g_1002853c[];
extern char g_1002bb2c[];
extern char g_1003afdc[];
extern char g_1003da20[];

struct DPCCodeEmitter {
    struct TextBuffer {
        template <class T> void __thiscall Append(T v);
        void __thiscall NewLine();
    };
    char field_0[0xc];
    Tuple *first;               // +0xc, pushed to the output vector
    void *symmap;               // +0x10
    VecOwner8 *tupleVecOwner;   // +0x14
    TextBuffer text;            // +0x18
    char field_19[0xec - 0x19];
    unsigned field_ec;
protected:
    void __thiscall GenVarUse(Tuple *, int, int, int);
    void __thiscall GenMemResourceLoad(Tuple *, unsigned, int);
    void __thiscall GenReinterpreter(Tuple *);
    void __thiscall GenReadDword(Tuple *, Tuple *);
};

// @ 0x10232480 open 89% frame: only the 4-byte alignment padding (push ecx / pop ecx) differs; body is otherwise identical
void __thiscall DPCCodeEmitter::GenReadDword(Tuple *t, Tuple *dst)
{
    if (*(unsigned char *)(*(char **)((char *)t + 0x24) + 0x50) & 1) {
        GenVarUse(t, 0, 1, 0);
        text.Append<char *>(g_10019430);
        if (field_ec)
            GenMemResourceLoad(dst, 0, 1);
        else
            text.Append<char *>(g_1003da20);
        text.Append<char *>(g_1003afdc);
        tupleVecOwner->vec->push_back(first);
        text.NewLine();
    }
    GenVarUse(t, 0, 0, 0);
    text.Append<char *>(g_10019430);
    GenReinterpreter(t);
    text.Append<char *>(g_1002bb2c);
    GenMemResourceLoad(dst, 0, 0);
    text.Append<char *>(g_1002853c);
    text.Append<char *>(g_1003afdc);
    tupleVecOwner->vec->push_back(first);
    text.NewLine();
}
