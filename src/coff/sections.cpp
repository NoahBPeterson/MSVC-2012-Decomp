// build: /Ob1
#include <time.h>
#include "access.h"

extern AccessControlled<int, ValidateNoWorkerWrite> Self_build;

// @ 0x100f6e80 forced 0,2,3,1
unsigned long coff_gettime()
{
    if (Self_build.value)
        return 0;
    __time64_t timestamp;
    _time64(&timestamp);
    return (unsigned long)timestamp;
}

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    unsigned long section_size;
    char field_1c[12];
    unsigned long key;
    char field_2c[0x17];
    unsigned alignment;
    char field_47[7];
    long section;
    unsigned long characteristics;
};
#pragma pack(pop)

struct section_s {
    section_s *next;
    tagSYMBOL *symbol;
};
class rwlock;
extern rwlock *global_symtab_lock;
extern LockedAccess<section_s *, global_symtab_lock> g_103e5f60[16];    // the sections, by name
char *getmem(unsigned, unsigned);
long coff_sectid(tagSYMBOL *);
long CoffSetSection(long);
unsigned long CoffGetOffset(long);
void IfilePutNbytes(const char *, unsigned, int);
unsigned long coff_scn_align(unsigned);
void CoffUpdateSectionAlignment(long, unsigned long);

// @ 0x101b3d10 exact
section_s *add_section(tagSYMBOL *sym)
{
    section_s *item = (section_s *)getmem(10, sizeof(section_s));
    item->symbol = sym;
    unsigned bucket = sym->key & 15;
    item->next = g_103e5f60[bucket].value;
    g_103e5f60[bucket].value = item;
    return item;
}

// @ 0x101009c0 forced 0,2,1; frame align pad
void coff_setsection(tagSYMBOL *sym)
{
    long section = coff_sectid(sym);
    CoffSetSection(section);
    unsigned long offset = CoffGetOffset(section);
    if (offset >= sym->section_size)
        return;
    // The repeated fill byte lives four bytes below the frame pointer.
    char fill[8];
    fill[4] = 0;
    IfilePutNbytes(&fill[4], sym->section_size - offset, 1);
}

// @ 0x101aefb0 exact
void coff_closesection(tagSYMBOL *sym)
{
    if (!(sym->characteristics & 0xf00000))
        CoffUpdateSectionAlignment(sym->section, coff_scn_align(sym->alignment));
    if (sym->section_size)
        coff_setsection(sym);
}
