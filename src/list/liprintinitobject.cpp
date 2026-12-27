// build: /Zc:wchar_t-
// Prints a run of equal initializer values to the listing.
typedef unsigned short wchar;
struct IOBUF {
    char *next;
    int count;
    char *base;
};
extern "C" {
__declspec(dllimport) int __cdecl strcpy_s(char *to, unsigned size, const char *from);
__declspec(dllimport) int __cdecl strcat_s(char *to, unsigned size, const char *from);
__declspec(dllimport) int __cdecl _snprintf_s(char *to, unsigned size, unsigned count, const char *format, ...);
__declspec(dllimport) int __cdecl _vsnwprintf_s(wchar *to, unsigned size, unsigned count, const wchar *format, char *args);
__declspec(dllimport) int __cdecl fprintf(IOBUF *file, const char *format, ...);
__declspec(dllimport) int __cdecl fgetc(IOBUF *file);
__declspec(dllimport) int __cdecl ungetc(int c, IOBUF *file);
__declspec(dllimport) char *__cdecl fgets(char *to, int size, IOBUF *file);
__declspec(dllimport) int __cdecl fseek(IOBUF *file, long offset, int origin);
__declspec(dllimport) long __cdecl ftell(IOBUF *file);
__declspec(dllimport) char *__cdecl strchr(const char *text, int c);
__declspec(dllimport) void __cdecl free(void *memory);
__declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned codepage, unsigned long flags, const wchar *from, int count, char *to, int size, const char *, int *);
unsigned __cdecl strlen(const char *text);
}
#pragma intrinsic(strlen)
int __cdecl LiPrint(const char *format, ...);
void LiSetColumn(int column);
__declspec(noreturn) void assert(const wchar *file, int line);
#pragma pack(push, 1)
struct initil {
    char field_0[8];
    int kind;
    unsigned short size;
    union {
        unsigned char byte;
        unsigned short word;
        long number;
        struct {
            long low;
            long high;
        } pair;
    } data;                     // 0xe
    int field_16;
    int count;                  // 0x1a
};
#pragma pack(pop)
struct THREAD {
    char field_0[0x98a0];
    int column;
};
extern __declspec(thread) THREAD tls_0;
void LiPrintFloatObject(int type, char *data, long count);
char *MdGetSymStorageSz(int size);
// @ 0x101cf830 forced 0,1,2,3,4,5,6,8,9,10,11,12,13,14,15,16,17,18,19,7,20,21,22; frame align on; blockmove L13#1 off; blockmove L12#1 off
void LiPrintInitObject(initil *init)
{
    int count = init->count;
    if (init->kind == 5) {
        switch (init->size) {
        case 4:
            LiPrintFloatObject(0x1004, (char *)&init->data, count);
            break;
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\list.c", 0x8d8);
        case 8:
            LiPrintFloatObject(0x1008, (char *)&init->data, count);
            break;
        }
        return;
    }
    LiSetColumn(8);
    tls_0.column += LiPrint("%s", MdGetSymStorageSz(init->size));
    LiSetColumn(16);
    if (count > 1)
        tls_0.column += LiPrint("%ld DUP(", count);
    switch (init->size) {
    case 1:
        tls_0.column += LiPrint("0%01xH", init->data.byte);
        break;
    case 2:
        tls_0.column += LiPrint("0%xH", init->data.word);
        break;
    case 4:
        tls_0.column += LiPrint("0%lxH", init->data.number);
        break;
    case 8:
        tls_0.column += LiPrint("%08lx%08lxH", init->data.pair.high, init->data.pair.low);
        break;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\list.c", 0x8f3);
    }
    if (count > 1)
        tls_0.column += LiPrint(")");
}
