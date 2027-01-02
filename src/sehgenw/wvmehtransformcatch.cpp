// build: /Zc:wchar_t-
#include "func.h"
#include "accessors.h"
#include "context.h"
#include "tuple.h"
CHECKED_READ(line)
// Wraps a managed catch handler in a try with a fault handler, so that its states nest properly.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct EhLink { int state; tagSYMBOL *sym; int field_8[3]; int depth; unsigned char flags; char field_19[3]; };
extern TupleType g_103fa150;
char *getmem(unsigned pool, unsigned size);
int WvmEHIsUnmanaged(tagSYMBOL *);
__declspec(noreturn) void assert(const unsigned short *, int);
static __forceinline Tuple *MakeEh(unsigned long opcode)
{
    Tuple *t = Tuple::MakeExcept(opcode, g_103fa150);
    t->done = 1;
    t->field_3c = (int)getmem(0, sizeof(EhLink));
    ((EhLink *)t->field_3c)->flags |= 1;
    return t;
}
// @ 0x100c4df0 forced 0,9,1,2,3,4,5,6,7/8; frame align pad
void WvmEHTransformCatch(Tuple *handler, Tuple *unused, Tuple *end, int depth)
{
    if (!WvmEHIsUnmanaged(((EhLink *)handler->field_3c)->sym))
        return;
    unsigned short line = handler->line;
    tlsContext.line = line;
    if (handler->line)
        tlsContext.sourceLine = handler->line + tlsContext.func->firstLine;
    Tuple::InsertAfter(handler, MakeEh(0x57d));
    Tuple::InsertAfter(handler, MakeEh(0x57d));
    Tuple *last = Tuple::FindPrevInstr(end);
    tlsContext.line = last->line;
    if (last->line)
        tlsContext.sourceLine = Read_line(last) + tlsContext.func->firstLine;
    Tuple *catchTuple = Tuple::MakeExcept(0x57e, g_103fa150);
    catchTuple->done = 1;
    catchTuple->field_3c = (int)getmem(0, sizeof(EhLink));
    ((EhLink *)catchTuple->field_3c)->sym = 0;
    ((EhLink *)catchTuple->field_3c)->state = -1;
    ((EhLink *)handler->field_3c)->depth = depth;
    ((EhLink *)catchTuple->field_3c)->depth = depth;
    ((EhLink *)catchTuple->field_3c)->flags |= 1;
    Tuple::InsertBefore(end, catchTuple);
    Tuple::InsertBefore(end, MakeEh(0x57f));
    Tuple::InsertBefore(end, MakeEh(0x586));
    Tuple::InsertBefore(end, MakeEh(0x57f));
    if (tlsContext.handlerCount < depth)
        tlsContext.handlerCount = depth;
    if (tlsContext.handlerCount >= 0x1000)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\sehgenw.c", 0x181);
}
