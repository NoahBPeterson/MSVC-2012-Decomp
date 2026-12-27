// Enters a symbol in the current module's map of symbols, or in every module's when there is no current one.
#pragma pack(push, 1)
struct tagMOD;
struct tagGLOBALREF;
struct tagSYMBOL {
    tagSYMBOL *nextL2;
    unsigned short *name;           // 0x4
    tagMOD *module;                 // 0x8
    int field_c;
    int field_10;
    unsigned long l1Key;            // 0x14
    int field_18;
    int type;                       // 0x1c
    union {
        unsigned flags;             // 0x20
        struct {
            unsigned : 5;
            unsigned initState : 2; // bits 5-6
            unsigned : 25;
        } bits;
    };
    int field_24;
    unsigned long key;              // 0x28
    int field_2c[2];
    unsigned char kind;             // 0x34: 1 managed, 4 native
    unsigned char field_35;
    unsigned char flags36;          // 0x36
    unsigned char field_37[4];
    union {
        unsigned typeInfo;          // 0x3b
        struct {
            unsigned : 5;
            unsigned category : 4;  // bits 5-8
            unsigned : 6;
            unsigned isExtEntry : 1; // bit 15
            unsigned isWeak : 1;    // bit 16
            unsigned : 15;
        } info;
    };
    unsigned char field_3f[0x15];
    tagGLOBALREF *globalRef;        // 0x54
    unsigned char field_58[4];
    unsigned char flags5c;          // 0x5c
    unsigned short refCount;        // 0x5d
};
#pragma pack(pop)
struct tagGLOBALREF { tagSYMBOL *definition; };
struct tagSSRMAP;
struct tagPCHFILELIST;
struct tagMOD {
    tagMOD *next;
    void *field_4;
    unsigned short *name;           // 0x8
    tagSSRMAP **ssrMap;             // 0xc
    char field_10[0x250 - 0x10];
    int field_250;
    int field_254, field_258;
    int field_25c, field_260, field_264;
    int field_268, field_26c, field_270;
    int field_274, field_278, field_27c;
    int field_280, field_284, field_288;
    int field_28c, field_290, field_294;
    int field_298, field_29c, field_2a0;
    int field_2a4, field_2a8, field_2ac;
    tagPCHFILELIST *pch;            // 0x2b0
    char field_2b4[0x388 - 0x2b4];
    unsigned flags388;              // 0x388
    char field_38c[0x398 - 0x38c];
    unsigned flags398;              // 0x398
    char field_39c[0x3b0 - 0x39c];
};
extern __declspec(thread) tagMOD *tls_850;
#include <string.h>
#pragma intrinsic(memset)
struct tagSSRMAP {
    tagSSRMAP *next;
    unsigned long l1Key, l2Key;
    static tagSSRMAP *NewMap(tagSYMBOL *, unsigned long);
};
extern __declspec(thread) void *tls_854;
extern __declspec(thread) tagSSRMAP *tls_448;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
tagSYMBOL *ModPutL2Ssr(tagSYMBOL *);
char *getmem(unsigned, unsigned);
template<class T> static __forceinline T *ListNew(int pool, T **freeList)
{
    T *item;
    if (freeList && *freeList) {
        item = *freeList;
        *freeList = item->next;
        memset(item, 0, sizeof(T));
    } else
        item = (T *)getmem(pool, sizeof(T));
    return item;
}
// @ 0x10120b50 forced 0,1,2,3,5,6,13,14,4,7,12,8,10,11,9
tagSYMBOL *ModPutSsr(tagSYMBOL *sym)
{
    unsigned long key = sym->key;
    sym->l1Key = key;
    if (tls_850) {
        sym = ModPutL2Ssr(sym);
        if (sym->kind == 0xb)
            return sym;
        {
            unsigned bucket = key & 0x3ff;
            tagSSRMAP *entry = ListNew(4, &tls_448);
            entry->l1Key = key;
            entry->l2Key = sym->key;
            entry->next = tls_850->ssrMap[bucket];
            tls_850->ssrMap[bucket] = entry;
        }
    } else {
        int first = 1;
        for (tls_850 = ModListHead.value; tls_850; tls_850 = tls_850->next) {
            tls_854 = tls_850->field_4;
            if (first) {
                sym = ModPutSsr(sym);
                first = 0;
            } else
                tagSSRMAP::NewMap(sym, key);
        }
    }
    return sym;
}
