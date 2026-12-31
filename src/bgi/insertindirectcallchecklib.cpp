// Inserts a call to the library's indirect-call check before a call and gives the checked target.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagFUNC;
extern TupleType g_103e79a8;
tagSYMBOL *libentry(const char *, int, unsigned long);
// @ 0x101c7700 exact
Tuple *InsertIndirectCallCheckLib(tagFUNC *fn, Tuple *target, Tuple *where)
{
    tagSYMBOL *lib = libentry("_guard_check_icall", 0, 0);
    Tuple *code = Tuple::MakeCodeAddr(0x505, lib);
    Tuple *call = Tuple::MakeCall(0x545, g_103e79a8, 0, code, 4, Tuple::InsertBefore, where);
    Tuple *tmp = Tuple::MakeTmpUnary(0x50d, target->type, target, Tuple::InsertBefore, call);
    Tuple::AppendSrc(call, tmp->dst);
    return tmp;
}
