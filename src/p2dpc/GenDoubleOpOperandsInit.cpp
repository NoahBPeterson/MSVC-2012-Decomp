class Tuple;
template <int N, class T> class UTCPoolAllocator;
namespace std {
template <class T, class A> class vector { public: void push_back(T const &); };
}
struct VecOwner8 {
    char field_0[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *vec;
};
extern char g_1003dcec[];
extern char g_10019430[];
extern char g_1003afdc[];
extern char g_1003dabc[];
extern char g_10028538[];
extern char g_1003dac8[];

// Operand list node: field_30 of the tuple heads it, field_4 links to the next.
struct OpNode {
    char field_0[4];
    OpNode *next;               // +0x4
    char field_8[4];
    unsigned char kind;         // +0xc
};
class Tuple { public: char field_0[0x30]; OpNode *ops; };

struct DPCCodeEmitter {
    struct TextBuffer {
        template <class T> void __thiscall Append(T v);
        void __cdecl Format(const char *, ...);
        void __thiscall NewLine();
    };
    char field_0[0xc];
    Tuple *first;               // +0xc, pushed to the output vector
    void *symmap;               // +0x10
    VecOwner8 *tupleVecOwner;   // +0x14
    TextBuffer text;            // +0x18
protected:
    void __thiscall GenVarUse(OpNode *, int, int, int);
    void __thiscall GenDoubleUse(OpNode *, int);
    void __thiscall GenDoubleOpOperandsInit(Tuple *);
};

// @ 0x1022f900 open 89% frame: original has the link-decided 4-byte pad slot (second push ecx) and prologue push edi; this/&text land in swapped ebx/edi, body otherwise identical. Tried: hoisted &text pointer (85%), i++ in Format (86%), op declared first / do-while with i after the guard (82%: right regs, but i reuses the arg slot), unsigned i, loop-local reference (no change)
void __thiscall DPCCodeEmitter::GenDoubleOpOperandsInit(Tuple *t)
{
    int i = 0;
    for (OpNode *op = t->ops; op; op = op->next) {
        text.Format(g_1003dcec, i);
        text.Append<char *>(g_10019430);
        if (op->kind == 8) {
            GenVarUse(op, 1, 0, 0);
            text.Append<char *>(g_1003afdc);
        } else {
            text.Append<char *>(g_1003dabc);
            GenDoubleUse(op, 1);
            text.Append<char *>(g_10028538);
            GenDoubleUse(op, 0);
            text.Append<char *>(g_1003dac8);
        }
        tupleVecOwner->vec->push_back(first);
        text.NewLine();
        i++;
    }
}
