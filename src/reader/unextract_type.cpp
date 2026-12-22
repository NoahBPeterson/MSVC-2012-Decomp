// build: /Zc:wchar_t-
#include "tuple.h"
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[15];
    Tuple *definition;
};
__declspec(noreturn) void assert(const unsigned short *, int);

// @ 0x10191d50 forced 0,1,4,5,6,7,8,11,13,2,3,15,14,17,12,9/16,10; reg t edi; reg def ebx
TupleType RdrGetUnextractType(Tuple *t)
{
    switch (t->kind) {
    case 1: case 2:
        if (t->kind == 1 && t->reg && t->sym->kind == 3 && t->sym->definition) {
            Tuple *def = t->sym->definition;
            if (!t->type.IsCompatibleWith(def->dst->type))
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\reader.c", 0x1d68);
            if (def->opcode == 0x510 || def->opcode == 0x514)
                return RdrGetUnextractType(def->src);
        }
        break;
    case 6:
        break;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\reader.c", 0x1d73);
    }
    return t->type;
}
