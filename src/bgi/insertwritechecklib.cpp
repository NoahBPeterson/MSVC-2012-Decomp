// Inserts a call to the library's write check for a destination and a size before a tuple.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagFUNC { char field_0[0x48]; int lineBase; };
// The line of the first use below. The reference and the __assume are invented: they keep this read apart from the next
// one, and move that one out of the ten instructions after BreakSDSU in which the compiler leaves eax to its result.
static __forceinline unsigned short LineOf(Tuple *t)
{
    unsigned short &line = t->line;
    __assume(&line != 0);
    return line;
}
extern TupleType g_103e79a8;
extern TupleType g_103e79ac;
tagSYMBOL *libentry(const char *, int, unsigned long);
Tuple *BreakSDSU(Tuple *);
// @ 0x101c81e0 exact
void InsertWriteCheckLib(tagFUNC *fn, Tuple *t, Tuple *dst, Tuple *size)
{
    Tuple *at = BreakSDSU(t);
    ((unsigned &)tlsContext.line) = LineOf(at);
    if (at->line)
        ((unsigned &)tlsContext.sourceLine) = at->line + fn->lineBase;
    tagSYMBOL *lib = libentry("_guard_check_write", 0, 0);
    Tuple *code = Tuple::MakeCodeAddr(0x505, lib);
    Tuple *call = Tuple::MakeCall(0x545, g_103e79a8, 0, code, 4, Tuple::InsertBefore, at);
    Tuple *arg = Tuple::MakeTmpUnary(0x50d, dst->type, dst, Tuple::InsertBefore, call);
    if (Tuple::HasVolatile(arg))
        Tuple::Volatilize(arg, 0);
    Tuple::AppendSrc(call, arg->dst);
    arg = Tuple::MakeTmpUnary(0x50d, g_103e79ac, size, Tuple::InsertBefore, call);
    Tuple::AppendSrc(call, arg->dst);
}
