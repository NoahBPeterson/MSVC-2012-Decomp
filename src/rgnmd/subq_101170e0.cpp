// build: ltcg
// RgnMdMakeStateUnwindMap: makes the state-unwind-map symbol of a function and fills its
// init records from the state table entries.
struct tagSYMBOL;
struct tagSYMTAB { int field_0; };
struct tagFUNC;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };

#pragma pack(push, 1)
struct initil {
    int field_0;                // 0x00
    initil *next;               // 0x04
    int kind;                   // 0x08
    unsigned short size;        // 0x0c
    union {
        __int64 value;          // 0x0e
        struct { short field_e; int symbolSize; };  // 0x10
    };
    char field_16[4];           // 0x16
    int count;                  // 0x1a
};
struct tagSYMBOL {
    int field_0;
    char *name;                 // 0x04
    int field_8;
    union { void *section; struct SymbolInfo *info; };  // 0x0c
    char field_10[0x18];
    int size;                   // 0x28
    char field_2c[0xa];
    unsigned char flags;        // 0x36
};
struct SymbolInfo {
    char field_0[0x56];
    void *section;              // 0x56
};
#pragma pack(pop)

struct tagREGION {
    int field_0, kind;          // 0x04
    char field_8[0x40];
    tagFUNC *funclet;           // 0x48
};
struct StateEntry {
    int state;
    tagREGION *region;
};
struct tagSTATETABLE {
    int count;
    StateEntry *entries;
};
struct tagFUNC { tagSYMBOL *symbol; };

enum INIT_TYPE { INIT_0 = 0, INIT_1 = 1, handlerReference = 0x12 };
enum tagMEMPOOL { POOL_0 = 0, POOL_4 = 4 };
enum PutSymFlags { PUT_2 = 2 };

class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void AssociateInitSymbol(tagSYMBOL *);
};
extern tagSYMTAB Symtab0;

tagSYMBOL *newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long,
                              unsigned char, int, int);
void RgnMdMakeSymName(tagSYMBOL *, const char *, const char *, int);
void SsrChangeAlignment(tagSYMBOL *, unsigned char);
initil *new_init(INIT_TYPE);
initil **InitCreateSymbolicSubrec(initil **, tagSYMBOL *, long, char, INIT_TYPE);
initil *put_init(initil *, tagSYMBOL *);
int to_be_emitted(tagSYMBOL *, int);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);

struct EmitState {
    char field_0[0xf6fc];
    tagSYMTAB *symtab;          // 0xf6fc
};
struct ThreadState { int field_0[2]; EmitState state; };
// Defined here, so that the link puts it at the start of the thread block.
__declspec(thread) ThreadState tls_0;

// Appends a four-byte integer to a list of initialisers.
#define SET_INT(where, number) \
    { \
        *where = new_init(INIT_1); \
        (*where)->count = 1; \
        (*where)->size = 4; \
        (*where)->kind = 2; \
        (*where)->value = number; \
    }

static __forceinline unsigned char Log2(unsigned n)
{
    int bits = 0;
    while (n >>= 1)
        bits++;
    return (unsigned char)bits;
}

static __forceinline tagSYMTAB *DeferredTable()
{
    EmitState *state = &tls_0.state;
    __assume(state != 0);
    return state->symtab;
}

// @ 0x101170e0 forced 0,1,3,4,5,6,7,8,9,11,12,13,14,16,10/2,15; frame align on; reg t386 edx
tagSYMBOL *RgnMdMakeStateUnwindMap(tagSTATETABLE *table, tagFUNC *func)
{
    bool defer = SymbolEmission::DeferSymbolEmission.value;
    tagMEMPOOL pool = defer ? POOL_4 : POOL_0;
    tagSYMTAB *symtab = defer ? &Symtab0 : DeferredTable();
    int count = table->count;
    tagSYMBOL *map = newnametabwithname(0, symtab, 6, count * 8, 4, pool, 4, 0x80, 0, 0, 0);
    RgnMdMakeSymName(map, "stateUnwindMap", func->symbol->name, 0);
    SsrChangeAlignment(map, Log2(4));
    map->section = func->symbol->info->section;
    SymbolEmission::AssociateInitSymbol(map);
    initil *head = new_init(INIT_0);
    head->symbolSize = map->size;
    initil **tail = &head->next;
    for (int i = 0; i < table->count; i++) {
        tagREGION *region = table->entries[i].region;
        if (region && region->kind == 7) {
            SET_INT(tail, table->entries[i].state);
            tail = &(*tail)->next;
            tagSYMBOL *funclet = region->funclet->symbol;
            tail = InitCreateSymbolicSubrec(tail, funclet, 0, 4, handlerReference);
        } else {
            SET_INT(tail, table->entries[i].state);
            tail = &(*tail)->next;
            SET_INT(tail, 0);
            tail = &(*tail)->next;
        }
    }
    put_init(head, map);
    to_be_emitted(map, (map->flags >> 5) & 1);
    putsym(SymbolEmission::DeferSymbolEmission.value ? &Symtab0 : tls_0.state.symtab, map, PUT_2);
    return map;
}
