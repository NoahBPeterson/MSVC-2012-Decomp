// Inserts a call to the library's write check for a destination and a size before a tuple.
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
    static int HasVolatile(Tuple *);
    static Tuple *Volatilize(Tuple *, int);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
};
struct tagFUNC { char field_0[0x48]; int lineBase; };
struct ThreadState {
    char field_0[0xdcb0];
    unsigned line;
    int field_dcb4[2];
    unsigned offset;
};
extern __declspec(thread) ThreadState tls_0;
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
extern const char g_10027d68[];
tagSYMBOL *libentry(const char *, int, unsigned long);
Tuple *BreakSDSU(Tuple *);
// @ 0x101c81e0 exact
void InsertWriteCheckLib(tagFUNC *fn, Tuple *t, Tuple *dst, Tuple *size)
{
    Tuple *at = BreakSDSU(t);
    tls_0.offset = LineOf(at);
    if (at->line)
        tls_0.line = at->line + fn->lineBase;
    tagSYMBOL *lib = libentry(g_10027d68, 0, 0);
    Tuple *code = Tuple::MakeCodeAddr(0x505, lib);
    Tuple *call = Tuple::MakeCall(0x545, g_103e79a8, 0, code, 4, Tuple::InsertBefore, at);
    Tuple *arg = Tuple::MakeTmpUnary(0x50d, dst->type, dst, Tuple::InsertBefore, call);
    if (Tuple::HasVolatile(arg))
        Tuple::Volatilize(arg, 0);
    Tuple::AppendSrc(call, arg->dst);
    arg = Tuple::MakeTmpUnary(0x50d, g_103e79ac, size, Tuple::InsertBefore, call);
    Tuple::AppendSrc(call, arg->dst);
}
