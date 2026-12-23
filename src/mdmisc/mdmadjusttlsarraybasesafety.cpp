// Marks a TLS-array base load safe, or makes it read the thread's TLS array through a fresh temporary.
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
enum tagMEMPOOL { POOL_0 };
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
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static Tuple *Copy(Tuple *, enum tagMEMPOOL);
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
struct tagSYMBOL;
struct STATE {
    char field_0[0xdc98];
    TupleType ptrType;
};
extern __declspec(thread) STATE tls_8;
tagSYMBOL *libname(char *, unsigned int, long, int);
extern char g_1003f26c[];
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
    STATE *state = &tls_8;
    __assume(state != 0);
    Tuple *var = Tuple::MakeUserVar(libname(g_1003f26c, 3, SizeOf(state->ptrType), 0));
    Tuple *load = Tuple::MakeTmpUnary(0x50d, var->type, var, Tuple::InsertBefore, t);
    load->dst->sym->def = load;
    Tuple::AppendSrc(t, Tuple::Copy(load->dst, POOL_0));
}
