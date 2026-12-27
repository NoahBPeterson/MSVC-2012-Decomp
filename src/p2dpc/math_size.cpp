// build: ltcg
class Tuple {
public:
    char pad[0x48];
    unsigned short op;
};

class DPCCodeEmitter {
protected:
    static unsigned GetMathOpPtrToSize(Tuple *);
};

struct OpcodeInfo {
    unsigned __int64 flags;
    char pad[0x10];
};
extern OpcodeInfo Intrin_attrs[];

__declspec(noinline) int sub_102349c0(unsigned short op)
{
    if (op == 0x97b)
        return 1;
    int result = 0;
    if ((Intrin_attrs[op].flags & 15) == 11)
        result = 1;
    return result;
}

__declspec(noinline) int sub_10234970(unsigned short op)
{
    return op == 0xa18 || op == 0xa00 || op == 0xa08;
}

// @ 0x102341a0 exact
unsigned DPCCodeEmitter::GetMathOpPtrToSize(Tuple *t)
{
    unsigned op = t->op;
    __assume(op <= 0xffff);
    if (sub_102349c0(op) && !sub_10234970(op))
        return 8;
    return 4;
}
