struct tagWPATYPE {
    char field_0[0x10];
    union {
        unsigned int info; // bits 0-11 size, bits 12-16 kind
        unsigned short low;
    };
};
class Tuple {
public:
    char field_0[0x30];
    tagWPATYPE *from;
    tagWPATYPE *to;
};

static inline unsigned short WpaTypeSize(tagWPATYPE *type)
{
    return type->low & 0xfff;
}

static inline unsigned int WpaTypeKind(tagWPATYPE *type)
{
    return (type->info >> 12) & 0x1f;
}

// @ 0x1012dec0 open 94% regalloc: original keeps both info dwords spilled and sizes in 16-bit regs; ours rematerializes the loads
int WpaRangeCanSkipConvert(Tuple *t)
{
    tagWPATYPE *to = t->to;
    tagWPATYPE *from = t->from;
    unsigned int toInfo = to->info;
    unsigned int fromInfo = from->info;
    if (WpaTypeSize(to) >= WpaTypeSize(from)) {
        unsigned int toKind = (toInfo >> 12) & 0x1f;
        unsigned int fromKind = (fromInfo >> 12) & 0x1f;
        if (!((toKind == 5) ^ (fromKind == 5))) {
            if (((1 << toKind) & 0x1e) && ((1 << fromKind) & 0x1e)) {
                if (WpaTypeSize(to) == WpaTypeSize(from))
                    return toInfo == fromInfo;
            }
            return 1;
        }
    }
    return 0;
}
