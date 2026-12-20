char *getmem(unsigned pool, unsigned size);

struct INTERVAL_LIST
{
    __int64 start;
    __int64 end;
    __int64 weight;
    INTERVAL_LIST *next;
};

// The owner keeps a free list of interval nodes at +0x68; field_XX until its type is known.
class btopt
{
    char field_00[0x68];
    INTERVAL_LIST *freeList;

    INTERVAL_LIST *addNewInterval(__int64 start, __int64 end, __int64 weight, INTERVAL_LIST *next);
};

// @ 0x10043240 layout
INTERVAL_LIST *btopt::addNewInterval(__int64 start, __int64 end, __int64 weight, INTERVAL_LIST *next)
{
    if (!freeList)
    {
        // Refill: one 4096-byte block cut into 32-byte nodes chained through next.
        freeList = (INTERVAL_LIST *)getmem(8, 0x1000);
        int off = 0;
        do
        {
            INTERVAL_LIST *n = (INTERVAL_LIST *)((char *)freeList + off);
            n->next = n + 1;
            off += sizeof(INTERVAL_LIST);
        } while (off < 0xfe0);
        ((INTERVAL_LIST *)((char *)freeList + 0xfe0))->next = 0;
    }
    INTERVAL_LIST *node = freeList;
    freeList = node->next;
    node->start = start;
    node->end = end;
    node->weight = weight;
    node->next = next;
    return node;
}
