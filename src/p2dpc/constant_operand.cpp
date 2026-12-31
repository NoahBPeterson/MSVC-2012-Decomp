// build: /Zc:wchar_t-
// The value of an operand that is a constant, or a symbol whose definition copies one.
#include "tuple.h"
struct tagSYM;
__declspec(noreturn) void assert(const unsigned short *, int);
#define P2DPC L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp"

// @ 0x10234380 forced 0,1,2,5,7,8,9,6,4,3; reg _def$1 ecx
int sub_10234380(Tuple *t, Tuple *operand, Tuple **definition)
{
    Tuple *def;
    if (operand->kind == 7) {
        def = 0;
    } else {
        Tuple *dst;
        def = Tuple::FindDefSym(t, operand->sym, &dst);
        if (def->opcode_u32 != 0x50d)
            assert(P2DPC, 0x2bc);
        operand = def->src;
        if (operand->kind != 7)
            assert(P2DPC, 0x2bd);
    }
    int value = operand->access;
    if (definition)
        *definition = def;
    return value;
}
