// Records a symbol in the RTC uninitialized-variable check list.
#include "context.h"
struct tagSYM {
    char pad_00[0x20];
    unsigned int size;     // 0x20
};

struct RtcUninitNode {
    tagSYM *sym;           // 0x00
    unsigned int id;       // 0x04
    RtcUninitNode *next;   // 0x08
};

char *__fastcall getmem(unsigned int pool, unsigned int size);

// @ 0x100faa60 forced shrinkwrap off
void __fastcall RtcUninitAddSym(tagSYM *sym)
{
    RtcUninitNode *node = (RtcUninitNode *)getmem(0, 0xc);
    node->sym = sym;
    node->next = tlsContext.tls_e0b4;
    node->id = tlsContext.tls_e0b8++;
    tlsContext.tls_e0b4 = node;
    if (tlsContext.tls_e0bc < sym->size)
        tlsContext.tls_e0bc = sym->size;
}
