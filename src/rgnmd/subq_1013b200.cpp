// build: ltcg /GS
// RgnMdMakeTryBlockMap: the table of a function's try blocks for C++ exception handling, and for each try block the table
// of its catch handlers.
#include <malloc.h>
#include <stdlib.h>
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

struct tagSYM {
    char field_0[0x18];
    unsigned frameOffset;       // 0x18
};
enum { REGION_TRY = 3 };
struct tagREGION {
    int field_0, kind;          // 0x04
    char field_8[0x20];
    union { int handlerCount; tagSYMBOL *catchType; };  // 0x28: of a try block; of a handler
    union { tagREGION **handlers; tagSYM *catchObject; };  // 0x2c
    unsigned adjectives;        // 0x30
    int field_34;
    union { int tryLow; unsigned frameBase; };  // 0x38: of a try block; of the function
    int tryHigh;                // 0x3c
    int catchHigh;              // 0x40
    int field_44;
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
struct RegisterSymbol {         // 0x64 bytes each
    char field_0[0x20];
    int kind;                   // 0x20
    char field_24[0x40];
};
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0x28];
    tagREGION *region;          // 0x2c
    char field_30[0x40];
    int savedBytes;             // 0x70
    char field_74[8];
    RegisterSymbol *frameRegister;  // 0x7c
    int field_80;
    int field_84;
    char field_88[0x20];
    int frameBytes;             // 0xa8
    char field_ac[0x3c];
    unsigned flags;             // 0xe8
};

enum INIT_TYPE { INIT_0 = 0, INIT_1 = 1, INIT_2 = 2, handlerReference = 0x12 };
enum tagMEMPOOL { POOL_0 = 0, POOL_4 = 4 };
enum PutSymFlags { PUT_2 = 2 };

class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void AssociateInitSymbol(tagSYMBOL *);
};
extern tagSYMTAB Symtab0;

tagSYMBOL *newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long,
                              unsigned char, int);
void RgnMdMakeSymName(tagSYMBOL *, const char *, const char *, int);
void SsrChangeAlignment(tagSYMBOL *, unsigned char);
initil *new_init(INIT_TYPE);
initil **InitCreateSymbolicSubrec(initil **, tagSYMBOL *, long, char, INIT_TYPE);
initil *put_init(initil *, tagSYMBOL *);
int to_be_emitted(tagSYMBOL *);
long log2(unsigned long);
int __cdecl RgnMdTrySortInvertedNesting(const void *, const void *);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);

