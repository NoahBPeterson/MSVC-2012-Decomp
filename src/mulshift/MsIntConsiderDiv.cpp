// build: ltcg
// mulshift.obj: whether a divide by a constant is worth rewriting as a multiply.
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
static __forceinline int IsNeg32(__int64 v)
{
    return (v & 0xffffffff80000000i64) == 0xffffffff80000000i64;
}

// @ 0x101a63b0 open 69% frame: the original keeps a 64-bit local (low word spilled to [ebp-8], ebp frame), reloads the constant at each test and keeps the sign mask in a register; ours loads both words into esi/edi
int __fastcall MsIntConsiderDiv(Tuple *t)
{
    unsigned base = (t->type.bits >> 12) & 0x1f;
    if ((1 << base) & 0x1e) {
        Tuple *s = t->src;
        if (s->next->kind == 7 && s->kind != 7) {
            Tuple *c = s->next;
            __int64 v = c->value;
            if (IsU32(v))
                return 1;
            if (base == 1 && IsNeg32(v))
                return 1;
        }
    }
    return 0;
}
