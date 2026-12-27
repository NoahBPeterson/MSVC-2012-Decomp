// build: /Zc:wchar_t- /Oi
// init_values (p2symtab.obj): reads the values of one initializer from the IL.
extern "C" {
void *__cdecl memset(void *, int, unsigned);
void *__cdecl memcpy(void *, const void *, unsigned);
__declspec(dllimport) int __cdecl memcpy_s(void *, unsigned, const void *, unsigned);
}
#pragma function(memcpy)

enum INIT_TYPE {
    INIT_BYTES = 1,             // `count` times a value of `size` bytes; of type 6 the bytes stand elsewhere
    INIT_ADDRESS = 2,           // a symbol's address and an offset
    INIT_STRING = 3,
    INIT_BYTE = 4,
    INIT_REPEATED = 5,          // starts a run of values that are joined into one record
    INIT_END_REPEATED = 6,
    INIT_END_VALUES = 7,
    INIT_KEY = 8,
    INIT_COUNTED_STRING = 0xb,
    INIT_WITH_PREFIXES = 0x10,
    INIT_END_PREFIXES = 0x11,
    INIT_ADDRESS_2 = 0x12,
    INIT_ADDRESS_3 = 0x14,
    INIT_SKIPPED = 0x18
};
enum { TYPE_REAL = 5, TYPE_POINTED = 6 };

struct tagILMAP {
    char *cur;
};
#pragma pack(push, 1)
struct InitPrefix {
    InitPrefix *next;
    char field_4;
    char field_5;
};
struct initil {
    INIT_TYPE kind;             // 0x00
    initil *next;               // 0x04
    union {                     // 0x08
        initil *nextFree;
        long type;
        unsigned long key;
        char byte;
    };
    union {
        struct {
            unsigned short size;        // 0x0c
            union {                     // 0x0e
                char *data;
                char bytes[8];
                char value1;
                short value2;
                long value4;
                long value8[2];
            };
            char field_16[4];
            union {                     // 0x1a
                long count;
                InitPrefix *prefixes;
            };
        };
        struct {
            long offset;                // 0x0c
            char field_10;
        };
        struct {
            int field_c;
            unsigned long variable;     // 0x10: in the first record, the variable's key
        };
    };
};
#pragma pack(pop)
struct tagMOD {
    char field_0[0x28];
    initil *initializers;       // 0x28
    char field_2c[0x298];
    char *firstCountedString;   // 0x2c4
};
struct ThreadState {
    char field_0[0x444];
    initil *freeInits;          // 0x444
    char field_448[0x408];
    tagMOD *module;             // 0x850
};
extern __declspec(thread) ThreadState tls_0;

// Reading through accessors like these, c2 compares a field in memory and loads it again for its use, as the original does.
template<class T> static __forceinline T Read(T &field)
{
    __assume(&field != 0);
    return field;
}

struct _DOUBLE { long lo, hi; };
__declspec(noreturn) void assert(const unsigned short *, int);
char *getmem(unsigned, unsigned);
long loread(tagILMAP *);
short shread(tagILMAP *);
_DOUBLE doread(tagILMAP *);
void nread(tagILMAP *, int, char *);
void int64read(tagILMAP *, long *, long *);
void tiskip(tagILMAP *);
void free_init(initil *);

static __forceinline char cread(tagILMAP *map) { return *map->cur++; }

// The readers of ioin.obj, which the original has inlined here.
static __forceinline unsigned long ReadKey(tagILMAP *map)
{
    unsigned long low = 0, high = 0;
    char *bytes = (char *)&low;
    bytes[0] = cread(map);
    bytes[1] = cread(map);
    if (bytes[1] < 0) {
        bytes[1] &= 0x7f;
        ((char *)&high)[2] = cread(map);
        ((char *)&high)[3] = cread(map);
        low |= high >> 1;
    }
    return low;
}
static __forceinline long ReadLong(tagILMAP *map)
{
    long value = 0;
    char c = cread(map);
    if (c != -128)
        return c;
    ((char *)&value)[0] = cread(map);
    ((char *)&value)[1] = cread(map);
    ((char *)&value)[2] = cread(map);
    ((char *)&value)[3] = cread(map);
    return value;
}
static __forceinline short ReadShort(tagILMAP *map)
{
    short value = 0;
    char c = cread(map);
    if (c != -128)
        return c;
    ((char *)&value)[0] = cread(map);
    ((char *)&value)[1] = cread(map);
    return value;
}
static __forceinline long ReadFloat(tagILMAP *map)
{
    long value;
    nread(map, 4, (char *)&value);
    return value;
}

static __forceinline initil *NewInit(INIT_TYPE kind)
{
    initil *item;
    if (Read(tls_0.freeInits)) {
        item = Read(tls_0.freeInits);
        tls_0.freeInits = item->nextFree;
        memset(item, 0, sizeof(*item));
    } else {
        item = (initil *)getmem(31, sizeof(*item));
    }
    item->kind = kind;
    return item;
}

static __forceinline void ReadScalar(tagILMAP *map, initil *init)
{
    init->type = cread(map);
    init->size = cread(map);
    switch (init->size) {
    case 1:
        init->value1 = cread(map);
        break;
    case 2:
        init->value2 = ReadShort(map);
        break;
    case 4:
        if (init->type == TYPE_REAL)
            init->value4 = ReadFloat(map);
        else
            init->value4 = ReadLong(map);
        break;
    default:
        if (init->type == TYPE_REAL)
            *(_DOUBLE *)init->value8 = doread(map);
        else
            int64read(map, &init->value8[0], &init->value8[1]);
        break;
    }
}

