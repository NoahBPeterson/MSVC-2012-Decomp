// build: /Zc:wchar_t-
// Prints the data directives of a run of equal values.
struct tagSYMBOL;
int __cdecl LiPrint(const char *format, ...);
void LiSetColumn(int column);
__declspec(noreturn) void assert(const unsigned short *file, int line);
extern const char g_1001cb08[];
#pragma pack(push, 1)
struct initil {
    int kind;
    initil *next;                   // 0x04
    int type;                       // 0x08
    union { int offset; unsigned short size; }; // 0x0c
    union { unsigned long key; };   // 0x10
};
struct initdata {
    int field_0[2];
    int type;                       // 0x08
    unsigned short size;            // 0x0c
    union { unsigned char byte; unsigned short word; unsigned dword; unsigned dwords[2]; char data[12]; }; // 0x0e
    int count;                      // 0x1a
};
struct tagSYMBOL {
    int field_0;
    const char *name;               // 0x04
    int field_8;
    tagSYMBOL *segment;             // 0x0c
    int field_10[2];
    int offset;                     // 0x18
    char field_1c[0x18];
    unsigned char storage;          // 0x34
    char field_35[6];
    unsigned bits;                  // 0x3b
    int size;                       // 0x3f
};
#pragma pack(pop)
struct ThreadState {
    char field_0[0x98a0];
    int column;                     // 0x98a0
};
extern __declspec(thread) ThreadState tls_0;

void WvmMdPrintFloatObject(int kind, char *data, long count);
char *WvmMdGetSymStorageSz(int size);
// @ 0x101f52a0 forced 0,1,2,3,4,5,6,7,21,8,9,10,11,12,13,14,15,16,17,18,19,20; frame align on
void WvmMdPrintInitObject(initil *init)
{
    initdata *value = (initdata *)init;
    long count = value->count;
    if (value->type == 5) {
        switch (value->size) {
        case 4:
            WvmMdPrintFloatObject(0x1004, value->data, count);
            break;
        case 8:
            WvmMdPrintFloatObject(0x1008, value->data, count);
            break;
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdlistw.c", 0x541);
        }
        return;
    }
    do {
        tls_0.column = 0;
        LiPrint(g_1001cb08);
        LiSetColumn(8);
        tls_0.column += LiPrint("%s", WvmMdGetSymStorageSz(value->size));
        LiSetColumn(16);
        switch (value->size) {
        case 1:
            tls_0.column += LiPrint("0x%01x", value->byte);
            break;
        case 2:
            tls_0.column += LiPrint("0x%x", value->word);
            break;
        case 4:
            tls_0.column += LiPrint("0x%lx", value->dword);
            break;
        case 8:
            tls_0.column += LiPrint("0x%08lx%08lx", value->dwords[1], value->dwords[0]);
            break;
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdlistw.c", 0x55c);
        }
    } while (--count);
}
