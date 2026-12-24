// Is a register live in one of the spill ranges that cover a tup?
struct tagSYM {
    char field_0[0xc];
    int field_c;                                    // 0xc: the value's type
    char field_10[0x14];
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
};

struct SpillRangeNode {
    SpillRangeNode *next;                           // 0x0
    tagSYM *sym;                                    // 0x4
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc, inclusive
};

extern __declspec(thread) SpillRangeNode *tls_f660;
extern __declspec(thread) SpillRangeNode *tls_f664;

// Add in unsigned arithmetic so the 32-bit endpoint wraps before the signed comparison.
static __forceinline int rangeEnd(const tagSYM *sym)
{
    return int(unsigned(sym->field_24) + sym->field_28);
}

static __forceinline int inRange(SpillRangeNode *node, tagSYM *sym, unsigned pos)
{
    int type = sym->field_c;
    for (; node; node = node->next) {
        tagSYM *other = node->sym;
        if (other->field_c != type)
            continue;
        if (sym != other && (sym->field_28 >= rangeEnd(other) ||
                             other->field_28 >= rangeEnd(sym)))
            continue;
        if (node->start <= pos && node->end >= pos)
            return 1;
    }
    return 0;
}

// @ 0x100c8a30 forced 0,10,19,20,11/1,2,3,4,5,6,7,8,9,12,13,14,15,16,17,18
int NColInSpillRange(tagSYM *sym, unsigned pos)
{
    if (inRange(tls_f660, sym, pos))
        return 1;
    return inRange(tls_f664, sym, pos);
}
