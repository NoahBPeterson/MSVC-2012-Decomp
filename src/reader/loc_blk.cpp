// build: ltcg
#include "tuple.h"
struct tagSYMBOL {
    char field_0[0x36];
    unsigned char flags;
    char field_37[9];
    unsigned char field_40;
};
struct tagSYMLIST { tagSYMLIST *next; tagSYMBOL *symbol; };
struct LocalBlock {
    int field_0;
    tagSYMLIST *symbols;
    LocalBlock *parent, *next;
};
struct tagBLOCK { char field_0[0x1c]; Tuple *first; };
struct Graph { tagBLOCK *entry; };
struct tagFUNC {
    int field_0[2];
    Graph *graph;
    char field_c[0x1c];
    LocalBlock *locals;
};
struct DpContext {
    char field_0[0x5c];
    unsigned long field_5c;             // bit 0x8000000 marks stub processing
};
extern "C" __declspec(thread) int tls_dd24;

// The body is in p2dpc/stubprocessing.cpp. It is here for what the link knew: the call leaves edx alone.
__declspec(noinline) int InDPStubProcessing()
{
    DpContext *ctx = (DpContext *)tls_dd24;
    if (ctx && (ctx->field_5c & 0x8000000))
        return 1;
    return 0;
}
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline unsigned char BlockFlag(Tuple *t)
{
    unsigned char flag = (unsigned char)t->field_24;
    _ReadWriteBarrier(); // Preserve the byte load and separate test.
    return flag;
}
void db_to_be_emitted(tagSYMLIST **, tagSYMBOL *);

// @ 0x10188320 forced 0,15,1,2,14,3,4,12,13,16,5,6/7,8,9,10,11; shrinkwrap off
void RdrSetLocBlk(tagFUNC *func)
{
    LocalBlock *current = 0;
    LocalBlock *cursor = func->locals->next;
    Tuple *t = func->graph->entry->first;
    for (; t; t = t->next) {
        switch (t->opcode) {
        case 0x598:
            if (!BlockFlag(t)) {
                cursor = cursor->next;
                t->field_2c = (int)cursor;
                cursor->parent = current;
                current = cursor;
            }
            break;
        case 0x599:
            if (!BlockFlag(t)) {
                t->field_2c = (int)current;
                current = current->parent;
            } else if (InDPStubProcessing()) {
                for (tagSYMLIST *p = (tagSYMLIST *)t->field_28; p; p = p->next) {
                    tagSYMBOL *s = p->symbol;
                    if (!(s->flags & 8) && (s->field_40 & 1))
                        db_to_be_emitted(&current->symbols, s);
                }
            }
        }
    }
}
