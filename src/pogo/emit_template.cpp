// The table of values a value probe counts, emitted as a symbol of its own.
#include <string.h>
#include "context.h"

enum tagMEMPOOL { POOL_0 = 0, SymbolPool = 4 };
enum INIT_TYPE { INIT_SYMBOL = 0, INIT_DATA = 1 };
enum PutSymFlags { PUTSYM_2 = 2 };
enum { DATA_BYTES = 6 };

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;                                         // 0x4
    char field_8[0x28 - 8];
    unsigned long key;                                  // 0x28
    char field_2c[0x36 - 0x2c];
    unsigned char flags_36;                             // 0x36
    char field_37[0x40 - 0x37];
    unsigned char flags_40 : 4;                         // 0x40
    unsigned char alignment : 4;                        //       log2 of it, and one
};
struct initil {
    int field_0;
    initil *items;                                      // 0x4
    union {
        struct {
            int type;                                   // 0x8
            unsigned short size;                        // 0xc
            void *data;                                 // 0xe
            char field_12[0x1a - 0x12];
            int count;                                  // 0x1a
        };
        struct {
            char field_8[8];
            unsigned long symbolKey;                    // 0x10
        };
    };
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *symbol;
};
struct tagSYMTAB {
    int field_0;
};
struct tagPOGOVALUETEMPLATE {
    int field_0;
    unsigned short count;                               // 0x4
    unsigned short hasTotals : 1;                       // 0x6
    unsigned short : 15;
    int values[1];                                      // 0x8
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void AssociateInitSymbol(tagSYMBOL *);
};
extern tagSYMTAB Symtab0;

extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *, unsigned, const char *, ...);
char *getmem(unsigned pool, unsigned size);
tagSYMBOL *newnametabwithname(char *name, tagSYMTAB *table, unsigned type, long size, unsigned short, tagMEMPOOL, int,
                              unsigned long, unsigned char, int, int);
unsigned long SSGetFunctionAssignedID(tagSYMBOL *);
initil *new_init(INIT_TYPE);
initil *put_init(initil *, tagSYMBOL *);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
int to_be_emitted(tagSYMBOL *, int);

static __forceinline tagMEMPOOL DataPool()
{
    return SymbolEmission::DeferSymbolEmission.value ? SymbolPool : POOL_0;
}
static __forceinline tagSYMTAB *DataSymtab()
{
    return SymbolEmission::DeferSymbolEmission.value ? &Symtab0 : tlsContext.funcSymtab;
}
static __forceinline int AlignmentOf(unsigned bytes)
{
    int log = 0;
    do
        ++log;
    while (bytes >>= 1);
    return log;
}
#pragma intrinsic(strlen)

// @ 0x10203ad0 forced frame align on; swap 38; swap 46
tagSYMBOL *PogoEmitTemplateData(tagPOGOVALUETEMPLATE *values)
{
    int size = values->count * (values->hasTotals ? 8 : 4) + 8;
    tagSYMBOL *sym = newnametabwithname(0, DataSymtab(), 6, size, 4, DataPool(), 4, 0x80, 0, 0, 0);
    sym->alignment = AlignmentOf(4);

    unsigned length = strlen(tlsContext.func->symbol->name) + 26;
    char *name = getmem(DataPool(), length);
    const char *function = tlsContext.func->symbol->name;
    sprintf_s(name, length, "%s%s$%u", "__pgotemplate$", function, SSGetFunctionAssignedID(sym));
    sym->name = name;

    void *data = values;
    if (SymbolEmission::DeferSymbolEmission.value) {
        data = getmem(SymbolPool, size);
        memcpy(data, values, size);
    }
    initil *init = new_init(INIT_SYMBOL);
    init->symbolKey = sym->key;
    initil *item = new_init(INIT_DATA);
    init->items = item;
    item->data = data;
    item->count = 1;
    item->size = size;
    item->type = DATA_BYTES;
    put_init(init, sym);
    SymbolEmission::AssociateInitSymbol(sym);
    putsym(DataSymtab(), sym, PUTSYM_2);
    to_be_emitted(sym, (sym->flags_36 >> 5) & 1);
    return sym;
}
