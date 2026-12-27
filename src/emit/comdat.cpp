#include <string.h>
#include "context.h"
struct tagMOD;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;
    char *name;
    tagMOD *module;
    char field_c[0x28];
    unsigned char kind, field_35, flags;
    char field_37[4];
    char *className;
    char field_3f[12];
    unsigned char segmentKind, sectionType, flags_4d;
    char field_4e[4];
    unsigned long attributes;
    char field_56[8];
    tagSYMBOL *base;
    unsigned char association;
};
#pragma pack(pop)
enum tagSSR_TYPE { SSR_SEGMENT = 9 };
int ssr_sizeof(tagSSR_TYPE);
char *getmem(unsigned, unsigned);
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
int SsrMapSectionAttributes(tagSYMBOL *, char **, unsigned long *);

// @ 0x1018e030 forced 0,2,3,5,6,7,1/4
tagSYMBOL *newcomdat(char *name, char *className, unsigned long key, int type,
                     int association, tagSYMBOL *base, int)
{
    int size = ssr_sizeof(SSR_SEGMENT);
    tagSYMBOL *seg;
    if (((tagSYMBOL * volatile&)tlsContext.freeSymbols[9])) {
        seg = ((tagSYMBOL * volatile&)tlsContext.freeSymbols[9]);
        ((tagSYMBOL * volatile&)tlsContext.freeSymbols[9]) = seg->next;
        memset(seg, 0, size);
    } else {
        seg = (tagSYMBOL *)getmem(4, size);
    }
    seg->kind = SSR_SEGMENT;
    seg->module = tlsContext.module;
    seg->flags |= 0x20;
    SSSetKey(seg, key);
    seg->name = name;
    seg->sectionType = (unsigned char)type;
    seg->className = className;
    seg->segmentKind = 7;
    seg->association = (unsigned char)association;
    // Keep a local parent in the two paths that dereference it to avoid reloading base.
    if (association == 5) {
        tagSYMBOL *parent = base;
        seg->base = parent;
        parent->flags_4d |= 1;
    } else if (association == 8) {
        seg->base = base;
    } else {
        tagSYMBOL *parent = base;
        seg->base = parent;
        seg->attributes = parent->attributes;
    }
    // The attribute output reuses the incoming base pointer's stack slot.
    unsigned long *attributes = reinterpret_cast<unsigned long *>(&base);
    SsrMapSectionAttributes(seg, 0, attributes);
    seg->attributes = *attributes;
    return seg;
}
