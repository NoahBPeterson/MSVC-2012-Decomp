// Finds a free bit in the flag variables that tell which objects need their destructor, and makes a new variable when all are used.
enum tagMEMPOOL { POOL_0, POOL_SYMBOLS = 0x12 };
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
    int line;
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
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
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
struct tagEDGE {
    tagEDGE *next;
    tagEDGE *next_in;
    int field_8;
    struct tagBLOCK *block;
};
struct tagBLOCK {
    int field_0;
    tagBLOCK *next;
    tagEDGE *in;
    tagEDGE *out;
    int field_10, field_14;
    unsigned flags;
    Tuple *first;
    Tuple *last;
    char field_24[0xc];
    struct tagFUNC *func;
    char field_34[0x3c];
    int state;
};
struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;
    char field_c[0x24];
    struct FUNCENTRY *entries;
    char field_34[0x30];
    int uses;
    char field_68[0x7c];
    union { unsigned flags; unsigned char low; };
};
struct EHFLAG {
    EHFLAG *next;
    tagSYM *sym;
    unsigned long mask;
};
struct TLSSTATE {
    char field_0[0xdb0c];
    Tuple *insert;
    char field_db10[0x10];
    tagSYM *flag_sym;
    char field_db24[0x20];
    EHFLAG *flags;
    char field_db48[0x17c];
    tagFUNC *func;
};
extern __declspec(thread) TLSSTATE tls_8;

#include "accessors.h"
extern TupleType g_103fa54c;
char *getmem(unsigned pool, unsigned size);
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
tagSYM *SymMakeUserVar(tagSYMBOL *);
// @ 0x101931c0 forced 0,3,4,6,7,1,2,5; frame align on; copyprop L11#7 off
static __forceinline tagSYM *FlagSym(TLSSTATE *state) { return state->flag_sym; }
void allocate_ehflag(unsigned long *mask, tagSYM **sym)
{
    EHFLAG *flag = tls_8.flags;
    if (!flag || !(flag->mask << 1)) {
        flag = (EHFLAG *)getmem(POOL_0, sizeof(EHFLAG));
        flag->next = tls_8.flags;
        flag->mask = 1;
        flag->sym = SymMakeUserVar(newname(2, 4, 1, POOL_0, 4, 0));
        tls_8.flag_sym = flag->sym;
        tagFUNC *func = tls_8.func;
        if (func->flags & 0x200000 && !(func->low & 0x20)) {
            FlagSym(&tls_8)->field_a |= 4;
            tls_8.flag_sym->field_a |= 1;
        }
        tls_8.flags = flag;
        tls_8.insert = Tuple::MakeUnary(0x510, g_103fa54c, Tuple::MakeSym(0x4fc, g_103fa54c, flag->sym),
                                        Tuple::MakeIntConst(g_103fa54c, 0), Tuple::InsertAfter, tls_8.insert);
        *(unsigned short *)&tls_8.insert->line = 0;
        *(unsigned *)&tls_8.insert->dst->block |= 0x2000;
    } else
        flag->mask <<= 1;
    *mask = flag->mask;
    *sym = flag->sym;
}
