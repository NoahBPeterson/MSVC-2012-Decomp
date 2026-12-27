// build: /Ob1 /Oi
#include "coffemit.h"
#include <string.h>
#include "context.h"

struct tagMOD;
struct tagSYMBOL {
    int field_0;
    char *name;
    tagMOD *module;
    char field_c[0x50];
    unsigned long defaultKey;
};
tagSYMBOL *symlook(unsigned long, tagMOD *);
unsigned long IfileSize(tagIFILE *);
void IfileCopyToBufferOrFile(int, tagIFILE *, char *, unsigned);
unsigned long WriteReloc(tagCOFF_PHYSSECT *, unsigned long, char *);
unsigned long ModEnumerateExternalFilenames(unsigned short *, unsigned);
void *p2malloc(unsigned);

class CEnumExternalFilenames {
public:
    void *AllocBuffer(int);
};

class CLinkData {
public:
    char *data;
    unsigned size;
    int ownsData;
    void *AllocBuffer(int);
};

// @ 0x100f65d0 exact
void LtcgGetSymName(tagSYMBOL *sym, void *out)
{
    CLinkData *link = (CLinkData *)out;
    char *name = sym->name;
    unsigned size = strlen(name) + 1;
    link->data = name;
    link->size = size;
}

// @ 0x100f7040 exact
void LtcgGetSymDefaultName(tagSYMBOL *sym, void *out)
{
    tlsContext.module = sym->module;
    LtcgGetSymName(symlook(sym->defaultKey, sym->module), out);
}

// Unlike symbol names, the section name length excludes the terminator.
// @ 0x100f5b20 exact
void LtcgGetContribSectionName(void *contribution, void *out)
{
    CLinkData *link = (CLinkData *)out;
    char *name = ((tagCOFF_PHYSSECT *)contribution)->section->name;
    unsigned size = strlen(name);
    link->data = name;
    link->size = size;
}

// @ 0x101947d0 exact
void LtcgGetExternalFilenames(void *out)
{
    unsigned count = ModEnumerateExternalFilenames(0, 0);
    void *names = ((CEnumExternalFilenames *)out)->AllocBuffer(count);
    ModEnumerateExternalFilenames((unsigned short *)names, count);
}

// @ 0x100f5dd0 forced conv ?IfileCopyToBufferOrFile@@YIXHPAUtagIFILE@@PADI@Z dead=3
void LtcgGetContribContentsRW(void *contribution, void *out)
{
    tagCOFF_PHYSSECT *section = (tagCOFF_PHYSSECT *)contribution;
    CLinkData *link = (CLinkData *)out;
    unsigned size = IfileSize(section->file);
    link->ownsData = 1;
    link->size = size;
    link->data = (char *)p2malloc(size);
    IfileCopyToBufferOrFile(0, section->file, link->data, 0);
}

// COFF stores an overflow count in an extra ten-byte relocation.
// @ 0x100f5910 forced 0,2/1
void LtcgGetContribRelocs(void *contribution, void *out)
{
    tagCOFF_PHYSSECT *section = (tagCOFF_PHYSSECT *)contribution;
    unsigned count = section->relocations;
    if (count >= 0xffff)
        ++count;
    void *data = ((CLinkData *)out)->AllocBuffer(count * 10);
    WriteReloc(section, 0, (char *)data);
}
