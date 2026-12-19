struct tagBLOCK;
struct tagNATURALLOOP;
struct tagBLOCKSTACK {
    tagBLOCK *block;
    tagBLOCKSTACK *next;
};
extern __declspec(thread) tagBLOCKSTACK *tls_ed58;
char *getmem(unsigned, unsigned);
int LpBlockInLoop(tagNATURALLOOP *, tagBLOCK *);
void LpAddBlockToBlockListHead(tagNATURALLOOP *, tagBLOCK *);

// @ 0x10187f80 forced 0,1,3,2
tagBLOCKSTACK *LpGetBlockStackElement()
{
    tagBLOCKSTACK *entry = tls_ed58;
    if (entry) {
        entry->block = 0;
        // The original clears the link before reading it back through TLS.
        entry->next = 0;
        tls_ed58 = tls_ed58->next;
    } else {
        entry = (tagBLOCKSTACK *)getmem(8, sizeof(tagBLOCKSTACK));
    }
    return entry;
}

// @ 0x10187e60 open 100% regalloc: old head in esi instead of edx, saving ebx instead of reserving a stack word
void LpPushOntoBlockStack(tagBLOCKSTACK **stack, tagBLOCK *block)
{
    tagBLOCKSTACK *entry = LpGetBlockStackElement();
    tagBLOCKSTACK *old = *stack;
    *stack = entry;
    entry->block = block;
    entry->next = old;
}

// @ 0x10188100 open 90% frame: only the push ecx and pop ecx around the body are missing
void LpInsertBlockInLoop(tagNATURALLOOP *loop, tagBLOCKSTACK **stack, tagBLOCK *block)
{
    if (!LpBlockInLoop(loop, block)) {
        LpAddBlockToBlockListHead(loop, block);
        LpPushOntoBlockStack(stack, block);
    }
}
