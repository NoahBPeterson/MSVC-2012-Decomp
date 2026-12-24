// Printing initializer data in the emitted listing.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct tagMOD;
struct tagTOKENS { char field_0[0x10]; int token; };
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;                             // 0x34
    char field_35[6];
    unsigned flags3b;                               // 0x3b
    int count;                                      // 0x3f: for a segment, the bytes emitted so far
    char field_43[0xa];
    int token;                                      // 0x4d
    char field_51[3];
    tagTOKENS *tokens;                              // 0x54
};
// One piece of a symbol's initial value.
struct initil {
    int kind;
    int field_4;
    union {                                         // 0x08
        int type;                                   // of plain data
        int origin;
        signed char align;
        unsigned long key;                          // of the symbol whose address it is
    };
    union { int offset; unsigned short size; struct { char field_c[2]; char *data; }; }; // 0x0c
    char field_12[8];
    int repeat;                                     // 0x1a
};
struct initilAddress { char field_0[0x10]; signed char size; };
#pragma pack(pop)

int __cdecl LiPrint(const char *format, ...);
void LiSetColumn(int column);
void LiPrintFeSym(tagSYMBOL *symbol);
void assert(const unsigned short *file, int line);
char *MdGetSymStorageSz(int size);
tagSYMBOL *symlook(unsigned long key, tagMOD *module);
tagSYMBOL *get_nonimport(tagSYMBOL *symbol);
char *list_namestring(tagSYMBOL *symbol);
void WvmMdPrintOrg(long origin);
void MdPrintAlign(long align);
void WvmMdPrintInitData(char *data, int count);
void WvmMdPrintInitObject(initil *init);

extern const unsigned short g_1003b0c0[];
extern const char szNewline[], g_100286a8[], g_10016484[], g_10028320[], g_10028690[], g_10028688[];

// The thread's listing state.
struct ThreadState {
    char pad_0[0x850];
    tagMOD *module;                                 // 0x850
    char pad_854[0x989c - 0x854];
    tagSYMBOL *segment;                             // 0x989c
    int column;                                     // 0x98a0
};
extern __declspec(thread) ThreadState tls_0;

// Ends the line.
#define NEW_LINE() (tls_0.column = 0, LiPrint(szNewline))

// The barrier keeps the call a call: without it the compiler makes a jump of it.
#define ASSERT_AT(line) do { assert(g_1003b0c0, line); _ReadWriteBarrier(); __assume(0); } while (0)

// @ 0x101f4e20 exact
long WvmMdPrintInit(initil *init)
{
    long size = -1;
    switch (init->kind) {
    case 1: {
        int repeat = init->repeat;
        size = init->size * repeat;
        if (init->type == 6) {
            if (repeat >= 1) {
                do
                    WvmMdPrintInitData(init->data, init->size);
                while (--repeat);
            } else
                ASSERT_AT(0x46c);
        } else
            WvmMdPrintInitObject(init);
        break;
    }
    case 2:
    case 0x14: {
        NEW_LINE();
        size = ((initilAddress *)init)->size;
        LiSetColumn(8);
        tls_0.column += LiPrint(g_10028320, MdGetSymStorageSz(size));
        LiSetColumn(0x10);
        tagSYMBOL *symbol = symlook(init->key, tls_0.module);
        if ((symbol->kind == 4 || symbol->kind == 1) && (symbol->flags3b & 0x400))
            symbol = get_nonimport(symbol);
        LiPrintFeSym(symbol);
        if (init->offset)
            tls_0.column += LiPrint(g_10028688, init->offset);
        break;
    }
    case 4: {
        size = (init->align - tls_0.segment->count) & (init->align - 1);
        NEW_LINE();
        int shift = 0;
        unsigned align = init->align;
        while (align >>= 1)
            shift++;
        MdPrintAlign(shift);
        break;
    }
    case 8:
        NEW_LINE();
        size = init->origin;
        WvmMdPrintOrg(size);
        break;
    case 0x12:
        size = ((initilAddress *)init)->size;
        LiSetColumn(8);
        tls_0.column += LiPrint(g_10028320, MdGetSymStorageSz(size));
        LiSetColumn(0x10);
        tls_0.column += LiPrint(g_10028690, list_namestring(symlook(init->key, tls_0.module)));
        if (init->offset)
            tls_0.column += LiPrint(g_10028688, init->offset);
        break;
    case 0x1a: {
        NEW_LINE();
        LiSetColumn(8);
        tls_0.column += LiPrint(g_100286a8);
        LiSetColumn(0x10);
        tagSYMBOL *symbol = symlook(init->key, tls_0.module);
        tls_0.column += LiPrint(g_10016484, symbol->kind == 4 ? symbol->tokens->token : symbol->token);
        break;
    }
    default:
        ASSERT_AT(0x4bc);
    }
    return size;
}
