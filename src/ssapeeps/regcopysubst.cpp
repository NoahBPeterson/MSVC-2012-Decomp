struct tagSYMBOL {
    char pad[0x20];
    unsigned number;                 // +0x20
};

// The register operand record.
struct tagSYM {
    char pad[8];
    unsigned char opcode;            // +8
    char pad2[3];
    tagSYMBOL *sym;                  // +0xc
};

class Tuple {
public:
    void *vtable;                    // 0x00
    Tuple *next;                     // 0x04
    unsigned opcode;                 // 0x08
    unsigned char kind;              // 0x0c
    char pad[0x1b];
    tagSYM *reg;                     // 0x28
    char pad2[4];
    Tuple *src;                      // 0x30
    Tuple *dst;                      // 0x34
};

int __fastcall PpSsaMdSubstWorthIt(Tuple *t, Tuple *other);

// How cheap a register is to encode: 1 for the first ones, 2 for the extended ones.
static __forceinline unsigned reg_class(tagSYM *r)
{
    unsigned n = r->sym->number;
    if (n >= 5) {
        if (n <= 0x10)
            return 2;
        if (n > 0x77) {
            if (n <= 0x7f)
                return 2;
            if (n >= 0x98 && n <= 0x9f)
                return 2;
        }
    }
    return 1;
}

// @ 0x100755c0 forced 0,1,2,3,4,5,6,7,8,9,10,13,15,16,17,22,27,28,30,18,21,11,12,23,24,25,26,14,19,29/20~; reg _dst$1 ecx; reg _reg$1 eax; reg k1 ecx
int __fastcall PpSsaMdRegCopySubstWorthIt(Tuple *t, Tuple *old, Tuple *with)
{
    tagSYM *to, *from;
    if (with->kind == 1 && (to = with->reg) != 0 && to->opcode == 1 && old->kind == 1 && (from = old->reg) != 0 &&
        from->opcode == 1 && to != from) {
        Tuple *dst = t->dst;
        if (dst && dst->kind == 1) {
            tagSYM *reg = dst->reg;
            if (reg && to == reg && reg->opcode == 1)
                return 1;
        }
        if (!PpSsaMdSubstWorthIt(t, old))
            return 0;
        unsigned was = reg_class(from);
        return was >= reg_class(to);
    }
    return 1;
}
