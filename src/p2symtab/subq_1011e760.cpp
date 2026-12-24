// build: /Zc:wchar_t- /Oi
// process_initil (p2symtab.obj): reads the records of the initializer stream.
extern "C" void *__cdecl memset(void *, int, unsigned);

enum INIT_TYPE {
    INIT_VARIABLE = 0,          // the first record of a variable's initializer: its key, its size, then the values
    INIT_SKIPPED_KEY = 9,
    INIT_CODE = 0xa,
    INIT_SKIPPED_BYTE = 0xc,
    INIT_END = 0xf,
    INIT_IN_PCH = 0x13,         // go on in the precompiled header's stream, at the offset that follows
    INIT_SKIPPED_RECORDS = 0x15,
    INIT_FIELD_2C0 = 0x16,
    INIT_VARIABLE_2 = 0x19
};
struct tagILMAP {
    char *cur;                  // 0x00
    char *start;                // 0x04
    unsigned size;              // 0x08
};
#pragma pack(push, 1)
struct initil {
    INIT_TYPE kind;
    initil *values;             // 0x04
    initil *next;               // 0x08: the next variable's, or the next free record
    long size;                  // 0x0c
    unsigned long key;          // 0x10
    char field_14[0xa];
};
#pragma pack(pop)
struct tagMOD {
    char field_0[0x10];
    initil *firstInit;          // 0x10
    initil *lastInit;           // 0x14
    char field_18[0x2a8];
    long field_2c0;
};
struct tagSYMTAB;
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;             // 0x08
    char field_c[0x1c];
    unsigned long hash;         // 0x28
};

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
struct ThreadState {
    char field_0[0x444];
    initil *freeInits;          // 0x444
    char field_448[0x408];
    tagMOD *module;             // 0x850
    char field_854[0xd4d0];
    tagSYMBOL *function;        // 0xdd24
    char field_dd28[0x19dc];
    tagSYMTAB *localSymbols;    // 0xf704
};
extern __declspec(thread) ThreadState tls_0;

// Reading through accessors like these, c2 compares a field in memory and loads it again for its use, as the original does.
template<class T> static __forceinline T Read(T &field)
{
    __assume(&field != 0);
    return field;
}

extern const unsigned short g_10018870[];
__declspec(noreturn) void assert(const unsigned short *, int);
char *getmem(unsigned, unsigned);
unsigned long keyread(tagILMAP *);
long loread(tagILMAP *);
void tiskip(tagILMAP *);
void init_values(tagILMAP *, initil *);
initil *new_init(INIT_TYPE);
void free_init(initil *);
void obj_initializer(initil *);
initil *put_init(initil *, tagSYMBOL *);
tagILMAP *ModGetPchData(tagMOD *);
tagSYMBOL *symlookglobal(unsigned long key, tagMOD *module);
tagSYMBOL *symlooklocal(tagSYMTAB *table, unsigned long key, tagMOD *module);

static __forceinline char cread(tagILMAP *map) { return *map->cur++; }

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

static __forceinline initil *NewInit(INIT_TYPE kind)
{
    initil *item;
    if (Read(tls_0.freeInits)) {
        item = Read(tls_0.freeInits);
        tls_0.freeInits = item->next;
        memset(item, 0, sizeof(*item));
    } else {
        item = (initil *)getmem(31, sizeof(*item));
    }
    item->kind = kind;
    return item;
}

static __forceinline tagSYMBOL *Look(unsigned long key, tagMOD *module)
{
    tagSYMBOL *result = symlookglobal(key, module);
    if (!result) {
        if (Ltcg.value) {
            if (!key)
                return 0;
            if (Read(tls_0.function) && Read(tls_0.function)->module != module)
                return 0;
        }
        if (Read(tls_0.localSymbols))
            result = symlooklocal(Read(tls_0.localSymbols), key, module);
    }
    return result;
}

// @ 0x1011e760 open 84% layout: one choice is left: the profile put the test of 0xa before the one of 9 (switch@ keys are refused with speed off, which makes the compares). All other instructions, registers and slots agree with frame align on; speed off; counts entry=1000 fill bi@93.0=0:0:0 bi@109.0=0:0:0; reg _item$1#1 esi; reg _stream$1 edx; reg t673 dl; prio last for t633, t635 and t637, but for a 0xa that is pushed from esi
void process_initil(tagILMAP *stream)
{
    while (stream->start + stream->size > stream->cur) {
        tagILMAP *map = stream;
        for (;;) {
            INIT_TYPE kind = (INIT_TYPE)cread(map);
            // Tested here and again by the switch: the original has `cmp 0xf / je / jg`.
            if (kind == INIT_END)
                return;
            switch (kind) {
            case INIT_VARIABLE:
            case INIT_VARIABLE_2: {
                unsigned long key = keyread(map);
                initil *init = NewInit(kind);
                init->key = key;
                init->size = ReadLong(map);
                init_values(map, init);
                tagSYMBOL *sym = Look(key, tls_0.module);
                if (sym) {
                    if (Ltcg.value)
                        init->key = sym->hash;
                    put_init(init, sym);
                } else {
                    if (Read(tls_0.module->lastInit))
                        Read(tls_0.module->lastInit)->next = init;
                    else
                        tls_0.module->firstInit = init;
                    tls_0.module->lastInit = init;
                }
                break;
            }
            case INIT_CODE: {
                initil *init = new_init(INIT_CODE);
                init->key = 0;
                init->size = loread(map);
                init_values(map, init);
                obj_initializer(init);
                free_init(init);
                break;
            }
            case INIT_SKIPPED_KEY:
                keyread(map);
                break;
            case INIT_SKIPPED_BYTE:
                map->cur++;
                break;
            case INIT_IN_PCH: {
                long offset = loread(map);
                map = ModGetPchData(tls_0.module);
                map->cur = map->start + offset;
                continue;
            }
            case INIT_SKIPPED_RECORDS:
                for (long pairs = loread(map); pairs > 0; pairs--) {
                    tiskip(map);
                    tiskip(map);
                }
                for (long singles = loread(map); singles > 0; singles--)
                    tiskip(map);
                break;
            case INIT_FIELD_2C0:
                tls_0.module->field_2c0 = loread(map);
                break;
            case -1:
            case INIT_END:
                return;
            default:
                assert(g_10018870, 0x195a);
            }
            break;
        }
    }
}
