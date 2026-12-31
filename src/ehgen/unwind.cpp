// Exception-handling code generation.
#include "tuple.h"

struct tagBLOCK;


extern TupleType g_103fa630;

// @ 0x10251040 forced frame align pad
Tuple *__fastcall EhgMdMakeLocalUnwindArg(int arg, Tuple *b, Tuple *c)
{
    *(unsigned short *)((unsigned char *)c->field_2c + 0x47) |= 1;
    *(unsigned short *)((unsigned char *)c->field_2c + 0x47) |= 8;
    return Tuple::MakeTmpUnary(0x50d, *(TupleType *)&g_103fa630.bits, Tuple::MakeLabelRef(c, (int)b), Tuple::InsertBefore, b);
}
