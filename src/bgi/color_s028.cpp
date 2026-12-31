// Local memory colouring in bgi.obj.
#include "tuple.h"
struct tagFUNC;
struct tagSYMBOL { char pad[0x24]; int size; };
struct tagSYM {
    char pad[8];
    unsigned char kind;
    tagSYMBOL *sym;
};
struct tagSYMLIST { tagSYMLIST *next; tagSYMBOL *sym; };
struct _tag_NSYMLIST { unsigned count; tagSYMLIST *head; };
enum MemoryType { MT_UNKNOWN, MT_ONE };
extern TupleType g_103e79ac;
tagSYM *SSGetBESym(tagSYMBOL *);
Tuple *AddressOfLocal(tagSYMBOL *, Tuple *);
void ColorMemory(tagFUNC *, Tuple *, Tuple *, int, unsigned __int64, Tuple *, MemoryType);

// @ 0x101c5f80 forced conv ?ColorMemory@@YIXPAUtagFUNC@@PAVTuple@@1H_K1W4MemoryType@@@Z dead=0; frame align pad
void ColorLocal(tagFUNC *func, tagSYMBOL *sym, int, unsigned __int64 value, Tuple *t)
{
    tagSYM *be = SSGetBESym(sym);
    int size = be->sym->size;
    Tuple *addr = AddressOfLocal(sym, t);
    MemoryType kind = be->kind == 5 ? MT_ONE : MT_UNKNOWN;
    ColorMemory(func, addr, Tuple::MakeIntConst(g_103e79ac, size), 2, value, t, kind);
}

// @ 0x101c5fe0 forced conv ?ColorLocal@@YIXPAUtagFUNC@@PAUtagSYMBOL@@H_KPAVTuple@@@Z dead=0,2
void ColorLocals(tagFUNC *func, _tag_NSYMLIST *list, Tuple *t)
{
    for (tagSYMLIST *p = list->head; p; p = p->next)
        ColorLocal(func, p->sym, 0, 0, t);
}
