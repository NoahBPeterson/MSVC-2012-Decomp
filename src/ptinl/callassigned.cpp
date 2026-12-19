// Returns whether a call tuple's result is assigned in the immediately following tuple.
class Tuple {
public:
    int pad_00;
    Tuple *next;        // 0x04
    int opcode;         // 0x08
    unsigned char kind; // 0x0c
    char pad_0d[0x17];
    void *sym;          // 0x24
    char pad_28[0x08];
    Tuple *srcs;        // 0x30
    Tuple *dst;         // 0x34
};

// @ 0x10181940 forced 0,5,6,1,2/3,4
int __fastcall PtInlTupCallAssignedInNextTuple(Tuple *call)
{
    Tuple *dst = call->dst;
    if (!dst)
        return 0;
    Tuple *next = call->next;
    if (!next || next->opcode != 0x510)
        return 0;
    Tuple *src = next->srcs;
    if (src->kind != 2)
        return 0;
    return dst->sym == src->sym;
}
