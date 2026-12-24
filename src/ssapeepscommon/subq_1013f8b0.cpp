// CleanSSA's equivalence sets and definitions, as in cleanssa.cpp.
class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

struct tagSYM {
    char field_0[0xc];
    tagSYM *parent;
    char field_10[0x14];
    int size;
    int offset;
    __forceinline int end() const { return (int)((unsigned)offset + size); }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[0x10];
    tagSYM *sym;
    __int64 value;

    static __int64 FixIval(__int64, TupleType);
};

// The original reads these tables again at every use, also inside the loops, which `volatile` gives.
struct ThreadState {
    char field_0[0x11cd0];
    Tuple **volatile operands;
    char field_11cd4[0x123e4 - 0x11cd4];
    Tuple **volatile members;
    unsigned *volatile sets;
    unsigned *parents;
};

extern __declspec(thread) ThreadState tls_0;
extern const TupleType g_103fa2d4;

static __forceinline unsigned ParentOf(unsigned set)
{
    volatile unsigned *parents = tls_0.parents;
    return parents[set];
}

// Start at the original set so proofs in child sets count.
// @ 0x1013f8b0 open 88% layout: compiled for size, not /O2. With `counts entry=1000 fill`, weights that make the parent walks and the symbol loop cold, `bi@61.0=0:0:0` (the member walk is not rotated) and `speed off`, 94% of the instructions agree and the symbol loop is the original's. Left: the cold parent walks keep the table in ecx, where ours reads tls_0.parents again (a table local makes c2 share the element's address with lea instead, and without volatile the element is loaded once); `value` is saved before the first compare instead of being read twice; the frame slots follow. Tried: accessors with __assume on the table, the index or the element, table locals, each cse site off
int __fastcall CleanSsaProveDef1EqLeaf(unsigned set, unsigned width, unsigned def, Tuple *leaf)
{
    unsigned root = set;
    while (ParentOf(root))
        root = ParentOf(root);
    unsigned other = tls_0.sets[def];
    if (!root || !other)
        return 0;
    while (ParentOf(other))
        other = ParentOf(other);
    if (root != other)
        return 0;
    if ((tls_0.operands[def]->type.bits & 0x1f000) == 0x5000) {
        if ((leaf->type.bits & 0x1f000) != 0x5000)
            return 0;
    } else if ((leaf->type.bits & 0x1f000) == 0x5000) {
        return 0;
    }

    if (leaf->kind == 7) {
        for (; set; set = ParentOf(set)) {
            Tuple **members = tls_0.members;
            Tuple *member = members[set];
            while (member && member->kind != 7)
                member = member->next;
            if (!member)
                continue;
            __int64 value = leaf->value;
            if (member->value == leaf->value &&
                tls_0.operands[def]->type.Size() >= width && member->type.Size() >= width)
                return 1;
            if (width == 8 && member->value == value &&
                member->type.Size() >= 4 && tls_0.operands[def]->type.Size() >= 4)
                return Tuple::FixIval(leaf->value, g_103fa2d4) == leaf->value;
        }
    } else {
        for (; set; set = ParentOf(set)) {
            Tuple **members = tls_0.members;
            for (Tuple *member = members[set]; member; member = member->next) {
                if (member->kind != 2)
                    continue;
                tagSYM *a = member->sym;
                tagSYM *b = leaf->sym;
                if (a->parent == b->parent && a->offset <= b->offset &&
                    a->end() >= b->end() && a->offset == b->offset)
                    return 1;
            }
        }
    }
    return 0;
}
