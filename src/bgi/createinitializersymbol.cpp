// Makes the named symbol of an initializer section with the given alignment, in the segment of another symbol.
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
#include <string.h>
#pragma intrinsic(strlen)
struct tagSYMTAB;
enum tagMEMPOOL { POOL_0 };
extern tagSYMTAB Symtab0;
char *getmem(unsigned, unsigned);
tagSYMBOL *newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char, int, int);
void SsrSegmap(tagSYMBOL *, int);
// @ 0x101c6bb0 exact
tagSYMBOL *CreateInitializerSymbol(char *name, tagSYMBOL *segment, long size, unsigned char align)
{
    unsigned len = strlen(name) + 1;
    char *copy = getmem(4, len);
    strcpy_s(copy, len, name);
    int log = 0;
    for (unsigned a = align; a >>= 1;)
        log++;
    tagSYMBOL *sym = newnametabwithname(copy, &Symtab0, 6, size, 4, (tagMEMPOOL)4, 4, 0x80, log + 1, 0, 1);
    sym->segment = segment;
    SsrSegmap(sym, 0);
    return sym;
}
