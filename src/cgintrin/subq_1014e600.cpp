// @ 0x1014e600 forced 0,2,3,4,5,7/1,6; frame align on
// CgiStringEndMain: finds the end of a string (wide when `wide` is set): copies the pointer, backs it up by one
// character, and emits a loop that advances it until the character it points to is zero.
#include "tuple.h"

struct LabelTuple { char field_0[0x2c]; struct LabelSymbol *symbol; };
#pragma pack(push, 1)
struct LabelSymbol {
    char field_0[0x47];
    unsigned short flags;
};
#pragma pack(pop)
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;
};
struct ThreadState {
    char field_0[0xdcf4];
    int field_dcf4;
    char field_dcf8[0x113f4 - 0xdcf8];
    char *field_113f4;
};
extern __declspec(thread) ThreadState tls_0;
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern TupleType g_103fa5bc;
extern TupleType g_103fa5c8;
extern TupleType g_103fa5cc;
extern TupleType g_103fa608;

unsigned long LoMOVorLEA(Tuple *t);
tagSYMBOL *newlabel();
unsigned MscGetSrcPasIndex(Tuple *t);

Tuple *CgiStringEndMain(Tuple *where, Tuple *string, int wide)
{
    TupleType type = string->type;
    TupleType charType;
    int size;
    if (wide) {
        charType = g_103fa5c8;
        size = 2;
    } else {
        charType = g_103fa5cc;
        size = 1;
    }
    Tuple *address = Tuple::MakeTmpUnary(LoMOVorLEA(string), type, string, Tuple::InsertBefore, where);
    Tuple *cursor = Tuple::MakeTmpVar(type);
    Tuple::MakeUnary(0x13b, type, cursor, address->dst, Tuple::InsertBefore, where);
    Tuple::MakeBinary(0x29e, type, cursor, cursor, Tuple::MakeIntConst(g_103fa5bc, size), Tuple::InsertBefore, where);

    Tuple *label = Tuple::MakeLabel(newlabel());
    ((LabelTuple *)label)->symbol->flags |= 4;
    Tuple::InsertBefore(where, label);
    Tuple::MakeBinary(3, type, cursor, cursor, Tuple::MakeIntConst(g_103fa5bc, size), Tuple::InsertBefore, where);
    Tuple *pointer = Tuple::MakeTmpUnary(0x13b, type, cursor, Tuple::InsertBefore, where)->dst;

    unsigned pas = tls_0.field_dcf4 && !FWvmSafe.value ? MscGetSrcPasIndex(where) : 0;
    Tuple *character = Tuple::MakeIndir(0x4fe, charType, 0, 0, pointer, 0, pas, 0xff);
    Tuple *flags = Tuple::MakeTmpReg(g_103fa608);
    flags->reg = (tagSYM *)(tls_0.field_113f4 + 0x89e4);
    Tuple *compare = Tuple::MakeBinary(0x32, charType, flags, character, Tuple::MakeIntConst(charType, 0),
                                       Tuple::InsertBefore, where);
    flags->sym->definition = compare;
    Tuple::MakeBranch(0xff, 2, label, compare->dst, compare, Tuple::InsertBefore, where);
    return Tuple::MakeTmpUnary(0x13b, type, cursor, Tuple::InsertBefore, where)->dst;
}
