// Changing the type of an operand, and checking the types along the uses of a symbol, from the loop optimiser.
// The offsets, opcodes and callees are read off the disassembly of 17.00.61030.
struct tagBV;
struct tagSYM;

class TupleType {
public:
    unsigned bits;                  // bits 12..16: the base type
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;                // +8
    unsigned char kind;             // +0xc
    TupleType type;                 // +0x10
    char pad_14[0x10];
    tagSYM *sym;                    // +0x24
    char pad_28[8];
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
};

void SbvSetBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);

// One use of a symbol.
struct SymUse {
    SymUse *next;
    Tuple *instr;
};
struct tagSYM {
    TupleType type;                 // +0
    char pad_4[0x1c];
    unsigned long key;              // +0x20
    char pad_24[0x16];
    unsigned short flags;           // +0x3a: bit 0 region constant, bit 1 induction variable
    char pad_3c[0x24];
    SymUse *uses;                   // +0x60
};
// Read again at every use, as the original does.
static __forceinline tagSYM *SymOf(Tuple *t) { return *(tagSYM *volatile *)&t->sym; }

int LoptAddToArrayIfNotThere(tagSYM *sym, tagSYM **array, int *count, int size);

// Sets of symbol keys the loop optimiser keeps.
extern __declspec(thread) tagBV *tls_dd94;
extern __declspec(thread) tagBV *tls_de14;
extern __declspec(thread) tagBV *tls_de18;
extern __declspec(thread) tagBV *tls_de1c;
extern __declspec(thread) tagBV *tls_de20;
extern __declspec(thread) tagBV *tls_de28;
extern __declspec(thread) tagBV *tls_de2c;

// @ 0x10160e20 forced 0,1,2,5,8,9,25,6,7,3,4,10,12,14,16,18,20,22,23/11,13,15,17,19,21,24; reg t330 edi; reg now esi; reg newKey esi; reg set edi
void LoptChangeLeafType(Tuple *t, TupleType type)
{
    tagSYM *sym = 0;
    int isConstant = 0, isInduction = 0;
    if ((1 << t->kind) & 6) {
        sym = t->sym;
        unsigned bits = sym->flags;
        isConstant = bits & 1;
        isInduction = (bits >> 1) & 1;
    }
    Tuple::ChangeLeafType(t, type);
    if (isInduction && ((1 << t->kind) & 6))
        t->sym->flags |= 2;
    if (isConstant && ((1 << t->kind) & 6))
        t->sym = sym;
    if (sym) {
        tagSYM *now = t->sym;
        if (sym != now) {
            unsigned long oldKey = sym->key, newKey = now->key;
            if (SbvTestBit(tls_dd94, oldKey)) SbvSetBit(tls_dd94, newKey);
            if (SbvTestBit(tls_de14, oldKey)) SbvSetBit(tls_de14, newKey);
            if (SbvTestBit(tls_de28, oldKey)) SbvSetBit(tls_de28, newKey);
            if (SbvTestBit(tls_de1c, oldKey)) SbvSetBit(tls_de1c, newKey);
            if (SbvTestBit(tls_de20, oldKey)) SbvSetBit(tls_de20, newKey);
            if (SbvTestBit(tls_de18, oldKey)) SbvSetBit(tls_de18, newKey);
            tagBV *set = tls_de2c;
            if (set && SbvTestBit(set, oldKey)) SbvSetBit(set, newKey);
        }
    }
}

// @ 0x1019ca10 open 94% regalloc: with the unread last argument dropped (conv dead=3), speed off, counts entry=1000 bi@17.0=0:0:0 L15#1=100/1 L34#1=1/100 L34#2=1/100 fill, and t esi, sym edx, count eax, i ecx, t370 eax forced, only the last case differs: there the original keeps 0x1000 in edx, over sym, and reloads sym at the loop's end
int LoptConsistentTypes(Tuple *t)
{
    tagSYM *syms[16];
    syms[0] = t->sym;
    int count = 1;
    for (int i = 0; i < count; i++) {
        tagSYM *sym = syms[i];
        for (SymUse *use = sym->uses; use; use = use->next) {
            Tuple *instr = use->instr;
            switch (instr->opcode) {
            case 0x510:
            case 0x516:
            case 0x52c:
            case 0x52d:
            case 0x52e:
                if (instr->dst->kind != 2)
                    break;
                for (Tuple *src = instr->src; src; src = src->next) {
                    unsigned base = src->type.BaseType();
                    if ((base == 1) != (instr->dst->type.BaseType() == 1))
                        return 0;
                    if (src->kind == 2) {
                        if ((SymOf(src)->type.BaseType() == 1) != (base == 1))
                            return 0;
                        if (sym != SymOf(src) && !LoptAddToArrayIfNotThere(src->sym, syms, &count, 16))
                            return 0;
                    }
                }
                if (instr->opcode != 0x52e && sym != instr->dst->sym
                    && !LoptAddToArrayIfNotThere(instr->dst->sym, syms, &count, 16))
                    return 0;
                break;
            case 0x514:
                if (instr->src->kind == 2 && sym == instr->src->sym
                    && (t->type.BaseType() == 1) != (instr->src->type.BaseType() == 1))
                    return 0;
                break;
            }
        }
    }
    return 1;
}
