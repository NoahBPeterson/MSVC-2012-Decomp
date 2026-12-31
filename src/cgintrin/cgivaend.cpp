// Lowers va_end: stores a null pointer in the argument list variable.
#include "tuple.h"
struct tagSYM;
extern TupleType g_103fa5bc;
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
};
unsigned long LoMOVorLEA(Tuple *leaf);

extern const unsigned long SymExtractOpcode[];
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long opcode, long offset);
// @ 0x1024f7e0 forced frame align on; reg _pointer$1 edx; reg t296 eax
Tuple *CgiVaEnd(Tuple *t, Tuple **args)
{
    Tuple *list;
    Tuple *pointer = args[0];
    if (pointer->kind == 3) {
        tagSYM *sym = SymMakeEquiv(args[0]->sym, g_103fa5bc, 8, 0);
        list = Tuple::MakeSym(SymExtractOpcode[sym->kind], g_103fa5bc, sym);
    } else {
        Tuple *move = Tuple::MakeUnary(LoMOVorLEA(args[0]), g_103fa5bc, Tuple::MakeTmpVar(g_103fa5bc), pointer, Tuple::InsertBefore, t);
        list = Tuple::MakeIndir(0x4fe, g_103fa5bc, 0, 0, move->dst, 0, 1, 0xff);
    }
    return Tuple::MakeUnary(0x13b, g_103fa5bc, list, Tuple::MakeIntConst(g_103fa5bc, 0), Tuple::InsertBefore, t);
}
