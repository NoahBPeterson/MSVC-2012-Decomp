// build: /Zc:wchar_t-
// Listing one initial value of a data symbol. Returns the number of bytes it takes.
struct tagMOD;

struct SymbolType { unsigned base : 5, storage : 4, : 1, imported : 1; };

#pragma pack(push, 1)
struct ImportInfo {
    char field_0[0x10];
    unsigned long token;                        // +0x10
};
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;                         // +0x34
    char field_35[6];
    SymbolType type;                            // +0x3b
    unsigned position;                          // +0x3f, of a segment: the next free offset
    char field_43[0xa];
    unsigned long token;                        // +0x4d
    char field_51[3];
    ImportInfo *import;                         // +0x54
};

struct initil {
    int kind;
    initil *next;
    union {
        char align;
        int dataKind;                           // 6: a text
        long displacement;
        unsigned long symbolKey;
    };                                          // +8
    union {
        long offset;                            // +0xc, from the symbol
        struct {
            unsigned short size;                // +0xc
            union {
                char *text;                     // +0xe
                struct { char field_e[2]; char symbolSize; };       // +0x10
            };
        };
    };
    char field_12[8];
    int count;                                  // +0x1a
};
#pragma pack(pop)

int __cdecl LiPrint(const char *format, ...);
void LiSetColumn(int column);
char *LiAlignToSz(int align);
void LiPrintInitData(char *data, int size);
void LiPrintInitObject(initil *init);
void MdPrintOrg(long displacement);
char *MdGetSymStorageSz(int size);
tagSYMBOL *symlook(unsigned long key, struct tagMOD *module);
tagSYMBOL *get_nonimport(tagSYMBOL *sym);
char *list_namestring(tagSYMBOL *sym);
__declspec(noreturn) void assert(const unsigned short *file, int line);

class ValidateNoWorkerWrite;
template<class T, class Validate> class AccessControlled {
public:
    operator T() const { return value; }
private:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> Msdos;
extern const char szNewline[];

struct ThreadState {
    char field_8[0x848];
    struct tagMOD *module;                      // +0x850
    char field_854[0x9048];
    tagSYMBOL *segment;                         // +0x989c, the one being listed
    int column;                                 // +0x98a0
};
extern __declspec(thread) ThreadState tls_8;

// Every read through this accessor stays a read of its own.
static __forceinline ThreadState *State() { ThreadState *state = &tls_8; __assume(state != 0); return state; }
static __forceinline unsigned KindOf(tagSYMBOL *sym) { unsigned v = sym->kind; __assume(sym != 0); return v; }
static __forceinline unsigned IsImported(tagSYMBOL *sym) { unsigned v = sym->type.imported; __assume(sym != 0); return v; }

static __forceinline void NewLine()
{
    State()->column = 0;
    LiPrint(szNewline);
}

// @ 0x101cf3f0 forced 0,1,2,3,4,5,6,7,8,11,12,13,9,10,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36
long LiPrintInit(initil *init)
{
    long size;
    tagSYMBOL *sym;
    switch (init->kind) {
    case 4: {
        unsigned position = State()->segment->position;
        int align = init->align;
        size = (align - position) & (align - 1);
        LiSetColumn(8);
        State()->column += LiPrint("ALIGN\t%s", LiAlignToSz(init->align));
        break;
    }
    case 1: {
        int count = init->count;
        size = init->size * count;
        if (init->dataKind == 6) {
            if (count < 1)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\list.c", 0x913);
            while (count) {
                LiPrintInitData(init->text, init->size);
                if (--count) {
                    NewLine();
                    LiSetColumn(8);
                }
            }
        } else {
            LiPrintInitObject(init);
        }
        break;
    }
    case 8:
        size = init->displacement;
        MdPrintOrg(size);
        break;
    case 6:
    case 26:
        LiSetColumn(8);
        State()->column += LiPrint("TOKEN");
        LiSetColumn(16);
        sym = symlook(init->symbolKey, State()->module);
        size = 4;
        State()->column += LiPrint("%08X", KindOf(sym) == 4 ? sym->import->token : sym->token);
        break;
    case 2:
    case 20: {
        size = init->symbolSize;
        LiSetColumn(8);
        State()->column += LiPrint("%s", MdGetSymStorageSz(size));
        LiSetColumn(16);
        sym = symlook(init->symbolKey, State()->module);
        if ((KindOf(sym) == 4 || KindOf(sym) == 1) && IsImported(sym))
            sym = get_nonimport(sym);
        const char *prefix = Msdos ? "FLAT:" : "";
        State()->column += LiPrint("%s%s", prefix, list_namestring(sym));
        if (init->offset)
            State()->column += LiPrint("%+ld", init->offset);
        break;
    }
    case 18:
        size = init->symbolSize;
        LiSetColumn(8);
        State()->column += LiPrint("%s", MdGetSymStorageSz(size));
        LiSetColumn(16);
        sym = symlook(init->symbolKey, State()->module);
        State()->column += LiPrint("imagerel %s", list_namestring(sym));
        if (init->offset)
            State()->column += LiPrint("%+ld", init->offset);
        break;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\list.c", 0x958);
    }
    return size;
}
