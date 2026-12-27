// Prints an initialized symbol: its segment, its name and each of its values.
#include "context.h"
struct tagSYMBOL;
struct tagMOD;
int __cdecl LiPrint(const char *format, ...);
extern const char szNewline[];
#pragma pack(push, 1)
struct initil {
    int kind;
    initil *next;                   // 0x04
    int type;                       // 0x08
    union { int offset; unsigned short size; }; // 0x0c
    union { unsigned long key; };   // 0x10
};
struct initdata {
    int field_0[2];
    int type;                       // 0x08
    unsigned short size;            // 0x0c
    union { unsigned char byte; unsigned short word; unsigned dword; unsigned dwords[2]; char data[12]; }; // 0x0e
    int count;                      // 0x1a
};
struct tagSYMBOL {
    int field_0;
    const char *name;               // 0x04
    int field_8;
    tagSYMBOL *segment;             // 0x0c
    int field_10[2];
    int offset;                     // 0x18
    char field_1c[0x18];
    unsigned char storage;          // 0x34
    char field_35[6];
    unsigned bits;                  // 0x3b
    int size;                       // 0x3f
};
#pragma pack(pop)

tagSYMBOL *symlook(unsigned long key, tagMOD *module);
tagSYMBOL *get_nonimport(tagSYMBOL *sym);
void WvmMdPrintInitSymNameSeg(tagSYMBOL *sym, tagSYMBOL *segment, initil *init);
void WvmMdPrintInitSymName(tagSYMBOL *sym, long offset, tagSYMBOL *segment, initil *init);
int LiUndnameComment(tagSYMBOL *sym, int flag);
void WvmMdPrintOrg(long offset);
long WvmMdPrintInit(initil *init);
// @ 0x101f53b0 forced conv ?WvmMdPrintInitSymName@@YIXPAUtagSYMBOL@@J0PAUinitil@@@Z dead=3; reg _init$1 esi
void WvmMdPrintInitSym(initil *init)
{
    tagSYMBOL *sym = symlook(init->key, tlsContext.module);
    if ((sym->storage == 4 || sym->storage == 1) && sym->bits & 0x400)
        sym = get_nonimport(sym);
    initil *value = init->next;
    tagSYMBOL *segment = sym->segment;
    initil *align = 0;
    if (value->kind == 4) {
        align = value;
        value = value->next;
    }
    WvmMdPrintInitSymNameSeg(sym, segment, align);
    tlsContext.column = 0;
    LiPrint(szNewline);
    WvmMdPrintInitSymName(sym, init->offset, segment, align);
    if (sym->name && *sym->name == '?')
        LiUndnameComment(sym, 1);
    for (; value; value = value->next) {
        long size;
        if (value->kind == 0) {
            size = value->offset + sym->offset - segment->size;
            if (size) {
                WvmMdPrintOrg(size);
                tlsContext.column = 0;
                LiPrint(szNewline);
                segment->size += size;
            }
        } else {
            size = WvmMdPrintInit(value);
            if (segment)
                segment->size += size;
        }
    }
    tlsContext.column = 0;
    LiPrint(szNewline);
}
