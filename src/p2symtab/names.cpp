// build: /Ob1
#include "symtab.h"
#include "context.h"

tagSYMBOL *newlabel();
tagSYMBOL *newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short,
                              tagMEMPOOL, int, unsigned long, unsigned char, int, int);

// @ 0x101a4a10 forced frame align on
tagSYMBOL *newnametabwithname(char *name, tagSYMTAB *table, unsigned kind, long size,
                              unsigned short type, tagMEMPOOL pool, int storage,
                              unsigned long flags, unsigned char alignment, int insert)
{
    return newnametabwithname(name, table, kind, size, type, pool, storage, flags, alignment, insert, 0);
}

// @ 0x1008f780 exact
tagSYMBOL *newnametab(tagSYMTAB *table, unsigned kind, long size, unsigned short type,
                      tagMEMPOOL pool, int storage, unsigned long flags, unsigned char alignment)
{
    return newnametabwithname(0, table, kind, size, type, pool, storage, flags, alignment, 1);
}

// The linked callers specialize the type, pool and flags to 1, 0 and 0.
// @ 0x1008f740 forced reg t81 esi; reg kind ecx; prio kind first
tagSYMBOL *newname_mustalign(unsigned kind, long size, unsigned short, tagMEMPOOL,
                             int storage, unsigned long, unsigned char alignment)
{
    return newnametab(tlsContext.funcSymtab, kind, size, 1, MEMPOOL_ZERO, storage, 0, alignment);
}

// @ 0x1008cf40 forced frame align pad
tagSYMBOL *funcnewlabel(tagFUNC *func)
{
    tagSYMTAB *saved = tlsContext.funcSymtab;
    tlsContext.funcSymtab = func->symbols;
    tagSYMBOL *label = newlabel();
    tlsContext.funcSymtab = saved;
    return label;
}
