// Exception-handling state changes: a MakeExcept tuple that sets the EH state from one value to another.
#include "tuple.h"

struct _eh_info;
extern TupleType g_103fa630;
char *__fastcall getmem(unsigned int pool, unsigned int size);

// The record the new tuple carries in field_3c.
struct EhStateChange {
    int field_0;
    _eh_info *info;
    int from;
    int to;
};

// @ 0x100b9ca0 open 90% frame: original has the double-aligned frame (and esp, -8; push ecx pad) that no source of the function gives; body is otherwise identical
Tuple *__fastcall EhgUpdateEhState(int from, int to, _eh_info *info, Tuple *where)
{
    Tuple *e = Tuple::MakeExcept(0x581, g_103fa630);
    Tuple::AppendSrc(e, Tuple::MakeIntConst(g_103fa630, (__int64)from));
    // link e in right after where
    e->next = where->next;
    where->next = e;
    e->prev = where;
    e->next->prev = e;
    EhStateChange *rec = (EhStateChange *)getmem(0, 0x1c);
    e->field_3c = (int)rec;
    rec->info = info;
    ((EhStateChange *)e->field_3c)->from = from;
    ((EhStateChange *)e->field_3c)->to = to;
    return e;
}
