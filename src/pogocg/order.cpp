// Profile-guided code ordering (pogocg.obj).
#include "pogocg.h"
#include "context.h"

// @ 0x10207f70 exact
void __fastcall PogoCgAddToOrderList(tagSYMBOL *sym, unsigned index)
{
    g_103fa204.value[index] = (tagCALLGRAPHNODE *)sym->field_58_u;
}

// @ 0x102096c0 exact
tagSYMBOL *__fastcall PogoCgMapPogoSymIdToSsr(unsigned long id)
{
    unsigned slot = (id - PogoDbGetSymbolHashPrime()) >> 2;
    return (tagSYMBOL *)g_103fa21c.value[slot];
}

// @ 0x10209c40 forced frame align pad
void __fastcall PogoCgWpaPostPass()
{
    if (PogoMasterFlag.value == 2)
        PogoCgInitOrderList();
    if (PogoMasterFlag.value == 1)
        PogoCgEstimateRunTimeConstraints();
}

// @ 0x10209c10 exact
void __fastcall PogoCgTrackImportEntry(tagSYMBOL *sym)
{
    tagSYMBOL *head = g_103fa218.value;
    tagSYMBOL **link = &sym->field_80;
    sym->field_84 = &g_103fa218.value;
    *link = head;
    if (head)
        head->field_84 = link;
    g_103fa218.value = sym;
}

// @ 0x10208300 exact
void __fastcall PogoCgDontProbe(tagSYMBOL *sym)
{
    if (tlsContext.profileMode == 2)
        tlsContext.profileMode = 0;
    sym->flags_ae |= 0x900;
}

// @ 0x10208f20 forced 0,4,1,2,5,6,3; counts entry=1000 bi@9.0=0:0:0 fill; speed off
unsigned __fastcall PogoCgGenerateLTCGOrderList()
{
    if (PogoPagePacker.value)
        return LayoutThreadLayoutNodes((tagCALLGRAPHNODE **)&EntryOrderList);
    tagSYMBOL **link = (tagSYMBOL **)&EntryOrderList;
    unsigned i = 0;
    for (++i; ; ++i) {
        if (i >= g_103fa208.value)
            break;
        tagSYMBOL *sym = (tagSYMBOL *)g_103fa204.value[i];
        if (!sym)
            break;
        *link = sym;
        link = (tagSYMBOL **)&sym->offset_u;
    }
    *link = 0;
    return i - 1;
}
