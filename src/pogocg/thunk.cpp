// Thunk creation (pogocg.obj).
#include "pogocg.h"

tagSYMBOL *seginit(tagSYMBOL *);
tagSYMBOL *newseg(const char *name, char *className, unsigned long key, int, int);

// The same symbol, with the names of the fields only this function uses.
#pragma pack(push, 1)
struct ThunkSymbol {
    char field_0[0xc];
    tagSYMBOL *section;
    char field_10[0x10];
    unsigned flags;
    char field_24[0x12];
    unsigned char field_36;
    char field_37[0xc];
    unsigned align;
};
#pragma pack(pop)
static __forceinline ThunkSymbol *Thunk(tagSYMBOL *sym) { return (ThunkSymbol *)sym; }

// Puts `sym` in front of the list that starts in `other`.
static __forceinline void LinkBehind(tagSYMBOL **link, tagSYMBOL **head, tagSYMBOL *sym)
{
    *link = *head;
    *head = sym;
    if (*link)
        (*link)->field_84 = link;
    sym->field_84 = head;
}

// @ 0x102080f0 forced frame align pad
void __fastcall PogoCgCreateThunk(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *node = (tagCALLGRAPHNODE *)sym->field_58;
    tagCALLGRAPHCALLSITE *site = node->field_44->callees;
    if (site->field_8 != -1) {
        unsigned sum = node->field_c3 + g_103fa200.value->field_c3;
        if (sum < g_103fa200.value->field_c3 || sum >= 0x3fffffff) {
            site->field_8 = -1;
            return;
        }
        node->field_cb = g_103fa200.value->field_c3;
        g_103fa200.value->field_c3 = sum;
    }
    if (PogoNoMDSThunks.value)
        return;
    PogoPrint(0x86, "\t%s to receive a thunk for intermodule calls\n", und_name_aux(sym, 0, 1));
    tagSYMBOL *dup = PogoCgDuplicateInternalSymbol(sym);
    node->sym = dup;
    *(tagSYMBOL **)node->pad0 = sym;
    sym->flags_ae |= 0x400;
    PogoCgDontProbe(sym);
    sym->flags_ae |= 0x80;
    Thunk(sym)->flags |= 0x400;
    dup->flags_ae |= 0x10;
    dup->field_3b &= 0xfffffdff;
    if (Thunk(sym)->flags & 0x20) {
        unsigned long key = newkey();
        tagSYMBOL *seg = newseg(".text", "CODE", key, 0, 1);
        seginit(seg);
        Thunk(seg)->align = Seg_align.value;
        Thunk(dup)->section = seg;
        Thunk(seg)->field_36 |= 0x10;
        Thunk(dup)->flags &= 0xffffffdf;
    }
    LinkBehind(&sym->field_80, &dup->field_80, sym);
}
