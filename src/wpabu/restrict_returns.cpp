#include "symbol.h"
#include "flowblocks.h"
class BottomUpInformation {
public:
    bool get_ipIsRestrict();
    void set_ipIsRestrict(bool);
};
struct tagCALLGRAPHNODE {
    char field_0[0x50];
    BottomUpInformation info;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[6];
    unsigned field_3b; // bits 0 to 4: the type; bit 15: the symbol has a call graph entry
    char field_3f[0x19];
    tagCALLGRAPHNODE *entry;
};
#pragma pack(pop)
bool WpaReturnIsRestrict(Tuple *);

// @ 0x101035a0 forced shrinkwrap off
void WpaBUTryMakeFuncRestrict(tagFUNC *func)
{
    tagSYMBOL *sym = func->symbol;
    if (sym->flags & 0x4000000)
        return;
    if (sym->kind == 4) {
        // The entry bit is read as a value: the assume keeps `and eax, 1` before the branch, and the frame the
        // original has (as in OptLiftSrc).
        unsigned hasEntry = (sym->field_3b >> 15) & 1;
        __assume(hasEntry <= 1);
        if (hasEntry) {
            // Holding the node in a local before this call keeps `lea ecx, [ecx + 0x50]` instead of `add ecx, 0x50`.
            tagCALLGRAPHNODE *entry = sym->entry;
            if (entry->info.get_ipIsRestrict())
                return;
        }
    }
    unsigned type = sym->field_3b & 0x1f;
    if (type != 3 && type != 4 && type != 12)
        return;
    bool found = false;
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) && t->kind == 15 && t->src) {
            found = true;
            if (!WpaReturnIsRestrict(t))
                return;
        }
    }
    if (found)
        sym->entry->info.set_ipIsRestrict(true);
}

inline int hasSymbol(Tuple *t)
{
    return (1u << t->kind) & 6;
}
