// Prints a call signature's return and argument types to the listing.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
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
    tlsContext.column += LiPrint("%s", WvmMdGetType2(type, TypeValue(type, value)));
}
// @ 0x101f4a10 exact
void __fastcall WvmMdPrintCallsig(tagCALLSIGNATURE *sig)
{
    tlsContext.column += LiPrint("%c:", 0x44);
    PrintType(sig->returnValue, sig->returnType);
    tlsContext.column += LiPrint("(");
    for (int i = 0; i < sig->count; i++)
        PrintType(sig->args[i].value, sig->args[i].type);
    tlsContext.column += LiPrint(")");
}
