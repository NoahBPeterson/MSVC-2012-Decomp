// build: /Zc:wchar_t-
// Looking up and maintaining the global registers.
#include "color.h"
#include "context.h"

// Remove every global register from the list whose flags say it is a split.
// @ 0x101bae80 exact
tagSYM *__fastcall RemoveSplitGlobregs(tagSYM *list)
{
    tagSYM *cur = list;
    while (cur) {
        tagSYM *next = cur->nextList;
        if (cur->flags & 2) {
            if (list == cur) {
                list = next;
                if (list)
                    list->prevList = 0;
            } else {
                cur->prevList->nextList = next;
                if (next)
                    next->prevList = cur->prevList;
            }
        }
        cur = next;
    }
    return list;
}

// Find the global register with the given number (hashed into the TLS table).
// @ 0x101b7460 forced 0,1,2,3,4,5
tagSYM *__fastcall ColGetGlobreg(unsigned long reg)
{
    tagSYM *sym = tlsContext.globregs[reg & 0x3ff];
    while (sym) {
        if (sym->globalRegno == reg)
            return sym;
        sym = sym->classNext;
    }
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\color.c", 0x1b15);
}

// tagBV as this object's code walks into it: the layout of src/include/color.h (src/color/color.h only names it).
struct tagBV {
    int field_0;                      // 0x0
    unsigned char field_4;            // 0x4
    char filler_5[0x1b];              // 0x5..0x1f
    tagBV *field_20;                  // 0x20
};

// Put every global register that the bit vector names into the ordered list; the list as it was when the vector's
// first word is 0. After the first call SbvNext goes on with the vector it was given (it is passed 0).
// @ 0x101ba120 exact
tagSYM *__fastcall InsertNewGlobregs(tagBV *bv, tagSYM *list)
{
    if (bv->field_0 == 0)
        return list;
    unsigned long reg = SbvNext(bv);
    while (reg != (unsigned long)-1) {
        tagSYM *gr = ColGetGlobreg(reg);
        gr->flags |= 0x20;
        list = InsertInList(gr, list);
        reg = SbvNext(0);
    }
    return list;
}

// @ 0x101b6a50 exact
void __fastcall AddPref(tagSYM *sym, tagSYM *pref)
{
    if (!sym->phys) {
        tagPref *p = (tagPref *)sym->prefs;
        while (p && p->sym != pref)
            p = p->next;
        if (p) {
            p->count++;
        } else {
            tagPref *node = (tagPref *)getmem(8, 0xc);
            node->sym = pref;
            node->count = 1;
            node->next = (tagPref *)sym->prefs;
            sym->prefs = node;
        }
    }
}
