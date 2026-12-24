// Printing the start and end of a function in the emitted listing.
class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    TupleType(const TupleType &other) : bits(other.bits) {}
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned flags3b;                               // 0x3b: low 5 bits are the base type
    char field_3f[5];
    unsigned long funcType;                         // 0x44: the type of the function's value
};
#pragma pack(pop)
struct tagFUNC;

void __fastcall LiSetColumn(int column);
int LiPrint(const char *format, ...);
void __fastcall LiPrintFeSym(tagSYMBOL *symbol);
unsigned char __fastcall LiMdWvmUndnameComment(tagSYMBOL *symbol, unsigned char multi);
TupleType __fastcall p2type(unsigned int a, unsigned long b, unsigned short c, unsigned short d);
char *__fastcall WvmMdGetType(TupleType type, long value, int flag);

extern const char szNewline[];
extern char g_1003b148[];
extern char g_1003afdc[];
extern char g_1003b150[];

// The thread's listing state.
struct ThreadState {
    char pad_0[0x98a0];
    int column;                                     // 0x98a0: current output column
    char pad_98a4[0xdd24 - 0x98a4];
    tagSYMBOL *function;                            // 0xdd24: the function being listed
};
extern __declspec(thread) ThreadState tls_0;
extern __declspec(thread) int tls_98a0;             // the column again, as list.obj names it

// The type that a call returned.
__forceinline TupleType Copy(const TupleType &type) { return type; }
// The base type of a symbol.
__forceinline unsigned BaseOf(tagSYMBOL *symbol)
{
    unsigned base = symbol->flags3b & 0x1f;
    __assume(base <= 0x20);
    return base;
}

// @ 0x101f4650 open 86% regalloc: with conv p2type dead=3,4 only the base-type test differs (cmp cl against cmp ecx)
void __fastcall WvmMdFuncEnd(tagFUNC *func)
{
    LiSetColumn(0);
    tls_0.column += LiPrint(g_1003b148);
    LiPrintFeSym(tls_0.function);
    LiMdWvmUndnameComment(tls_0.function, 1);
    tls_98a0 = 0;
    LiPrint(szNewline);
    tls_0.column += LiPrint(g_1003afdc);
    LiSetColumn(8);
    tls_0.column += LiPrint(g_1003b150);
    unsigned long funcType = tls_0.function->funcType;
    TupleType type = Copy(p2type(BaseOf(tls_0.function), funcType, 0, 0));
    tls_0.column += LiPrint(WvmMdGetType(type, funcType, (tls_0.function->flags3b & 0x1f) == 0xc));
    tls_98a0 = 0;
    LiPrint(szNewline);
}

// @ 0x101f4370 open other: the function is too large to reproduce byte-exactly from plain source
void __fastcall WvmMdFuncBegin(tagFUNC *func)
{
}
