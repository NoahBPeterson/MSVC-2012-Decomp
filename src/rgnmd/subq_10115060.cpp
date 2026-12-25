// build: ltcg
// RgnMdEmitIpToStateMap: makes the table that gives the exception state of each code address of
// a function and its funclets, and enters it into the C++ function-info record.
#include "tuple.h"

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
    char field_10[0x10];
    char field_20[8];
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
struct RegionList {
    tagREGION *region;
    RegionList *next;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;               // 0x1c
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;        // 0x08
    char field_c[0x20];
    tagREGION *region;          // 0x2c
    RegionList *regions;        // 0x30
    char field_34[0xb0];
    unsigned flags;             // 0xe4
};
struct tagFUNCLOC {
    int field_0;
    int offset;                 // 0x04
    int state;                  // 0x08
    int field_c[2];
};
struct SectionOwner { tagSYMBOL *symbol; };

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
template<int pool, class T> T *AllocateArray(unsigned);
// It keeps none of the addresses it gets (its body is in ipstatemap.cpp), which the link of the original knew: count
// stays in a register up to that call.
__declspec(noalias) void RgnMdEmitSepCodeIpToStateMap(Tuple *, Tuple *, int *, initil ***, int *);
initil *new_init(INIT_TYPE);
initil **InitCreateSymbolicSubrec(initil **, tagSYMBOL *, long, char, INIT_TYPE);
initil *put_init(initil *, tagSYMBOL *);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);

