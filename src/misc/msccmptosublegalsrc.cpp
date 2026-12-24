// misc.obj: may a compare be turned into a subtract? Every source must be a constant that fits or a widened value.
class Tuple;

// What a register or symbol operand names.
struct tagSYM {
    char field_0[8];
    unsigned char cls;                              // 0x08
    unsigned char flags;                            // 0x09
    char field_a[2];
    tagSYM *base;                                   // 0x0c
    char field_10[8];
    Tuple *def;                                     // 0x18, the one instruction that defines it
    char field_1c[8];
    int id;                                         // 0x24
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    unsigned type;                                  // 0x10: the size in bits 0..11, the base type in bits 12..16
    int field_14;
    Tuple *prev;                                    // 0x18
    char field_1c[8];
    tagSYM *sym;                                    // 0x24
    __int64 value;                                  // 0x28, of a constant
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
};

enum { KIND_REG = 1, KIND_SYM = 2, KIND_INTCONST = 7, KIND_INSTR = 0xc, KIND_PRAGMA = 0x16, KIND_BLOCK = 0x19 };
enum { OP_ASSIGN = 0x510, OP_WIDEN = 0x514, OP_598 = 0x598 };
enum { BASE_SIGNED = 1 };

#define IS_VAR(t) ((1 << (t)->kind) & ((1 << KIND_REG) | (1 << KIND_SYM)))
#define SIZE_OF(t) (*(unsigned short *)&(t)->type & 0xfff)
#define BASE_OF(t) (((t)->type >> 12) & 0x1f)

// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}

// @ 0x101d5750 forced 0,1,2,3,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,50,51,52,25,26,27,28,29,30,31,32,34,35,36,37,38,39,40,41,33,53,42,43,44,45,46,4,5,6,7,8,47,48,49,54,55; cse L7#5 off; cse L67#5 off; cse L81#4 off; reg _base$1 ebx; reg _value$2 edi; reg _high$1 ecx; reg _value$1 eax; reg t451 eax; order 6 4 < 3
int __fastcall MscCmpToSubLegalSrc(Tuple *t, unsigned char, Tuple *before)
{
    Tuple *leaf;
    Tuple *def;
    for (Tuple *src = t->src; src; src = src->next) {
        leaf = src;
        if (In(leaf->kind, (1 << KIND_REG) | (1 << KIND_SYM)) && leaf->sym->def) {
            def = leaf->sym->def;
            if (def->opcode != OP_WIDEN)
                return 0;
            if (BASE_OF(def) != BASE_OF(def->src))
                return 0;
            if (SIZE_OF(def) <= SIZE_OF(def->src))
                return 0;
            continue;
        }
        if (src->kind == KIND_INTCONST) {
            __int64 value = src->value;
            int size = SIZE_OF(t);
            int base = BASE_OF(src);
            __int64 low;
            if (base == BASE_SIGNED)
                low = (__int64)1 << (size * 8 - 2);
            else
                low = 0;
            __int64 high = (__int64)1 << (size * 8 - 2);
            if (base != BASE_SIGNED)
                high <<= 1;
            high--;
            if (value > high)
                return 0;
            if (value < 0 && -value > low)
                return 0;
            continue;
        }
        if (src->kind != KIND_SYM)
            return 0;
        tagSYM *sym = src->sym;
        if (sym->cls != 3 && sym->cls != 4 && sym->cls != 5 && sym->cls != 6)
            return 0;
        if (sym->flags & 2)
            return 0;
        if (sym->id != sym->base->id)
            return 0;
        Tuple *p;
        Tuple *d;
        for (p = before; ; p = p->prev) {
            if (!p)
                return 0;
            if (p->kind == KIND_PRAGMA && p->opcode == OP_598)
                return 0;
            if (p->kind == KIND_BLOCK)
                return 0;
            if (p->kind != KIND_INSTR)
                return 0;
            d = p->dst;
            if (d && IS_VAR(d) && d->sym == sym)
                break;
        }
        leaf = p->dst;
        if (!((1 << BASE_OF(leaf)) & 0x1e))
            return 0;
        if (SIZE_OF(leaf) > 8)
            return 0;
        if (p->opcode == OP_ASSIGN) {
            leaf = p->src;
            if (IS_VAR(leaf) && leaf->sym->def) {
                def = leaf->sym->def;
                if (def->opcode != OP_WIDEN)
                    return 0;
                if (BASE_OF(def) != BASE_OF(def->src))
                    return 0;
                if (SIZE_OF(def) <= SIZE_OF(def->src))
                    return 0;
                continue;
            }
        }
        if (p->opcode != OP_WIDEN)
            return 0;
        if (BASE_OF(p->src) != BASE_OF(p))
            return 0;
        if (SIZE_OF(p) <= SIZE_OF(p->src))
            return 0;
    }
    return 1;
}
