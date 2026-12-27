// @ 0x100ff6a0 forced 0,6,7,1,2,3,4,5
// build: /GS
// insertfilename from p2symtab.obj: enters the file name just read in the module's
// 0x7f-bucket file table; the (len, kind, bytes) hash blob is shared by every file of
// the same name (see the 2005 reference, adapted to the 2012 data).
#include <string.h>
#include "context.h"

struct FILEENT {
    FILEENT *next;                              // +0
    unsigned long key;                          // +4
    void *name;                                 // +8
    unsigned char *hash;                        // +0xc
};

struct FILENAMESTRINGITEM {
    FILENAMESTRINGITEM *next;
    unsigned short *name;
    int field_8;
    unsigned long hash;
};

struct tagSYMBOL {
    char field_0[0x28];
    unsigned long field_28;                      // the current file key
};

struct tagMOD {
    char field_0[0x2c];
    FILEENT *filetable[0x7f];                    // +0x2c, indexed by key % 0x7f
};

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned, unsigned long,
    const char *, int, unsigned short *, int);
char *__fastcall getmem(unsigned pool, unsigned size);
FILENAMESTRINGITEM *LookupFilenameString(unsigned short *name);

void __fastcall insertfilename(tagSYMBOL *sym, unsigned char *hash, unsigned char len,
    unsigned char kind)
{
    unsigned short wname[0x106];
    FILEENT *e = (FILEENT *)getmem(4, 0x10);
    FILENAMESTRINGITEM *item;
    unsigned char *b;
    unsigned long bucket;

    e->key = sym->field_28;
    MultiByteToWideChar(0xfde9, 0, tlsContext.nameBuffer, -1, wname, 0x104);
    item = LookupFilenameString(wname);
    e->name = item->name;
    b = (unsigned char *)item->field_8;
    if (b != 0 && b[0] == len && b[1] == kind && memcmp(hash, b + 2, len) == 0) {
        e->hash = b;
    } else {
        b = (unsigned char *)getmem(4, len + 2);
        memcpy(b + 2, hash, len);
        b[0] = len;
        b[1] = kind;
        e->hash = b;
        item->field_8 = (int)b;
    }
    bucket = sym->field_28 % 0x7f;
    e->next = tlsContext.module->filetable[bucket];
    tlsContext.module->filetable[bucket] = e;
}
