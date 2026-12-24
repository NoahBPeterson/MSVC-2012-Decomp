// Chooses the EH model of a function from its region tree.
#include "regions.h"

struct ThreadState {
    int field_0[2];
    char field_8[0xdccc - 8];
    tagFUNC *func;                                  // 0xdccc
    char field_dcd0[0x123f4 - 0xdcd0];
    int managed;                                    // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;

// @ 0x101147c0 forced 0,1,2,3,4,5,7,8,9,17,18,19,21,22,23,40,6,10,11,12,13,24,38,25,26,27,28,37,39,34,35,36,29,30,31,33,32,20/14,15,16
void __fastcall RgnMdDetermineEHType(tagFUNC *func, unsigned char asIs, int *pType, int *pState)
{
    if (!asIs && !(func->flags & 0x80000)) {
        // Is there a funclet? Walks the function and then its funclets, each made current in turn.
        int found = 0;
        RegionList *p = func->regions;
        tagFUNC *saved = tls_0.func;
        tagFUNC *current = func;
        do {
            tls_0.func = current;
            if (current != func) {
                found = 1;
                break;
            }
            int managed = tls_0.managed;
            do {
                if (current == func)
                    current = 0;
                else
                    p = p->next;
            } while (!managed && p && !(p->region->kind == 5 || p->region->kind == 6 || p->region->kind == 7 || p->region->kind == 8));
            current = p && !managed ? p->region->funclet : 0;
        } while (current);
        tls_0.func = saved;
        if (!found) {
            *pState = 0;
            *pType = 0;
            return;
        }
    }
    int type = 0;
    int state = 0;
    for (tagREGION *r = func->region; r && !state && !type; r = r->parent) {
        switch (r->kind) {
        case 2:
            state = 0;
            if (func->flags & 0xa00000)
                state = 1;
            type = (func->flags >> 26) & 1;
            break;
        case 3:
            if (r->handlerKind == 0 || r->handlerKind == 1)
                type = 1;
            else
                type = 0;
            state = r->handlerKind == 2;
            break;
        }
    }
    *pState = state;
    *pType = type;
}
