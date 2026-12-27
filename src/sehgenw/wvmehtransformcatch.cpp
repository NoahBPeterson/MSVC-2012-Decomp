// build: /Zc:wchar_t-
#include "accessors.h"
CHECKED_READ(line)
// Wraps a managed catch handler in a try with a fault handler, so that its states nest properly.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line;
    short field_22;
    union { tagSYM *sym; unsigned char size; unsigned char done; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    struct EhLink *link;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *FindPrevInstr(Tuple *);
};
struct EhLink { int state; tagSYMBOL *sym; int field_8[3]; int depth; unsigned char flags; char field_19[3]; };
struct tagFUNC { char field_0[0x48]; int field_48; };
struct TLS0 {
    char field_0[0xdcb0];
    int line0;
    char field_dcb4[0xdcbc - 0xdcb4];
    int line;
    char field_dcc0[0xdccc - 0xdcc0];
    tagFUNC *func;
    char field_dcd0[0x1297c - 0xdcd0];
    int count;
};
extern __declspec(thread) TLS0 tls_0;
extern TupleType g_103fa150;
char *getmem(unsigned pool, unsigned size);
int WvmEHIsUnmanaged(tagSYMBOL *);
__declspec(noreturn) void assert(const unsigned short *, int);
static __forceinline Tuple *MakeEh(unsigned long opcode)
{
    Tuple *t = Tuple::MakeExcept(opcode, g_103fa150);
    t->done = 1;
    t->link = (EhLink *)getmem(0, sizeof(EhLink));
    t->link->flags |= 1;
    return t;
}
// @ 0x100c4df0 forced 0,9,1,2,3,4,5,6,7/8; frame align pad
void WvmEHTransformCatch(Tuple *handler, Tuple *unused, Tuple *end, int depth)
{
    if (!WvmEHIsUnmanaged(handler->link->sym))
        return;
    unsigned short line = handler->line;
    tls_0.line = line;
    if (handler->line)
        tls_0.line0 = handler->line + tls_0.func->field_48;
    Tuple::InsertAfter(handler, MakeEh(0x57d));
    Tuple::InsertAfter(handler, MakeEh(0x57d));
    Tuple *last = Tuple::FindPrevInstr(end);
    tls_0.line = last->line;
    if (last->line)
        tls_0.line0 = Read_line(last) + tls_0.func->field_48;
    Tuple *catchTuple = Tuple::MakeExcept(0x57e, g_103fa150);
    catchTuple->done = 1;
    catchTuple->link = (EhLink *)getmem(0, sizeof(EhLink));
    catchTuple->link->sym = 0;
    catchTuple->link->state = -1;
    handler->link->depth = depth;
    catchTuple->link->depth = depth;
    catchTuple->link->flags |= 1;
    Tuple::InsertBefore(end, catchTuple);
    Tuple::InsertBefore(end, MakeEh(0x57f));
    Tuple::InsertBefore(end, MakeEh(0x586));
    Tuple::InsertBefore(end, MakeEh(0x57f));
    if (tls_0.count < depth)
        tls_0.count = depth;
    if (tls_0.count >= 0x1000)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\sehgenw.c", 0x181);
}
