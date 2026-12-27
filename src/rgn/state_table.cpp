#include "tuple.h"
#include "context.h"
struct tagREGIONLIST {
    tagREGION *region;
    tagREGIONLIST *next;
};
struct StateEntry {
    int state;
    tagREGION *region;
};
struct tagREGION {
    int id, kind;
    Tuple *start;
    tagREGIONLIST *children;
    tagREGION *parent;
    char field_14[0xc];
    union { tagFUNC *func; void *info; };
    int field_24;
    int count;
    StateEntry *entries;
};
struct tagFUNC {
    char field_0[0x2c];
    tagREGION *root;
    tagREGIONLIST *regions;
    char field_34[0xb0];
    unsigned flags;
};
struct Handler {
    char field_0[0x28];
    Tuple *label;
};
struct _eh_info {
    char field_0[0x10];
    union { unsigned flags; unsigned char kind; };
    int field_14, state;
    Handler *handler;
    void *info;
};
_eh_info *get_ehinfo(int);
char *getmem(unsigned, unsigned);

// @ 0x10182ac0 forced 0,1,2,3,8,10,11,12,13,14,15,16,17,18,4,6,7,5/9; shrinkwrap off
void RgnBuildStateTable(tagFUNC *func)
{
    tagREGION *root = func->root;
    if (func->flags & 0x80000)
        return;
    root->entries = (StateEntry *)getmem(0, tlsContext.nextState * sizeof(StateEntry));
    root->count = tlsContext.nextState;
    for (int i = 0; i < tlsContext.nextState; ++i) {
        _eh_info *eh = get_ehinfo(i);
        root->entries[i].state = eh->state;
        if (eh->flags & 0x400)
            continue;
        if (eh->kind == 6) {
            root->entries[i].region = eh->handler ? eh->handler->label->region : 0;
        } else {
            tagREGION *outer = root;
            while (outer->kind != 2)
                outer = outer->parent;
            for (tagREGIONLIST *p = outer->func->regions; p; p = p->next) {
                tagREGION *r = p->region;
                if (r->kind == 7 && r->info == eh->info) {
                    root->entries[i].region = r;
                    break;
                }
            }
        }
    }
}
