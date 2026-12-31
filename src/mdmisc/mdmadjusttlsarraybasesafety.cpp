// Marks a TLS-array base load safe, or makes it read the thread's TLS array through a fresh temporary.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
enum tagMEMPOOL { POOL_0 };
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
struct tagSYMBOL;
tagSYMBOL *libname(char *, unsigned int, long, int);
static __forceinline unsigned short SizeOf(const TupleType &type)
{
    return *(const unsigned short *)&type.bits & 0xfff;
}
// @ 0x10252b50 exact
void MdmAdjustTlsArrayBaseSafety(Tuple *t, int safe)
{
    if (safe) {
        t->intrinNum = 0xb9e;
        return;
    }
    t->intrinNum = 0xb9f;
    CContext *state = &tlsContext;
    __assume(state != 0);
    Tuple *var = Tuple::MakeUserVar(libname("_tls_array", 3, SizeOf(((TupleType &)state->pointerType)), 0));
    Tuple *load = Tuple::MakeTmpUnary(0x50d, var->type, var, Tuple::InsertBefore, t);
    load->dst->sym->def = load;
    Tuple::AppendSrc(t, Tuple::Copy(load->dst, POOL_0));
}
