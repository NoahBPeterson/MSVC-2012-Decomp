#include "access.h"

struct FILENAMESTRINGITEM {
    FILENAMESTRINGITEM *next;
    unsigned short *name;
    int field_8;
    unsigned long hash;
};
unsigned long ModHashFileName(unsigned short *name);
char *getmem(unsigned pool, unsigned size);
unsigned short *pwcsdup(const unsigned short *text, int pool);
extern "C" int __cdecl wcscmp(const unsigned short *a, const unsigned short *b);
#pragma intrinsic(wcscmp)
extern AccessControlled<FILENAMESTRINGITEM *, ValidateNoWorkerAccess> g_103e8220[0x7ff];

// Finds the record of a file name, and makes one when it is new.
// @ 0x100ff7f0 forced 0,12,13,1,2,3,4,5,6,7,9,11,10,8
FILENAMESTRINGITEM *LookupFilenameString(unsigned short *name)
{
    unsigned long hash = ModHashFileName(name);
    FILENAMESTRINGITEM **slot = &g_103e8220[hash % 0x7ff].value;
    FILENAMESTRINGITEM *item;
    for (item = *slot; item; slot = &item->next, item = item->next)
        if (item->hash == hash && !wcscmp(name, item->name))
            break;
    if (!item) {
        item = (FILENAMESTRINGITEM *)getmem(4, sizeof(FILENAMESTRINGITEM));
        *slot = item;
        item->name = pwcsdup(name, 4);
        item->field_8 = 0;
        item->hash = hash;
    }
    return item;
}