struct ThreadState {
    char field_0[0xdccc];
    tagFUNC *func;              // 0xdccc
    SectionOwner *owner;        // 0xdcd0
    char field_dcd4[0xf704 - 0xdcd4];
    tagSYMTAB *symtab;          // 0xf704
    char field_f708[0x107fc - 0xf708];
    int separateCode;           // 0x107fc
    char field_10800[0x119f0 - 0x10800];
    tagFUNCLOC *locations;      // 0x119f0
    char field_119f4[0x123f4 - 0x119f4];
    int noFunclets;             // 0x123f4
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

static __forceinline unsigned char Log2(unsigned n)
{
    int bits = 0;
    while (n >>= 1)
        bits++;
    return (unsigned char)bits;
}

static __forceinline bool IsFunclet(int kind)
{
    return kind == 7 || kind == 8 || kind == 5 || kind == 6;
}

// Read again at each use in the original. Through a reference it is; two plain reads become one.
static __forceinline int NoFunclets()
{
    auto &value = tls_0.noFunclets;
    return value;
}

static __forceinline tagFUNCLOC *LocationOf(Tuple *t)
{
    return t->field_2c == -1 ? 0 : &tls_0.locations[t->field_2c];
}

// The function of unwindmd/locations.cpp, for the link to see that it writes no memory.
__declspec(noinline) tagFUNCLOC *UWGetFuncLoc(Tuple *t)
{
    return LocationOf(t);
}

// The offset of an instruction from the start of its function. The byte is read before the call.
static __forceinline int UWGetTupleOffset(Tuple *t)
{
    unsigned char past = *(unsigned char *)&t->field_24;
    return UWGetFuncLoc(t)->offset - past;
}

// @ 0x10115060 forced 0,1,2,3,4,18,19,20,5,6,28,8,9,10,11,12,13,14,15,16,17,34,35,36,40,41,21,22,23,24,29,38,31,25,26,27,32,33,39,37,7,30/42,43,44,45,46,47,48,49,50,51,52,53,54,55,58,56,57; frame align on; speed off; counts entry=1000 fill L19#1=1/0 L57#1=1/0 L60#1=0/1 L63#1=0/1 L73#1=0/1 L48#1=9/1 L17#1=2/1 L35#1=1/1; prio _pieces$1 50; reg t819 eax
void RgnMdEmitIpToStateMap(initil ***record, tagFUNC *func)
{
    initil *head = new_init(INIT_0);
    initil **tail = &head->next;
    initil **at = tail;
    unsigned pieces = 0;                             // of separated code
    Tuple **starts = AllocateArray<8, Tuple *>(0xff);
    Tuple **ends = AllocateArray<8, Tuple *>(0xff);
    ends[0] = 0;
    starts[0] = 0;
    int count = 0;
    int state = -2;
    RegionList *next = func->regions;
    tagFUNC *saved = tls_0.func;
    tagFUNC *current = func;
    do {
        tls_0.func = current;
        if (current->region->kind != 7) {
            for (Tuple *t = current->graph->first->first; t; t = t->next) {
                if (tls_0.separateCode && !(current->flags & 0x80000)) {
                    if (t->kind == 0x16 && t->opcode == 0x59f) {
                        if (pieces)
                            ends[pieces - 1] = t->prev;
                        starts[pieces] = t;
                        ends[pieces] = 0;
                        pieces++;
                        state = -2;
                    }
                    if (!t->next)
                        ends[pieces - 1] = t;
                    if (pieces && !ends[pieces - 1])
                        continue;
                }
                if (t->flags & TUPLE_IS_INSTR) {
                    int newState = LocationOf(t)->state;
                    if (newState != state && newState != -2) {
                        state = newState;
                        int offset = UWGetTupleOffset(t);
                        initil **spot = InitCreateSymbolicSubrec(tail, current->symbol, offset, 4, handlerReference);
                        SET_INT(spot, newState);
                        tail = &(*spot)->next;
                        at = tail;
                        count++;
                    }
                }
            }
        }
        do {
            if (current == func)
                current = 0;
            else
                next = next->next;
        } while (!NoFunclets() && next && !IsFunclet(next->region->kind));
        current = next && !NoFunclets() ? next->region->funclet : 0;
    } while (current);
    tls_0.func = saved;

    for (unsigned i = 0; i < pieces; i++)
        RgnMdEmitSepCodeIpToStateMap(starts[i], ends[i], &state, &at, &count);

    if (count) {
        bool defer = SymbolEmission::DeferSymbolEmission.value;
        tagMEMPOOL pool = defer ? POOL_4 : POOL_0;
        tagSYMTAB *symtab = defer ? &Symtab0 : tls_0.symtab;
        unsigned size = count * 8;
        __assume(size != 0);                         // computed before the arguments are pushed
        tagSYMBOL *map = newnametabwithname(0, symtab, 6, size, 4, pool, 4, 0x80, 0, 0, 0);
        RgnMdMakeSymName(map, "ip2state", func->symbol->name, 0);
        map->section = tls_0.owner->symbol->info->section;
        SymbolEmission::AssociateInitSymbol(map);
        SsrChangeAlignment(map, Log2(4));
        head->symbolSize = map->size;
        put_init(head, map);
        putsym(SymbolEmission::DeferSymbolEmission.value ? &Symtab0 : tls_0.symtab, map, PUT_2);
        initil *made = new_init(INIT_1);
        initil **where = *record;
        *where = made;
        (*where)->count = 1;
        (*where)->size = 4;
        (**record)->kind = 2;
        (**record)->value = count;
        *record = &(**record)->next;
        *record = InitCreateSymbolicSubrec(*record, map, 0, 4, handlerReference);
    } else {
        initil *made = new_init(INIT_1);
        initil **where = *record;
        *where = made;
        (*where)->count = 2;
        (*where)->size = 4;
        (**record)->kind = 2;
        (**record)->value = 0;
        *record = &(**record)->next;
    }
}

// Not a function of the original. It stands for the only caller, RgnMdEmitCppFuncInfoStruct (subq_10115390.cpp), of
// which this is the part around the call: the link sees that 'record' is the address of a local, which no store into an
// initialiser changes.
initil **EmitIpToStateMapInto(initil **tail, tagFUNC *func)
{
    initil **at = tail;
    RgnMdEmitIpToStateMap(&at, func);
    *at = new_init(INIT_1);
    return at;
}
