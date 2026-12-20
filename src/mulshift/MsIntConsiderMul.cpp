// build: ltcg
// mulshift.obj: whether a multiply by a constant is worth rewriting as shifts and adds.
// Local view of the tuple: only what this function reads.
class TupleType {
public:
    unsigned bits;                  // bits 12..16: the base type
};

class Tuple {
public:
    char field_0[4];
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    char field_d[3];
    TupleType type;                 // 0x10
    char field_14[0x28 - 0x14];
    union {
        __int64 value;              // 0x28: the constant's value
        struct {
            unsigned low;
            int high;
        };
    };
    Tuple *src;                     // 0x30
};

// The constant fits an unsigned 32-bit word.
static __forceinline int IsU32(unsigned __int64 v)
{
    return (v >> 32) == 0;
}

// The constant is a negative 32-bit number sign-extended.
static __forceinline int IsNeg32(Tuple *c)
{
    unsigned mask = 0x80000000;
    return (c->low & mask) == mask && c->high == -1;
}

static __forceinline int IsPow2(Tuple *c)
{
    return (c->value & (c->value - 1)) == 0;
}

// @ 0x1004d9e0 open 63% frame: the original keeps a 64-bit local (low word stored at [ebp-8], frame pointer), reloads the constant at every test and has the sign-bit mask in a register; ours keeps esi/edi and tests with test/jns
int __fastcall MsIntConsiderMul(Tuple *t)
{
    unsigned base = (t->type.bits >> 12) & 0x1f;
    if ((1 << base) & 0x1e) {
        Tuple *s = t->src;
        if (s->next->kind == 7) {
            if (IsU32(s->next->value))
                return 1;
            if (base == 1 && IsNeg32(s->next))
                return 1;
            if (IsPow2(s->next))
                return 1;
        }
    }
    return 0;
}
