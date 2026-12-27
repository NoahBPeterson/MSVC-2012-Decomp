#include "context.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;
    char field_35[6];
    unsigned flags;
    char field_3f[4];
    unsigned alignment;
    char field_47[4];
    unsigned char segmentKind;
    unsigned char sectionType;
    char field_4d[0x11];
    tagSYMBOL *base;
    unsigned char association;
};
#pragma pack(pop)
struct tagMOD {
    char field_0[0x2e8];
    tagSYMBOL *symbols;
    tagSYMBOL *types;
};
tagSYMBOL *newseg(const char *, char *, unsigned long, int, int);
tagSYMBOL *seginit(tagSYMBOL *);
tagSYMBOL *symadd(tagSYMBOL *, int);
tagSYMBOL *symlook(unsigned long, tagMOD *);
tagSYMBOL *get_nonimport(tagSYMBOL *);

// @ 0x100ffe00 forced frame align pad
void build_Symbols_seg()
{
    tagSYMBOL *seg = newseg("$$SYMBOLS", "DEBSYM", 7, 0x13, 1);
    seg->alignment = 1;
    seg->segmentKind = 0;
    tlsContext.module->symbols = seg;
}

// @ 0x101b3aa0 forced frame align pad
void build_Types_seg()
{
    tagSYMBOL *seg = newseg("$$TYPES", "DEBTYP", 8, 0x14, 1);
    seg->alignment = 1;
    seg->segmentKind = 0;
    tlsContext.module->types = seg;
}

// @ 0x10100d60 forced frame align pad
tagSYMBOL *build_XData_seg(tagSYMBOL *base, unsigned long key)
{
    tagSYMBOL *seg = newseg(".xdata", "XDATA", key, 0x10, 0);
    seginit(seg);
    seg->alignment = 4;
    seg->base = base;
    return symadd(seg, 0);
}

// @ 0x10100da0 forced frame align pad
tagSYMBOL *build_PData_seg(tagSYMBOL *base, unsigned long key, int add)
{
    tagSYMBOL *seg = newseg(".pdata", "PDATA", key, 0xe, 0);
    seginit(seg);
    seg->alignment = 4;
    seg->base = base;
    if (add)
        seg = symadd(seg, 0);
    return seg;
}

// Keep the kind load separate from the comparison in both accessors.
// The association byte is read even when its value isn't used.
// @ 0x10116930 exact
tagSYMBOL *extract_base_text_segm(tagSYMBOL *seg)
{
    volatile tagSYMBOL *fields = seg;
    unsigned char kind = fields->segmentKind;
    _ReadWriteBarrier();
    if (kind == 7) {
        (void)fields->association;
        return seg->base;
    }
    return seg;
}

// @ 0x1011c9b0 exact
tagSYMBOL *GetSymbolSegment(tagSYMBOL *seg)
{
    volatile tagSYMBOL *fields = seg;
    unsigned char kind = fields->segmentKind;
    _ReadWriteBarrier();
    if (kind == 7 && seg->association != 5 && seg->association != 8)
        seg = seg->base;
    return seg;
}

// @ 0x101b0a10 forced 0,2,4,1~,3; reg _sym$1 ecx
tagSYMBOL *EmitGetSsrFromKey(unsigned long key)
{
    tagSYMBOL *sym = symlook(key, tlsContext.module);
    if ((sym->kind == 4 || sym->kind == 1) && (sym->flags & 0x400))
        sym = get_nonimport(sym);
    return sym;
}
