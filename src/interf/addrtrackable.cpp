// Dropping locals that are not address-trackable from the PAS records (interf.obj).
#include "fleet/tuple_s062.h"
#include "context.h"

// A symbol: byte 9 holds flag bits, bit 4 is set on an address-trackable local.
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char byte_8;
    unsigned char flags;
};

struct PasSym {
    PasSym *next;
    tagSYM *sym;
};

struct PasRec {
    char pad_0[0x34];
    PasRec *next;
    PasSym *symbols;
};

// LAYOUT: the original places the inner loop blocks in profile order; the instructions are the same.
// @ 0x10051f40 forced 0,1,2,6,3,4,7,8,9,5
void __fastcall RemoveAddressTrackableLocals()
{
    for (PasRec *rec = ((PasRec *&)tlsContext.scopeSyms); rec; rec = rec->next) {
        PasSym *link = (PasSym *)&rec->symbols;
        while (link->next) {
            PasSym *cur = link->next;
            if (cur->sym->flags & 4)
                link = cur;
            else
                link->next = cur->next;
        }
    }
}