// Whether the key of the variable stands in one of the module's own initializers.
static __forceinline initil *FindVariable(initil *head)
{
    initil *list;
    for (list = tls_0.module->initializers; list; list = list->nextFree) {
        initil *value;
        for (value = list->next; value; value = value->next)
            if (value->key == head->variable)
                break;
        if (value)
            break;
    }
    return list;
}

static __forceinline void ReadString(tagILMAP *map, initil *init, initil *head)
{
    unsigned pool;
    if (FindVariable(head))
        pool = 0x28;
    else
        pool = 0x1f;
    init->kind = INIT_BYTES;
    init->size = shread(map);
    init->data = getmem(pool, init->size);
    nread(map, init->size, init->data);
    init->type = TYPE_POINTED;
}

static __forceinline void ReadCountedString(tagILMAP *map, initil *init)
{
    init->kind = INIT_BYTES;
    init->count = 1;
    init->type = TYPE_POINTED;
    int length = (unsigned short)shread(map);
    init->size = length + 2;
    init->data = getmem(8, init->size);
    init->data[0] = (char)length;
    init->data[1] = ((char *)&length)[1];
    nread(map, length, init->data + 2);
    if (!tls_0.module->firstCountedString) {
        unsigned size = init->size - 2;
        char *copy = getmem(8, size);
        memcpy_s(copy, size, init->data + 2, size);
        tls_0.module->firstCountedString = copy;
    }
}

static __forceinline void ReadPrefixes(tagILMAP *map, initil *init)
{
    InitPrefix **link = &init->prefixes;
    char c;
    do {
        *link = (InitPrefix *)getmem(0x1f, sizeof(InitPrefix));
        (*link)->field_4 = cread(map);
        (*link)->field_5 = cread(map);
        link = &(*link)->next;
        c = cread(map);
    } while (c != INIT_END_PREFIXES);
}

// Puts the bytes of `init` behind those of `run` and frees it.
static __forceinline void Join(initil *run, initil *init)
{
    if (run->kind != INIT_BYTES)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0x1a56);
    unsigned short size = run->size;
    char *first = run->type == TYPE_POINTED ? run->data : run->bytes;
    char *second = init->type == TYPE_POINTED ? init->data : init->bytes;
    char *joined = getmem(0x1f, init->size + (short)size);
    memcpy(joined, first, (short)size);
    memcpy(joined + (short)size, second, init->size);
    run->size += init->size;
    run->type = TYPE_POINTED;
    run->data = joined;
    free_init(init);
}

// @ 0x1011e9d0 forced 0,1,3,8,10,11,12,13,36,51,52,53,57,59,60,62,70,82,83,85,86,92,14,15,23,24,34,35,38,39,40,42,43,45,46,48,63,64,66,9,67,44,61,65,54,56,37,55,58,47,4,5,6,7,84,68,69,41,89,25,49,91/2,16,17,18,19,87,20,21,22,26,27,28,29,30,31,32,33,50,71,80,81,72,73,74,75,76,77,78,79,90,88; frame align pad+callee; reg _joined$1 edi; reg _copy$1 edi; reg t1092 edx; reg t1058 eax
void init_values(tagILMAP *map, initil *head)
{
    initil *run = 0;            // the record into which the values of a repeated group are joined
    initil *last = head;
    int joining = 0;
    int kind;
    while ((kind = cread(map)) != INIT_END_VALUES) {
        if (kind == INIT_END_REPEATED) {
            joining = 0;
            last->next = run;
            last = run;
            run = 0;
            continue;
        }
        if (kind == INIT_SKIPPED) {
            for (long n = loread(map); n > 0; n--)
                tiskip(map);
            continue;
        }
        initil *init = NewInit((INIT_TYPE)kind);
        // The records of three kinds end in a scalar, those of two in a string. The case labels stand inside the
        // branches that read these, so that there is one copy of each.
        int c;
        switch (kind) {
        case INIT_REPEATED:
            init->count = loread(map);
            joining = 1;
            c = cread(map);
            if (c != INIT_BYTES && c != INIT_STRING)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0x198a);
            init->kind = INIT_BYTES;
            if (c == INIT_BYTES) {
                if (0) {
        case INIT_WITH_PREFIXES:
                    ReadPrefixes(map, init);
                }
                if (0) {
        case INIT_BYTES:
                    init->count = 1;
                }
                ReadScalar(map, init);
            } else {
                if (0) {
        case INIT_STRING:
                    init->count = 1;
                }
                ReadString(map, init, head);
            }
            break;
        case INIT_ADDRESS:
        case INIT_ADDRESS_2:
        case INIT_ADDRESS_3:
            init->key = ReadKey(map);
            init->offset = ReadLong(map);
            init->field_10 = cread(map);
            break;
        case INIT_BYTE:
            init->byte = cread(map);
            break;
        case INIT_KEY:
            init->key = loread(map);
            break;
        case INIT_COUNTED_STRING:
            ReadCountedString(map, init);
            break;
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0x1a49);
        }
        if (joining) {
            if (run)
                Join(run, init);
            else
                run = init;
        } else {
            last->next = init;
            last = init;
            if (run)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0x1a4e);
        }
    }
}
