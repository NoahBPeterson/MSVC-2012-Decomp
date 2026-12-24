// Printing the start and end of a function in the emitted listing.
class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    TupleType(const TupleType &other) : bits(other.bits) {}
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    struct tagMOD *module;                          // 0x08
    tagSYMBOL *segment;                             // 0x0c
    char field_10[0x26];
    unsigned char emitted : 1;                      // 0x36
    unsigned char field_36 : 7;
    char field_37[4];
    unsigned flags3b;                               // 0x3b: low 5 bits are the base type
    char field_3f[5];
    unsigned long funcType;                         // 0x44: the type of the function's value
    char field_48[5];
    int token;                                      // 0x4d
    char field_51[0x51];
    unsigned long localSigKey;                      // 0xa2: the key of the symbol of the locals' signature
};
#pragma pack(pop)
struct tagCALLSIGNATURE;
struct SignatureRef { int field_0; tagCALLSIGNATURE *signature; };
class Tuple {
public:
    char field_0[0x30];
    SignatureRef *src;                              // 0x30
    static Tuple *FindNext(Tuple *t, unsigned char kind);
};
struct tagBLOCK { char field_0[0x1c]; Tuple *first; };
struct BlockList { tagBLOCK *head; };
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    BlockList *blocks;                              // 0x08
    char field_c[0x60];
    int field_6c;
    char field_70[0x58];
    int field_c8;
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                              // 0x04
    unsigned char kind;                             // 0x08
    char field_9[0x5b];
};
struct SymChunk { SymChunk *next; tagSYM *end; int field_8; tagSYM syms[1]; };
struct SymTable { char field_0[0x10]; SymChunk *chunks; };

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
    char pad_0[0x989c];
    tagSYMBOL *segment;                             // 0x989c: the segment being listed
    int column;                                     // 0x98a0: current output column
    char pad_98a4[0xdd24 - 0x98a4];
    tagSYMBOL *function;                            // 0xdd24: the function being listed
    char pad_dd28[0x11534 - 0xdd28];
    SymTable *symtab;                               // 0x11534: the function's symbols
    char pad_11538[0x12424 - 0x11538];
    int field_12424;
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

// @ 0x101f4650 forced conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; reg _baseType$1 ecx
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
    unsigned baseType = tls_0.function->flags3b & 0x1f;
    tls_0.column += LiPrint(WvmMdGetType(type, funcType, baseType == 0xc));
    tls_98a0 = 0;
    LiPrint(szNewline);
}

tagSYMBOL *__fastcall LiPrintSegDef(tagSYMBOL *segment, int flag);
void __fastcall WvmMdPrintPublicEntry(tagSYMBOL *symbol);
void __fastcall WvmMdPrintCallsig(tagCALLSIGNATURE *signature);
void __fastcall WvmMdPrintFormal(tagSYMBOL *symbol);
void __fastcall WvmMdPrintSlotLocal(tagSYMBOL *symbol);
tagSYMBOL *__fastcall symlook(unsigned long key, tagMOD *module);
extern char g_10028404[], g_1003afe0[], g_1003afec[], g_1003b000[], g_1003b014[], g_1003b02c[], g_1003b048[],
    g_1003b064[], g_1003b07c[], g_1003b0b0[];

// Ends the line.
#define NEW_LINE() (tls_0.column = 0, LiPrint(szNewline))

// @ 0x101f4370 forced conv ?LiPrintSegDef@@YIPAUtagSYMBOL@@PAU1@H@Z dead=1; frame align pad+callee; reg _symbol$1 eax
void __fastcall WvmMdFuncBegin(tagFUNC *func)
{
    tagSYMBOL *segment = func->symbol->segment;
    __assume(segment != 0);             // keeps the load in front of the thread block's address
    tls_0.segment = LiPrintSegDef(segment, 0);
    WvmMdPrintPublicEntry(tls_0.function);
    LiPrintFeSym(tls_0.function);
    tls_0.column += LiPrint(g_10028404);
    LiMdWvmUndnameComment(tls_0.function, 1);
    NEW_LINE();
    Tuple *entry = Tuple::FindNext(func->blocks->head->first, 0x17);
    tls_0.column += LiPrint(g_1003afdc);
    LiSetColumn(8);
    tls_0.column += LiPrint(g_1003afe0);
    LiSetColumn(0x18);
    if (entry->src)
        WvmMdPrintCallsig(entry->src->signature);
    else
        tls_0.column += LiPrint(g_1003afec);
    NEW_LINE();
    NEW_LINE();
    tls_0.column += LiPrint(g_1003afdc);
    LiPrint(g_1003b000);
    NEW_LINE();
    tls_0.column += LiPrint(g_1003afdc);
    LiPrint(g_1003b014, func->field_c8);
    NEW_LINE();
    tls_0.column += LiPrint(g_1003afdc);
    LiPrint(g_1003b02c, func->field_6c);
    NEW_LINE();
    tls_0.column += LiPrint(g_1003afdc);
    tagSYMBOL *symbol = func->symbol;
    tagSYMBOL *localSig = symlook(symbol->localSigKey, symbol->module);
    if (localSig)
        tls_0.column += LiPrint(g_1003b048, localSig->token);
    else
        tls_0.column += LiPrint(g_1003b048, 0);
    NEW_LINE();
    tls_0.column += LiPrint(g_1003afdc);
    LiPrint(g_1003b064);
    NEW_LINE();
    tls_0.column += LiPrint(g_1003afdc);
    LiPrint(g_1003b07c, tls_0.field_12424);
    NEW_LINE();
    NEW_LINE();
    for (SymChunk *chunk = tls_0.symtab->chunks; chunk; chunk = chunk->next)
        for (tagSYM *sym = chunk->syms; sym < chunk->end; sym++) {
            if (sym->kind == 0x10)
                continue;
            tagSYMBOL *local = sym->symbol;
            if (local && local->emitted) {
                WvmMdPrintFormal(local);
                WvmMdPrintSlotLocal(local);
            }
        }
    NEW_LINE();
    tls_0.column += LiPrint(g_1003afdc);
    LiSetColumn(8);
    LiPrint(g_1003b0b0);
    NEW_LINE();
}
