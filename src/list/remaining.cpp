// build: /GS
#include "list.h"
#include "accessors.h"

CHECKED_READ(flags3)

extern int utcIsPrint(unsigned c);
extern int csize(void *p);
extern void *getmem(unsigned size, unsigned flag);
extern void *p2malloc(unsigned size);
extern unsigned short *__NMSG_TEXT(int n);
extern void dbprintw(const unsigned short *fmt, ...);
extern int fprintf(void *f, const char *fmt, ...);

extern "C" __declspec(dllimport) int fclose(void *f);
extern "C" __declspec(dllimport) void *_wfsopen(const unsigned short *name, const unsigned short *mode, int flags);
extern "C" __declspec(dllimport) int WideCharToMultiByte(unsigned cp, unsigned flags, const unsigned short *s, int len,
                                                         char *dst, int dstlen, const char *def, int *used);
extern "C" __declspec(dllimport) int _vsnwprintf_s(unsigned short *dst, unsigned size, unsigned count,
                                                   const unsigned short *fmt, char *ap);
extern "C" __declspec(dllimport) void free(void *p);

extern void UncMaxStrLenInCodepage(void *s);
extern void PrintToBuffer(void *s);
extern int ModListHead;
extern int DeferSymbolEmission;
extern void __fastcall LiFSetNewFile();
extern int __cdecl _snprintf_s(char *buf, unsigned size, unsigned count, const char *fmt, ...);
extern "C" __declspec(dllimport) int _fgetc(void *f);
extern "C" __declspec(dllimport) int _ungetc(int c, void *f);
extern "C" __declspec(dllimport) int fseek(void *f, long off, int whence);
extern "C" __declspec(dllimport) char *fgets(char *buf, int n, void *f);
extern "C" __declspec(dllimport) char *strchr(const char *s, int c);
extern "C" __declspec(dllimport) long ftell(void *f);
extern char g_10028500[];
extern char g_100286b0[];
extern char g_100286b8[];
extern char g_100286c0[];
extern char g_100286cc[];
extern char g_100286d8[];
extern char g_100286e4[];
extern char g_100163b1[];
extern char g_10028320[];
extern char g_1001648c[];
extern unsigned short g_100176d8[];
extern char g_10028514[];
extern char g_10028520[];
extern char g_10028530[];
extern char g_10028538[];
extern char g_1002853c[];
extern char g_10028540[];
extern char g_10028548[];
extern char g_10028574[];
extern char g_10028578[];
extern char g_10028618[];
extern char g_1002862c[];
extern char g_10028634[];
extern char g_10028638[];
extern char g_10028644[];
extern char g_1002864c[];
extern char g_10028650[];
extern char g_10028654[];
extern char g_10028664[];
extern char g_1002866c[];
extern char g_10028674[];
extern char g_10028750[];
extern char g_100176dc[];
extern char g_10028460[];
extern char g_100284d0[];
extern char g_100284d4[];
extern char g_100284d8[];
extern char g_100284dc[];
extern char g_100284e0[];
extern char g_100284e4[];
extern char g_100284ec[];
extern char g_100284f0[];
extern char g_100284f4[];

struct initil {
    char field_0[8];
    int kind;
    char field_c[2];
    short size;
    char data[1];
};

struct tagBLOCK {
    char field_0[0x1c];
    void *first;
    void *last;
};

struct tagFUNC {
    char field_0[8];
    tagBLOCK *blocks;
    char field_c[0xa0];
    int field_b8;
    char field_bc;
    char field_bd[0x10];
    int field_d0;
    int field_d4;
};

Tuple *LiPrintInstr(Tuple *a, struct tagFUNC *f, Tuple *b, long *c);

struct tagSYMBOL {
    char field_0[0x34];
    char flags;
    char flags2;
    char flags3;
    char field_37[4];
    int storage;
};

void LiPrintFloatObject(int size, char *data, long value);
// @ 0x101cf3f0 open
// other: initil has many type-specific print paths; the full switch is not yet reconstructed.
long LiPrintInit(initil *p)
{
    return 0;
}

// @ 0x101cfb10 open
// type: Tuple/tagFUNC field layout for instruction operands is only partially known.
Tuple *LiPrintInstr(tagFUNC *f, Tuple *a, long *c)
{
    return a;
}

// @ 0x101d0130 open
// other: uninitialised-symbol reporting has many size/format branches that are not yet reconstructed.
void LiPrintUninit(tagSYMBOL *sym)
{
    LiStartComment();
    tls_0.column += LiPrint(g_10028320, 0);
    tls_0.column = 0;
    LiPrint(szNewline);
}

// @ 0x101d0610 open
// type: the source-file list (TLS 0x6b8/0x6e0/0x9894) and its fields are only partially known.
struct SourceFile {
    void *link;
    unsigned short *name;
    void *stream;
    int lineBase;
    char flags[4];
};

void LiSetCurSource(unsigned short *name)
{
    SourceFile *&cur = *(SourceFile **)((char *)&tls_0 + 0x6b4);
    if (cur)
        tls_0.listingFile = cur;
    if (!cur || cur->name != name) {
        cur = (SourceFile *)getmem(0x18, 4);
        cur->name = name;
        if (*name != 0x2a) {
            cur->stream = _wfsopen(name, (const unsigned short *)g_1001648c, 0x40);
            if (!cur->stream) {
                dbprintw(__NMSG_TEXT(0x10e), name);
                dbprintw(g_100176d8);
            }
        }
    }
    tls_0.listingFile = cur->stream;
}
