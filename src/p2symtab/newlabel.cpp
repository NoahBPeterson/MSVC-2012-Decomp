// Makes a new label symbol in the current module and adds it to the symbol table.
#pragma pack(push, 1)
struct tagSYMBOL;
// One initializer: the head of a symbol's data, or one record of it.
struct initil {
    int kind;
    initil *next;                   // 0x04
    union { unsigned format; unsigned long key; initil *link; };
    union {
        struct {
            unsigned short size;    // 0x0c
            union { char bytes[1]; char *data; short word; int number; int pair[2]; };
        };
        struct {
            int field_c;
            unsigned long owner;    // 0x10
            tagSYMBOL *symbol;      // 0x14
            unsigned flags;         // 0x18
        };
    };
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
struct tagMOD {
    char field_0[0x10];
    initil *pending;                // 0x10
    int field_14;
    char field_18[0xc];
    tagSYMLIST *initialized;        // 0x24
    initil *segments;               // 0x28
    char field_2c[0x35c];
    unsigned flags;                 // 0x388
};
struct SymbolReference {
    unsigned long key;
    int field_4;
    SymbolReference *next;
};
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    char *name;                     // 0x04
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24;
    unsigned long key;              // 0x28
    int field_2c[2];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int number;                     // 0x43
    char field_47[3];
    union { tagSYMBOL *promoted; struct tagFUNCINFO *owner; };  // 0x4a
    union {
        SymbolReference *references;  // 0x4e
        struct { char field_4e[14]; union { unsigned long target; unsigned char low; }; };
    };
};
#pragma pack(pop)
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
template <class T> class InterlockedCounter { public: volatile T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
enum tagSSR_TYPE { SSR_LABEL = 3 };
int ssr_sizeof(tagSSR_TYPE);
char *getmem(unsigned, unsigned);
tagSYMBOL *symadd(tagSYMBOL *, int);
__declspec(noreturn) void __cdecl fatal(int, ...);
class FESYMMAP {
public:
    char field_0[0x1000];
    int TransferEntry(tagSYMBOL *, unsigned long);
};
extern InterlockedCounter<unsigned long> Key;
extern InterlockedCounter<unsigned long> L2Key;
extern "C" long _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) FESYMMAP tls_858;
extern __declspec(thread) char tls_5924[0x70];
extern __declspec(thread) int tls_f708;
static __forceinline unsigned long NewKey()
{
    unsigned long key;
    if (Key.value == 0 || (key = _InterlockedIncrement((volatile long *)&Key.value)) == 0)
        fatal(0x37);
    return key - 1;
}
static __forceinline void SetKey(tagSYMBOL *sym, unsigned long key)
{
    if (sym->key != key) {
        if (sym->key && key && sym != (tagSYMBOL *)&tls_5924) {
            tls_858.TransferEntry(sym, key);
            if ((sym->flags & 0x480) && sym->init)
                sym->init->owner = key;
            if (!Ltcg.value || key < L2Key.value)
                sym->field_36 &= ~0x10;
        }
        sym->key = key;
    }
}
static __forceinline int NextNumber() { return tls_f708++; }
// @ 0x101231f0 forced 0,1,2,3,12,13,14/4,5,6,7,8,9,10,11; frame align pad
tagSYMBOL *newlabel()
{
    tagSYMBOL *sym = (tagSYMBOL *)getmem(0, ssr_sizeof(SSR_LABEL));
    sym->storage = 3;
    sym->mod = tls_850;
    sym->field_36 &= ~0x20;
    sym->field_35 = 0x20;
    SetKey(sym, NewKey());
    sym->number = NextNumber();
    return symadd(sym, 1);
}
