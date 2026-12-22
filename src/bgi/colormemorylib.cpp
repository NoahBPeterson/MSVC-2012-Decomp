// Inserts a call to the library's memory-coloring helper for a pointer and a size before a tuple.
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
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
};
struct tagFUNC;
enum PadType { PAD_0 };
extern TupleType g_103e79a8;
extern TupleType g_103e79ac;
tagSYMBOL *libentry(const char *, int, unsigned long);
const char *ColorMemoryFunctionName(int, PadType);
// @ 0x101c6420 forced frame align pad
void ColorMemoryLib(tagFUNC *fn, Tuple *addr, Tuple *size, int kind, Tuple *where, PadType pad)
{
    const char *name = ColorMemoryFunctionName(kind, pad);
    tagSYMBOL *lib = libentry(name, 0, 0);
    Tuple *code = Tuple::MakeCodeAddr(0x505, lib);
    Tuple *call = Tuple::MakeCall(0x545, g_103e79a8, 0, code, 4, Tuple::InsertBefore, where);
    Tuple *arg = Tuple::MakeTmpUnary(0x50d, addr->type, addr, Tuple::InsertBefore, call);
    Tuple::AppendSrc(call, arg->dst);
    arg = Tuple::MakeTmpUnary(0x50d, g_103e79ac, size, Tuple::InsertBefore, arg);
    Tuple::AppendSrc(call, arg->dst);
}
