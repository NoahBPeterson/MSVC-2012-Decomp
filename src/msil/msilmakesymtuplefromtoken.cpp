// Makes the tuple a metadata token stands for: a code address for a function, else a variable of the pointer type.
#include "fesymbol.h"
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
struct tagCILMETASCOPE;
tagSYMBOL *MSILMakeSsrFromToken(tagCILMETASCOPE *, unsigned long);
tagSYM *SymMakeUserVar(tagSYMBOL *);
// @ 0x101ff5a0 forced frame align pad
Tuple *MSILMakeSymTupleFromToken(tagCILMETASCOPE *scope, unsigned long token)
{
    tagSYMBOL *sym = MSILMakeSsrFromToken(scope, token);
    Tuple *t;
    if (sym->storage == 4) {
        t = Tuple::MakeCodeAddr(0x505, sym);
        t->token = token;
    } else {
        CContext *state = &tlsContext;
        __assume(state != 0);
        t = Tuple::MakeSym(0x4fd, ((TupleType &)state->pointerType), SymMakeUserVar(sym));
    }
    return t;
}
