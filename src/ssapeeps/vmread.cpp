extern const unsigned long RegAttrib[];

struct tagSYM {
    char pad[8];
    unsigned char kind;              // +8
    char pad2[0x17];
    unsigned number;                 // +0x20
};

class Tuple;
struct SsaUse {
    void *sym;                       // +0
    Tuple *use;                      // +4
};
struct SsaDefUses {
    unsigned count;                  // +0
    unsigned capacity;               // +4
    SsaUse *list;                    // +8
};
struct ThreadState {
    char field_0[0x114cc];
    SsaDefUses *uses;                // by SSA definition number
};
extern __declspec(thread) ThreadState tls_0;

class Tuple {
public:
    void *vtable;                    // 0x00
    Tuple *next;                     // 0x04
    unsigned opcode;                 // 0x08
    unsigned char kind;              // 0x0c
    char pad[3];
    unsigned short type;             // 0x10
    unsigned short field_12;
    unsigned field_14;               // 0x14: the SSA definition number above two flag bits
    Tuple *ud_link;                  // 0x18
    char pad2[0xc];
    tagSYM *reg;                     // 0x28
    char pad3[4];
    Tuple *src;                      // 0x30
    Tuple *dst;                      // 0x34

    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *dst);
    static void Remove(Tuple *t, int flags);
};

void SsaRemoveAllUses(Tuple *t);
void SsaAddAllUses(Tuple *t);
void PpSsaTupReplaceDst(Tuple *t, Tuple *dst);

// Two returns keep the masks as values (docs/codegen.md, a kind test).
static __forceinline int LeafKind(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The `__assume`, true because t was just read, makes the compiler shift again.
static __forceinline int MemRefKind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// A destination that an SSA peephole may rewrite: a leaf or memory reference, not a register the allocator must keep,
// and with a definition link.
static __forceinline bool CanRewriteDst(Tuple *dst)
{
    if (!LeafKind(dst) && !MemRefKind(dst))
        return false;
    if (dst->kind == 1 && dst->reg && dst->reg->kind == 1 && (RegAttrib[dst->reg->number] & 4))
        return false;
    if (!dst->ud_link)
        return false;
    return true;
}

// Rewrite a vmread of a register into a plain move when its single use allows it.
// @ 0x10220d60 open 95% regalloc: with the block order 0..3,5..25,4,26, frame align pad, conv Remove dead=1 and reg t411 ecx only the address of the use count differs, [def*12 + table] in the original, [table + def*12] here
int PpSsaVmread(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    if (!((dst->kind == 1 && dst->reg && dst->reg->kind == 1) || dst->kind == 2))
        return 0;
    if (!CanRewriteDst(dst))
        return 0;
    unsigned def = dst->field_14 >> 2;
    if (tls_0.uses[def].count != 1)
        return 0;
    Tuple *use = tls_0.uses[def].list->use;
    if (use->opcode != 0x13b)
        return 0;
    if ((use->type ^ dst->type) & 0xfff)
        return 0;
    if (use != t->next)
        return 0;
    SsaRemoveAllUses(t);
    SsaRemoveAllUses(use);
    Tuple *useDst = use->dst;
    if (CanRewriteDst(useDst))
        PpSsaTupReplaceDst(t, useDst);
    else {
        Tuple::ReplaceDst(t, t->dst, useDst);
        Tuple::Remove(use, 0);
    }
    SsaAddAllUses(t);
    *out = t;
    return 1;
}