struct EmitState {
    char field_0[0xdcc8];
    tagFUNC *func;              // 0xdcc8
    char field_dccc[0xf6fc - 0xdccc];
    tagSYMTAB *symtab;          // 0xf6fc
    char field_f700[0x113ec - 0xf700];
    RegisterSymbol *registers;  // 0x113ec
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

// It stands here because the original moves the call out of the loop, knowing that it has no effects.
__declspec(noinline) long log2(unsigned long n)
{
    long bits = 0;
    while (n >>= 1)
        bits++;
    return bits;
}

// Another caller: the argument is not always 4.
unsigned char AlignmentOf(tagSYMBOL *sym)
{
    return (unsigned char)log2(sym->size);
}

#define SymbolTable() (SymbolEmission::DeferSymbolEmission.value ? &Symtab0 : tls_0.state.symtab)

// count is the number of try blocks in the table.
// @ 0x1013b200 open 95% regalloc: with speed off, counts that mark the asserts and empty lists as rare, and reg _i$1#1 esi, _i$1#2 ecx, _end$1 ecx, t848 ecx the hot part has the original's order but for 3 bytes; left are the constant 4 of the catchObject size (edx in the original, across the push), the reload of funclet after the pushes, xor esi before mov edx,esp, and the tail the third arm shares
tagSYMBOL *RgnMdMakeTryBlockMap(tagSTATETABLE *table, int count, tagFUNC *func)
{
    tagREGION **tries = (tagREGION **)_alloca(count * sizeof(tagREGION *));
    tagREGION **end = tries;
    for (int i = 0; i < table->count; i++) {
        tagREGION *region = table->entries[i].region;
        if (region && region->kind == REGION_TRY)
            *end++ = region;
    }
    qsort(tries, count, sizeof(tagREGION *), RgnMdTrySortInvertedNesting);
    bool defer = SymbolEmission::DeferSymbolEmission.value;
    tagMEMPOOL pool = defer ? POOL_4 : POOL_0;
    tagSYMTAB *symtab = defer ? &Symtab0 : DeferredTable();
    tagSYMBOL *map = newnametabwithname(0, symtab, 6, count * 0x14, 4, pool, 4, 0x80, 0, 0);
    RgnMdMakeSymName(map, "tryMap", func->symbol->name, 0);
    SsrChangeAlignment(map, Log2(4));
    map->section = func->symbol->info->section;
    SymbolEmission::AssociateInitSymbol(map);
    initil *head = new_init(INIT_0);
    head->symbolSize = map->size;
    initil **tail = &head->next;
    for (int i = 0; i < count;) {
        tagREGION *region = tries[i];
        bool defer = SymbolEmission::DeferSymbolEmission.value;
        tagMEMPOOL pool = defer ? POOL_4 : POOL_0;
        tagSYMTAB *symtab = defer ? &Symtab0 : tls_0.state.symtab;
        tagSYMBOL *handlers = newnametabwithname(0, symtab, 6, region->handlerCount * 0x14, 4, pool, 4, 0x80, 0, 0);
        SsrChangeAlignment(handlers, (unsigned char)log2(4));
        handlers->section = tls_0.state.func->symbol->info->section;
        SymbolEmission::AssociateInitSymbol(handlers);
        i++;
        RgnMdMakeSymName(handlers, "handlerMap", func->symbol->name, i);
        initil *handlerHead = new_init(INIT_0);
        handlerHead->symbolSize = handlers->size;
        initil **at = &handlerHead->next;
        for (int j = 0; j < region->handlerCount; j++) {
            tagREGION *handler = region->handlers[j];
            tagFUNC *funclet = handler->funclet;
            SET_INT(at, handler->adjectives);
            at = &(*at)->next;
            if (handler->catchType) {
                at = InitCreateSymbolicSubrec(at, handler->catchType, 0, 4, INIT_2);
            } else {
                SET_INT(at, 0);
                at = &(*at)->next;
            }
            if (handler->catchObject) {
                if (func->frameRegister->kind == 5) {
                    SET_INT(at, handler->catchObject->frameOffset);
                } else {
                    unsigned base = func->region->frameBase;
                    if (func->flags & 0x4000000)
                        base = func->frameRegister != &tls_0.state.registers[6] ? base : 0;
                    SET_INT(at, handler->catchObject->frameOffset + base);
                }
            } else {
                SET_INT(at, 0);
            }
            at = &(*at)->next;
            at = InitCreateSymbolicSubrec(at, funclet->symbol, 0, 4, handlerReference);
            int frame = funclet->frameBytes + 0x10;
            if (func->field_80 == func->field_84)
                frame += handler->funclet->savedBytes;
            else
                frame += 8;
            SET_INT(at, frame);
            at = &(*at)->next;
        }
        put_init(handlerHead, handlers);
        to_be_emitted(handlers);
        putsym(SymbolTable(), handlers, PUT_2);
        SET_INT(tail, region->tryLow);
        tail = &(*tail)->next;
        SET_INT(tail, region->tryHigh);
        tail = &(*tail)->next;
        SET_INT(tail, region->catchHigh);
        tail = &(*tail)->next;
        SET_INT(tail, region->handlerCount);
        tail = &(*tail)->next;
        tail = InitCreateSymbolicSubrec(tail, handlers, 0, 4, handlerReference);
    }
    put_init(head, map);
    to_be_emitted(map);
    putsym(SymbolTable(), map, PUT_2);
    return map;
}
