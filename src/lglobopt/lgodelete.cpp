// Deleting tuples from a function after global optimisation.
#include "context.h"
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[0x16];
    int field_24;
    static void Remove(Tuple *, int);
    static void RemoveBranch(Tuple *);
    static void RemoveSwitch(Tuple *);
    static void RemoveLabel(Tuple *);
};

struct DeleteList {
    char pad_0[0x20];
    Tuple *last;                               // +0x20
};
struct DeleteFirst {
    char pad_0[0x1c];
    Tuple *first;                              // +0x1c
};
struct DeleteBlock {
    DeleteFirst *firstBlock;                   // +0
    DeleteList *list;                          // +4
};
struct tagFUNC {
    char pad_0[8];
    DeleteBlock *block;                        // +8
};


void __fastcall PogoTupCondToUncondBranch(Tuple *t, int);

// @ 0x1007c520 forced 0,1,2,17,18,3,4,6,7,11,13,14,16,12,15/5,8,9,10; frame align pad; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void __fastcall LgoDelete(tagFUNC *func)
{
    DeleteBlock *b = func->block;
    Tuple *last = b->list->last;
    Tuple *t = b->firstBlock->first->next;
    if (t == last)
        return;
    while (t != last) {
        Tuple *next = t->next;
        if (*(unsigned char *)&t->field_24) {
            if (1u << t->kind & 0xa0000 || t->kind == 14)
                tlsContext.tls_ed08 = 1;
            unsigned char kind = t->kind;
            if (kind == 17) {
                if (tlsContext.profileMode)
                    PogoTupCondToUncondBranch(t, 0);
                Tuple::RemoveBranch(t);
            } else if (kind == 19) {
                Tuple::RemoveSwitch(t);
            } else if (kind != 26) {
                Tuple::Remove(t, 0);
            } else {
                Tuple::RemoveLabel(t);
            }
        }
        t = next;
    }
}
