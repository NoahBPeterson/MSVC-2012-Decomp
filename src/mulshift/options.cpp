enum MulOp { MUL_NONE = 0 };
struct msnode {
    msnode *previous;
    __int64 value;
    unsigned cost;
    MulOp op;
    msnode *next;
};
extern const unsigned g_1001cb0c[14];
char *getmem(unsigned, unsigned);
msnode *MsFindSequence(__int64, unsigned);

// @ 0x1004dbe0 forced 0,1,2,3,5,10,11,6,7,8,9~,4; speed off
msnode *MsLookup(msnode **table, __int64 value)
{
    __int64 magnitude;
    if (value >= 0)
        magnitude = value;
    else
        magnitude = -value;
    unsigned bucket = (unsigned)(magnitude % 511);
    msnode *node = table[bucket];
    while (node && node->value != value)
        node = node->next;
    if (!node) {
        node = (msnode *)getmem(0, sizeof(msnode));
        node->previous = 0;
        node->value = value;
        node->cost = 500;
        node->next = table[bucket];
        table[bucket] = node;
    }
    return node;
}

// @ 0x10195da0 forced 0,4,1,2/3
void MsTryOption(__int64 value, msnode *node, MulOp op, __int64)
{
    unsigned cost = g_1001cb0c[op];
    int remaining = node->cost - cost;
    if (remaining > 0) {
        msnode *candidate = MsFindSequence(value, remaining);
        if (candidate->previous && candidate->cost < (unsigned)remaining) {
            node->previous = candidate;
            node->op = op;
            node->cost = candidate->cost + cost;
        }
    }
}
