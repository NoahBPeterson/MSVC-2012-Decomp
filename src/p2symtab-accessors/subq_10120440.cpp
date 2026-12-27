// Sets a symbol's hash key, moving its entry to the right bucket of the
// front-end symbol map.
#include "context.h"
#pragma pack(push, 1)
struct tagSYMBOL;
struct initil {
    int kind;
    initil *next;
    union { unsigned format; unsigned long key; initil *link; };
    union {
        struct { unsigned short size; union { char bytes[1]; char *data; short word; int number; int pair[2]; }; };
        struct { int field_c; unsigned long owner; tagSYMBOL *symbol; unsigned flags; };
    };
};
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    char *name;                     // 0x04
    char field_8[0x18];
    unsigned flags;                 // 0x20
    char field_24[4];
    unsigned long key;              // 0x28
    char field_2c[0xa];
    unsigned char field_36;         // 0x36
    initil *init;                   // 0x37
};
#pragma pack(pop)

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
template <class T> class InterlockedCounter { public: volatile T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern InterlockedCounter<unsigned long> L2Key;

struct FESYMMAP {
    struct MapEntry {
        MapEntry *next;             // 0x00
        tagSYMBOL *sym;             // 0x04
    };
    MapEntry *buckets[0x400];
};

#include "accessors.h"
CHECKED_READ(key)
// The old bucket is worked out twice, once for the comparison and once for the index (Read_key keeps the two apart).
// @ 0x10120440 forced 0,1,21,22,2,3,4,14,17,18,20,15,16,19/5,6,7,8,9,11,10,12,13
unsigned long __fastcall SSSetKey(tagSYMBOL *sym, unsigned long key)
{
    if (sym->key != key) {
        if (sym->key && key && sym != (tagSYMBOL *)tlsContext.tls_5924) {
            unsigned was = Read_key(sym) & 0x3ff;
            unsigned to = key & 0x3ff;
            bool moves = was != to;
            unsigned from = Read_key(sym) & 0x3ff;
            FESYMMAP::MapEntry *prev = 0;
            FESYMMAP::MapEntry *entry = (*(FESYMMAP *)tlsContext.symbolMap).buckets[from];
            while (entry && entry->sym != sym) {
                prev = entry;
                entry = entry->next;
            }
            if (entry) {
                if (moves) {
                    if (prev)
                        prev->next = entry->next;
                    else
                        (*(FESYMMAP *)tlsContext.symbolMap).buckets[from] = entry->next;
                }
                if (*(volatile bool *)&moves) {     // read again: the original tests it a second time
                    entry->next = (*(FESYMMAP *)tlsContext.symbolMap).buckets[to];
                    (*(FESYMMAP *)tlsContext.symbolMap).buckets[to] = entry;
                }
            }
            if ((sym->flags & 0x480) && sym->init)
                sym->init->owner = key;
            if (!Ltcg.value || key < L2Key.value)
                sym->field_36 &= ~0x10;
        }
        sym->key = key;
    }
    return key;
}
