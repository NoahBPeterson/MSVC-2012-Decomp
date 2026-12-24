// build: /Zc:wchar_t-
// The value of an operand that is a constant, or a symbol whose definition copies one.
struct tagSYM;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char field_d[0x24 - 0xd];
    tagSYM *sym;
    int value;                                      // 0x28
    char field_2c[4];
    Tuple *src;
    static Tuple *FindDefSym(Tuple *, tagSYM *, Tuple **);
};
__declspec(noreturn) void assert(const unsigned short *, int);
#define P2DPC L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp"

// @ 0x10234380 forced 0,1,2,5,7,8,9,6,4,3; reg _def$1 ecx
extern "C" int sub_10234380(Tuple *t, Tuple *operand, Tuple **definition)
{
    Tuple *def;
    if (operand->kind == 7) {
        def = 0;
    } else {
        Tuple *dst;
        def = Tuple::FindDefSym(t, operand->sym, &dst);
        if (def->opcode != 0x50d)
            assert(P2DPC, 0x2bc);
        operand = def->src;
        if (operand->kind != 7)
            assert(P2DPC, 0x2bd);
    }
    int value = operand->value;
    if (definition)
        *definition = def;
    return value;
}
