// Inserts a call to the library's memory-coloring helper for a pointer and a size before a tuple.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagFUNC;
enum PadType { PAD_0 };
extern TupleType g_103e79a8;
extern TupleType g_103e79ac;
tagSYMBOL *libentry(const char *, int, unsigned long);
const char *ColorMemoryFunctionName(int, PadType);
// @ 0x101c6420 forced frame align pad
void ColorMemoryLib(tagFUNC *fn, Tuple *addr, Tuple *size, int kind, Tuple *where, PadType pad)
{
    const char *name = ColorMemoryFunctionName(kind, pad);
    tagSYMBOL *lib = libentry(name, 0, 0);
    Tuple *code = Tuple::MakeCodeAddr(0x505, lib);
    Tuple *call = Tuple::MakeCall(0x545, g_103e79a8, 0, code, 4, Tuple::InsertBefore, where);
    Tuple *arg = Tuple::MakeTmpUnary(0x50d, addr->type, addr, Tuple::InsertBefore, call);
    Tuple::AppendSrc(call, arg->dst);
    arg = Tuple::MakeTmpUnary(0x50d, g_103e79ac, size, Tuple::InsertBefore, arg);
    Tuple::AppendSrc(call, arg->dst);
}
