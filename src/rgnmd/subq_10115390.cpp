// build: ltcg
// RgnMdEmitCppFuncInfoStruct: makes the function-info record of a C++ function (its state
// unwind map, try-block map and IP-to-state map) and emits it.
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
    char field_8[0x10];
    unsigned long offset;       // 0x18
    char field_1c[4];
    char field_20[8];
    int size;                   // 0x28
    char field_2c[0xa];
    unsigned char flags;        // 0x36
};
#pragma pack(pop)

struct tagREGION;
struct StateEntry {
    int state;
    tagREGION *region;
};
struct tagSTATETABLE {
    int count;
    StateEntry *entries;
};
struct tagREGION {
    char field_0[0x20];
    tagFUNC *func;              // 0x20
    int field_24;
    tagSTATETABLE states;       // 0x28
    tagSYMBOL *funcInfo;        // 0x30
    tagSYMBOL *helper;          // 0x34
    int frameOffset;            // 0x38
};
struct tagSYM {
    char field_0[0x20];
    int kind;                   // 0x20
    char field_24[0x64 - 0x24];
};
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0x28];
    tagREGION *region;          // 0x2c
    char field_30[0x4c];
    tagSYM *frameReg;           // 0x7c
    char field_80[0x64];
    unsigned flags;             // 0xe4
    unsigned flags2;            // 0xe8
};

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
unsigned RgnMdCountTries(tagSTATETABLE *);
tagSYMBOL *RgnMdMakeStateUnwindMap(tagSTATETABLE *, tagFUNC *);
tagSYMBOL *RgnMdMakeTryBlockMap(tagSTATETABLE *, int, tagFUNC *);
void RgnMdEmitIpToStateMap(initil ***, tagFUNC *);
initil *new_init(INIT_TYPE);
initil **InitCreateSymbolicSubrec(initil **, tagSYMBOL *, long, char, INIT_TYPE);
initil *put_init(initil *, tagSYMBOL *);
int to_be_emitted(tagSYMBOL *, int);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);

struct ThreadState {
    char field_0[0xdccc];
    tagFUNC *func;              // 0xdccc
    char field_dcd0[0xf704 - 0xdcd0];
    tagSYMTAB *symtab;          // 0xf704
    char field_f708[0x113f4 - 0xf708];
    tagSYM *regs;               // 0x113f4
};
// Defined here, so that the link puts it at the start of the thread block.
__declspec(thread) ThreadState tls_0;

// Appends a four-byte integer to a list of initialisers.
#define FILL_INT(where, number) \
    { \
        (*where)->count = 1; \
        (*where)->size = 4; \
        (*where)->kind = 2; \
        (*where)->value = number; \
    }
#define SET_INT(where, number) \
    { \
        *where = new_init(INIT_1); \
        FILL_INT(where, number) \
    }

// The local 'at' needs its own scope to share a stack slot with 'states', and 1i64 and 0i64 keep the last branch.
// @ 0x10115390 forced frame align on; speed off; counts entry=1000 fill L5=0/1 L18=0/1 L28=3/1 L39=1/3 L46#1=1/0 L57=1/3 L61=0/1; unspill k0; reg k0 edi; reg _func$1 ebx; reg _tail$1 esi; reg _spot$1 edx; conv ?RgnMdMakeStateUnwindMap@@YIPAUtagSYMBOL@@PAUtagSTATETABLE@@PAUtagFUNC@@@Z align; conv ?RgnMdMakeTryBlockMap@@YIPAUtagSYMBOL@@PAUtagSTATETABLE@@HPAUtagFUNC@@@Z align
tagSYMBOL *RgnMdEmitCppFuncInfoStruct(tagREGION *region)
{
    tagFUNC *func = region->func;
    bool defer = SymbolEmission::DeferSymbolEmission.value;
    tagMEMPOOL pool = defer ? POOL_4 : POOL_0;
    tagSYMTAB *symtab = defer ? &Symtab0 : tls_0.symtab;
    tagSYMBOL *info = newnametabwithname(0, symtab, 6, 0x28, 4, pool, 4, 0x80, 0, 0, 0);
    SymbolEmission::AssociateInitSymbol(info);
    RgnMdMakeSymName(info, "cppxdata", func->symbol->name, 0);
    initil *head = new_init(INIT_0);
    head->symbolSize = info->size;
    initil **tail = &head->next;

    SET_INT(tail, 0x19930522);              // the magic number of the record
    tail = &(*tail)->next;
    tagSTATETABLE *states;
    SET_INT(tail, (states = &region->states)->count);
    tail = &(*tail)->next;
    if (states->count) {
        tail = InitCreateSymbolicSubrec(tail, RgnMdMakeStateUnwindMap(states, func), 0, 4, handlerReference);
    } else {
        SET_INT(tail, 0);
        tail = &(*tail)->next;
    }

    int tries = RgnMdCountTries(states);
    SET_INT(tail, tries);
    tail = &(*tail)->next;
    if (tries) {
        tail = InitCreateSymbolicSubrec(tail, RgnMdMakeTryBlockMap(states, tries, func), 0, 4, handlerReference);
    } else {
        SET_INT(tail, 0);
        tail = &(*tail)->next;
    }

    initil **spot;
    {
        initil **at = tail;
        RgnMdEmitIpToStateMap(&at, func);
        if (func->frameReg->kind == 5) {
            initil *made = new_init(INIT_1);
            spot = at;
            *spot = made;
            FILL_INT(spot, region->helper->offset);
        } else {
            int offset = func->region->frameOffset;
            if ((func->flags2 & 0x4000000) && func->frameReg == &tls_0.regs[6])
                offset = 0;
            initil *made = new_init(INIT_1);
            spot = at;
            *spot = made;
            FILL_INT(spot, region->helper->offset + offset);
        }
    }
    tail = &(*spot)->next;
    SET_INT(tail, 0);
    tail = &(*tail)->next;
    SET_INT(tail, tls_0.func->flags & 0x20 ? 1i64 : 0i64);

    put_init(head, info);
    to_be_emitted(info, (info->flags >> 5) & 1);
    putsym(SymbolEmission::DeferSymbolEmission.value ? &Symtab0 : tls_0.symtab, info, PUT_2);
    return info;
}
