// Prints a call signature's return and argument types to the listing.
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
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned flags3b;
    char field_3f[5];
    long field_44;
};
#pragma pack(pop)
int LiPrint(const char *format, ...);
char *__fastcall WvmMdGetType2(TupleType type, long value);
extern char g_1003b2b0[];
extern char g_10028320[];
extern char g_1002bb2c[];
extern char g_1002853c[];
extern __declspec(thread) int tls_98a0;
extern __declspec(thread) tagSYMBOL *tls_dd24;
struct tagCALLARG {
    TupleType type;
    long value;
};
struct tagCALLSIGNATURE {
    int field_0;
    int field_4;
    int field_8;
    TupleType returnType;
    long returnValue;
    int count;
    tagCALLARG args[1];
};
// The type's own index, or the given one for the kinds that keep it apart.
static __forceinline long TypeValue(const TupleType &type, long value)
{
    unsigned kind = type.bits >> 12 & 0x1f;
    return kind == 6 || kind == 7 ? value : type.bits & 0xfff;
}
// The value comes first: the order of the arguments decides which field the loop's pointer stands on.
static __forceinline void PrintType(const long &value, TupleType type)
{
    tls_98a0 += LiPrint(g_10028320, WvmMdGetType2(type, TypeValue(type, value)));
}
// @ 0x101f4a10 exact
void __fastcall WvmMdPrintCallsig(tagCALLSIGNATURE *sig)
{
    tls_98a0 += LiPrint(g_1003b2b0, 0x44);
    PrintType(sig->returnValue, sig->returnType);
    tls_98a0 += LiPrint(g_1002bb2c);
    for (int i = 0; i < sig->count; i++)
        PrintType(sig->args[i].value, sig->args[i].type);
    tls_98a0 += LiPrint(g_1002853c);
}
