// build: ltcg /EHs-c-
// Makes the symbol of an XMM or YMM constant (misc.obj), or finds the one that already holds the same bytes.
#include "context.h"
struct tagSYMTAB { void *field_0; };
char *getmem(unsigned pool, unsigned size);

class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    AutoWriteLock(rwlock *, char *, int);
    __forceinline ~AutoWriteLock() { if (held) lock->Release(); }
};

class TupleType {
public:
    unsigned bits;
    __forceinline unsigned Size() const { return bits & 0xfff; }
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned long field_20;
    char field_24[4];
    unsigned long field_28;
};
struct initil {
    int kind;                        // 0x00
    initil *subrecord;               // 0x04
    int field_8;                     // 0x08
    union {
        struct {
            int field_c;             // 0x0c: the outer record's key
            unsigned long value;     // 0x10
        };
        struct {
            unsigned short size;     // 0x0c
            char *data;              // 0x0e
            char field_12[8];
            int count;               // 0x1a
        };
    };
};
#pragma pack(pop)

union tagXMMVALTYPE { unsigned __int64 lanes[2]; };
union tagYMMVALTYPE { unsigned __int64 lanes[4]; };
template<class T> struct VectorEntry {
    VectorEntry *next;
    T value;
    tagSYMBOL *symbol;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<VectorEntry<tagXMMVALTYPE> *, ValidateNoWorkerWrite> g_103e800c;
extern AccessControlled<VectorEntry<tagYMMVALTYPE> *, ValidateNoWorkerWrite> g_103e8014;

enum tagMEMPOOL { MEMPOOL_4 = 4 };
enum INIT_TYPE { INIT_0 = 0, INIT_1 = 1 };
enum PutSymFlags { PUTSYM_1 = 1 };

extern tagSYMTAB Symtab0;
extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *, unsigned, const char *, ...);
#pragma function(memcmp, memcpy)

// The body of vector_names.cpp: the whole-program link sees that it does not keep the address of `length`.
__declspec(noinline) char *MscConvertConstantValueToName(unsigned char *data, int size, int *length)
{
    *length = size * 2;
    for (int i = 0; i < size; ++i)
        sprintf_s(tlsContext.nameBuffer + 2 * i, sizeof(tlsContext.nameBuffer) - 2 * i, "%.2x", data[size - 1 - i]);
    return tlsContext.nameBuffer;
}
tagSYMBOL *newnametabwithname(char *name, tagSYMTAB *table, unsigned kind, long size, unsigned short type,
                              tagMEMPOOL pool, int storage, unsigned long flags, unsigned char alignment, int insert, int);
initil *new_init(INIT_TYPE);
initil *put_init(initil *, tagSYMBOL *);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
void MscAddVectorConstSsr(unsigned char *data, tagSYMBOL *symbol, int size);

// The alignment as symbols hold it: 1 + log2.
static __forceinline unsigned char alignmentOf(unsigned size)
{
    long log = 0;
    while (size >>= 1)
        ++log;
    return (unsigned char)log + 1;
}

// @ 0x10150940 forced 0,14,15,16,20,17,11,12,13,1,2,5,6,7,8,9,10,19/3,18,4; counts entry=1000 bi@13.0=0:0:0 bi@29.0=0:0:0 fill; speed off; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; reg id ecx; frame align pad; corder _digits$ < _length$; corder _data$ < _digits$; reg t281 ecx; order 4 12 < 10
tagSYMBOL *MscMakeVectorFeSym(unsigned char *data, TupleType type)
{
    int size = type.Size();
    AutoWriteLock guard(global_symtab_lock, 0, 0);
    if (size == 16) {
        for (VectorEntry<tagXMMVALTYPE> *entry = g_103e800c.value; entry; entry = entry->next)
            if (!memcmp(data, &entry->value, 16))
                return entry->symbol;
    }
    for (VectorEntry<tagYMMVALTYPE> *entry = g_103e8014.value; entry; entry = entry->next)
        if (!memcmp(data, &entry->value, size))
            return entry->symbol;

    int length;
    char *digits = MscConvertConstantValueToName(data, type.Size(), &length);
    unsigned nameSize = length + 7;
    char *name = getmem(4, nameSize);
    if (size != 32)
        sprintf_s(name, nameSize, "__xmm@%.*s", length, digits);
    else
        sprintf_s(name, nameSize, "__ymm@%.*s", length, digits);

    tagSYMBOL *symbol = newnametabwithname(name, &Symtab0, 6, size, 4, MEMPOOL_4, 1, 0x1a0, alignmentOf(size), 0, 1);
    symbol->field_20 &= ~0x2000;
    initil *init = new_init(INIT_0);
    unsigned long id = symbol->field_28;        // read before the stores
    init->field_c = 0;
    init->value = id;
    init->subrecord = new_init(INIT_1);
    init->subrecord->count = 1;
    init->subrecord->field_8 = 6;
    init->subrecord->size = (unsigned short)size;
    init->subrecord->data = getmem(5, size);
    memcpy(init->subrecord->data, data, size);
    put_init(init, symbol);
    symbol = putsym(&Symtab0, symbol, PUTSYM_1);
    MscAddVectorConstSsr(data, symbol, size);
    return symbol;
}
