// build: /O2
// CleanSSA's equivalence sets and definitions, as in cleanssa.cpp.
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

struct tagSYM {
    char field_0[0xc];
    tagSYM *parent;
    char field_10[0x14];
    int size;
    int offset;
    int end() const { return (int)((unsigned)offset + size); }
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

struct ThreadState {
    char field_0[0x11cd0];
    Tuple **volatile operands;
    char field_11cd4[0x123e4 - 0x11cd4];
    Tuple **members;
    unsigned *sets;
    unsigned *parents;
};

extern __declspec(thread) ThreadState tls_0;
extern const TupleType g_103fa2d4;

static __forceinline unsigned baseSet(unsigned set)
{
    unsigned *parents = tls_0.parents;
    if (parents[set]) {
        do {
            set = parents[set];
        } while (parents[set]);
    }
    return set;
}

static __forceinline __int64 intValue(Tuple *leaf)
{
    __int64 value = leaf->value;
    __assume(leaf != 0);
    return value;
}

// Start at the original set so proofs in child sets count.
// @ 0x1013f8b0 open 75% layout: the parent walks and the symbol range test occupy cold blocks
int __fastcall CleanSsaProveDef1EqLeaf(unsigned set, unsigned width, unsigned def, Tuple *leaf)
{
    unsigned root = baseSet(set);
    unsigned other = tls_0.sets[def];
    if (!root || !other || root != baseSet(other))
        return 0;
    if ((tls_0.operands[def]->type.bits & 0x1f000) == 0x5000) {
        if ((leaf->type.bits & 0x1f000) != 0x5000)
            return 0;
    } else if ((leaf->type.bits & 0x1f000) == 0x5000) {
        return 0;
    }

    if (leaf->kind == 7) {
        for (; set; set = tls_0.parents[set]) {
            Tuple *member = tls_0.members[set];
            while (member && member->kind != 7)
                member = member->next;
            if (!member)
                continue;
            if (member->value == intValue(leaf) &&
                tls_0.operands[def]->type.Size() >= width && member->type.Size() >= width)
                return 1;
            if (width == 8 && member->value == intValue(leaf) &&
                member->type.Size() >= 4 && tls_0.operands[def]->type.Size() >= 4)
                return Tuple::FixIval(leaf->value, g_103fa2d4) == leaf->value;
        }
    } else {
        for (; set; set = tls_0.parents[set]) {
            for (Tuple *member = tls_0.members[set]; member; member = member->next) {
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
