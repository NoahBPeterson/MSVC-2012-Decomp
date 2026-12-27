#include "context.h"
struct tagBLOCK;
struct tagNATURALLOOP;
struct tagBLOCKSTACK {
    tagBLOCK *block;
    tagBLOCKSTACK *next;
};
char *getmem(unsigned, unsigned);
int LpBlockInLoop(tagNATURALLOOP *, tagBLOCK *);
void LpAddBlockToBlockListHead(tagNATURALLOOP *, tagBLOCK *);

// @ 0x10187f80 forced 0,1,3,2
tagBLOCKSTACK *LpGetBlockStackElement()
{
    tagBLOCKSTACK *entry = tlsContext.tls_ed58;
    if (entry) {
        entry->block = 0;
        // The original clears the link before reading it back through TLS.
        entry->next = 0;
        tlsContext.tls_ed58 = tlsContext.tls_ed58->next;
    } else {
        entry = (tagBLOCKSTACK *)getmem(8, sizeof(tagBLOCKSTACK));
    }
    return entry;
}

// @ 0x10187e60 forced reg old edx; reg block esi; reg stack edi; frame align pad
void LpPushOntoBlockStack(tagBLOCKSTACK **stack, tagBLOCK *block)
{
    tagBLOCKSTACK *entry = LpGetBlockStackElement();
    tagBLOCKSTACK *old = *stack;
    *stack = entry;
    entry->block = block;
    entry->next = old;
}

// @ 0x10188100 forced frame align pad
void LpInsertBlockInLoop(tagNATURALLOOP *loop, tagBLOCKSTACK **stack, tagBLOCK *block)
{
    if (!LpBlockInLoop(loop, block)) {
        LpAddBlockToBlockListHead(loop, block);
        LpPushOntoBlockStack(stack, block);
    }
}
