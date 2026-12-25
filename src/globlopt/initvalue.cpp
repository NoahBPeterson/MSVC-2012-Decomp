// Building the value a loop's induction variable starts from.

// The pool argument of Tuple::Copy is a tagMEMPOOL enum in the public symbol, not the int of the shared header.
enum tagMEMPOOL { MP_HEAP = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    char pad_14[0x1c];
    Tuple *src;

    static Tuple *MakeBlock();
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static void InsertListAfter(Tuple *where, Tuple *list);
    static void Free(Tuple *t);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
};

struct tagLOOP;
unsigned char __fastcall GoptCopyPropagation(Tuple *t);

struct LoopInfo {
    char pad[0x50];
    int value;
};
struct Loop {
    char pad[0x10];
    LoopInfo *info;
};

struct LoopState {
    char pad[0xde00];
    int initValue;
};
extern __declspec(thread) LoopState tls_8;

// @ 0x101597f0 exact
Tuple *__fastcall LoptGetInitValue(Tuple *t, tagLOOP *loop)
{
    Tuple *block = Tuple::MakeBlock();
    Tuple *u = Tuple::MakeUnary(0x510, t->type, t, t, Tuple::InsertListAfter, block);
    LoopState *state = &tls_8;
    __assume(state != 0);
    state->initValue = ((Loop *)loop)->info->value;
    GoptCopyPropagation(u);
    Tuple *src = u->src;
    __assume(src != 0);     // Invented: with it, the state's address gets the original's register.
    Tuple *copy = Tuple::Copy(src, MP_HEAP);
    Tuple::Free(block);
    Tuple::Free(u);
    return copy;
}
