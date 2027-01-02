// Is a stack location in an interface set, directly or through a symbol it overlays.
#include "internal.h"

struct tagSYMLIST {
    tagSYMLIST *next;       // +0
    tagSYM *sym;            // +4
};

int __fastcall ItfIsMemberOfPas(tagSYM *sym, unsigned pas);
tagSYMLIST *__fastcall StkGetOverlayedSyms(tagSYM *sym);

// @ 0x100dcf70 forced 0,2,6,10,7,8,9,3,4,5,11,12,1
int __fastcall ItfStackLocIsMemberOfPas(tagSYM *sym, unsigned pas)
{
    if (ItfIsMemberOfPas(sym, pas))
        return 1;
    unsigned char kind = sym->kind;
    if (kind == 4 || kind == 5 || kind == 3 || kind == 6) {
        for (tagSYMLIST *o = StkGetOverlayedSyms(sym); o; o = o->next) {
            if (((unsigned char *)o->sym)[9] & 2) {
                if (ItfIsMemberOfPas(o->sym, pas))
                    return 1;
            }
        }
    }
    return 0;
}
