// Printing an uninitialized-data symbol in the emitted listing.
struct tagMOD;

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    const char *name;               // 0x04
    tagMOD *module;                 // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10[3];
    int size;                       // 0x1c
    int flags;                      // 0x20
    char field_24[0x10];
    unsigned char kind;             // 0x34
    unsigned char field_35;
    unsigned char used : 1;         // 0x36
    unsigned char flag36_1 : 1;
    unsigned char listed : 1;
    char field_37[4];
    unsigned flags3b;               // 0x3b: the base type in the low 5 bits, then 4 bits of class
    union {
        unsigned char flags3f;      // 0x3f: bits 1 to 3 are the storage, bit 5 says that elemSize is set
        unsigned long bytes;        // 0x3f, of a segment: the bytes listed so far
    };
    int align;                      // 0x43, of a segment
    char field_47[0x21];
    int elemSize;                   // 0x68
};
#pragma pack(pop)

struct ThreadState {
    char field_0[0x850];
    tagMOD *module;                 // 0x850
    char field_854[0x9048];
    tagSYMBOL *segment;             // 0x989c
    int column;                     // 0x98a0
};
extern __declspec(thread) ThreadState tls_0;

int __cdecl LiPrint(const char *format, ...);
tagSYMBOL *__fastcall LiPrintSegDef(tagSYMBOL *segment, int size);
char *__fastcall LiSizeToMasmSz(unsigned base, int size);
void __fastcall LiSetColumn(int column);
void __fastcall LiPrintFeSym(tagSYMBOL *symbol);
int __fastcall LiUndnameComment(tagSYMBOL *symbol, int multi);
void __fastcall MdPrintAlign(long align);
void __fastcall assert(const unsigned short *file, int line);

extern const char szNewline[];
extern const char g_1003aec8[];             // ".locstat"
extern const char g_1003aed4[];             // ",%d"
extern const char g_1003aed8[];             // ".local"
extern const unsigned short g_1003b0c0[];   // this file's name


// Bits of a symbol, each checked to be in its range.
static __forceinline unsigned char Used(tagSYMBOL *symbol)
{
    unsigned char bit = symbol->used;
    __assume(bit <= 1);
    return bit;
}
static __forceinline unsigned char Listed(tagSYMBOL *symbol)
{
    unsigned char bit = symbol->listed;
    __assume(bit <= 1);
    return bit;
}
static __forceinline unsigned Class(tagSYMBOL *symbol)
{
    unsigned cls = symbol->flags3b >> 5 & 0xf;
    __assume(cls <= 0xf);
    return cls;
}
// Reads that are checked, and so made anew each time.
#include "accessors.h"
CHECKED_READ(segment)
CHECKED_READ(align)
CHECKED_READ(bytes)

static __forceinline unsigned Storage(unsigned flags3f)
{
    unsigned storage = flags3f >> 1 & 7;
    __assume(storage <= 7);
    return storage;
}
static __forceinline unsigned Sized(unsigned flags3f)
{
    unsigned bit = flags3f >> 5 & 1;
    __assume(bit <= 1);
    return bit;
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))

// The exponent of a power of two.
static __forceinline long Log2(unsigned long value)
{
    long n = 0;
    while (value >>= 1)
        n++;
    return n;
}

// @ 0x101f5ff0 open 93% other: first whole body; with conv ?LiPrintSegDef@@YIPAUtagSYMBOL@@PAU1@H@Z dead=1 and the module read in esi, what is left is the clamp to 8, where the original tests the segment's alignment in memory before loading it, and the rounding up, where it loads the byte count, takes 1 off and adds the alignment
void __fastcall WvmMdPrintUninit(tagSYMBOL *symbol)
{
    if (symbol->module != tls_0.module)
        return;
    if (!Used(symbol) || Listed(symbol) || symbol->kind != 1)
        return;
    if (Class(symbol) == 2)
        return;
    unsigned storage = Storage(symbol->flags3f);
    if (storage != 2 && storage != 6 && storage != 5)
        return;
    if (symbol->flags & 0x480)
        return;

    tls_0.segment = LiPrintSegDef(symbol->segment, 0);
    unsigned flags3f = symbol->flags3f;
    int elem = Sized(flags3f) ? symbol->elemSize : symbol->size;
    unsigned bits = symbol->flags3b;
    if (!LiSizeToMasmSz(bits & 0x1f, elem))
        elem = 1;
    int count = symbol->size / elem;

    int align;
    if (Read_segment(&tls_0)) {
        tagSYMBOL *segment = Read_segment(&tls_0);
        if (elem <= 4)
            align = MIN(4, Read_align(segment));
        else
            align = MIN(8, Read_align(segment));
    } else
        align = 0;

    switch (Storage(flags3f)) {
    case 2:
        switch (bits >> 5 & 0xf) {
        case 1:
        case 4:
            break;
        default:
            assert(g_1003b0c0, 0x5e3);
        case 3:
            tls_0.column += LiPrint(g_1003aec8);
            LiSetColumn(8);
            LiPrintFeSym(symbol);
            tls_0.column += LiPrint(g_1003aed4, count * elem);
            if (symbol->name && *symbol->name == '?')
                LiUndnameComment(symbol, 1);
            tls_0.column = 0;
            LiPrint(szNewline);
            return;
        }
    }

    if (tls_0.segment && tls_0.segment->bytes % align) {
        MdPrintAlign(Log2(align));
        tls_0.column = 0;
        LiPrint(szNewline);
        tls_0.segment->bytes = (Read_bytes(tls_0.segment) - 1 + align) & ~(align - 1);
    }
    tls_0.column += LiPrint(g_1003aed8);
    LiSetColumn(8);
    LiPrintFeSym(symbol);
    int total = count * elem;
    tls_0.column += LiPrint(g_1003aed4, total);
    if (symbol->name && *symbol->name == '?')
        LiUndnameComment(symbol, 1);
    tls_0.column = 0;
    LiPrint(szNewline);
    if (tls_0.segment)
        tls_0.segment->bytes += total;
}