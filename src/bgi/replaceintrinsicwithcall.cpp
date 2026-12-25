// Replaces an intrinsic by a call to its checked wrapper with the same sources and destinations.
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
    unsigned short field_22;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *Copy(Tuple *, enum tagMEMPOOL);
    static Tuple *MakeSymSet(unsigned);
    static void Unlink(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
};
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
struct tagFUNC { char field_0[0x48]; int lineBase; };
struct ThreadState {
    char field_0[0xdcb0 - 0x0];
    unsigned field_dcb0;
    char field_dcb4[0xdcbc - 0xdcb4];
    unsigned field_dcbc;
};
extern __declspec(thread) ThreadState tls_0;
enum tagMEMPOOL { POOL_0 };
extern TupleType g_103e79ac;
char *IntrinsicWrapperName(unsigned short);
tagSYMBOL *GetWrapper(const char *);
void ChangeSymDef(tagSYM *, Tuple *);
#include "accessors.h"
CHECKED_READ(line)
// The line of the first use below. The reference and the __assume are invented: they leave an empty place in the
// instruction list, and with it the next read is far enough from the function's start to get ecx, the register `fn`
// came in.
static __forceinline unsigned short LineOf(Tuple *t)
{
    unsigned short &line = t->line;
    __assume(&line != 0);
    return line;
}
CHECKED_READ(intrinNum)
// @ 0x101c8c10 exact
void ReplaceIntrinsicWithCall(tagFUNC *fn, Tuple *t)
{
    tls_0.field_dcbc = LineOf(t);
    if (Read_line(t))
        tls_0.field_dcb0 = Read_line(t) + fn->lineBase;
    Tuple *code = Tuple::MakeCodeAddr(0x505, GetWrapper(IntrinsicWrapperName(Read_intrinNum(t))));
    Tuple *call = Tuple::MakeCall(0x545, g_103e79ac, 0, code, 0, Tuple::InsertBefore, t);
    for (Tuple *s = t->src; s; s = s->next)
        Tuple::AppendSrc(call, Tuple::Copy(s, POOL_0));
    for (Tuple *d = t->dst; d; d = d->next) {
        if (d->kind == 0xb)
            Tuple::AppendDst(call, Tuple::MakeSymSet((unsigned)d->sym));
        else {
            Tuple::AppendDst(call, Tuple::Copy(d, POOL_0));
            if (d->sym && d->sym->def == t)
                ChangeSymDef(d->sym, call);
        }
    }
    Tuple::Unlink(t);
}
