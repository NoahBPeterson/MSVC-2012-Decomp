// LurIsWideningComparison (lur.obj): whether a comparison of 4-byte integers is one whose sources were made as wide as
// an induction variable (LurWidenComparison): the type's base is 1 and its size 4, and every source but a constant is a
// register or symbol leaf whose definition is known, stands for a symbol of the kind at bit 12 and is not marked at
// +0x14 as 1; the induction variable of such a definition must be in the hash or not belong to the loop, and at least
// one source's symbol has bit 1 at +0xa.
struct tagBLOCK;
struct tagSYM;
enum SR_Action { SR_None = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
};

struct SsaRegister {
    unsigned char pad_0[8];
    unsigned char kind;             // 0x08
    unsigned char pad_9[0x20 - 9];
    unsigned number;                // 0x20: its attribute in RegAttrib
};

struct tagSYM {
    unsigned field_0;               // 0x00: bits 12 to 16, the kind
    unsigned char pad_4[6];
    unsigned char field_a;          // 0x0a: bit 1 is set by the widening
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c: 1 a register, 2 a symbol, 7 a constant
    unsigned char pad_d[3];
    TupleType type;                 // 0x10
    unsigned field_14;              // 0x14
    Tuple *udLink;                  // 0x18: the use-def link of a leaf
    unsigned char pad_1c[4];        // 0x1c
    unsigned field_20;              // 0x20
    tagSYM *sym;                    // 0x24
    union { SsaRegister *reg; unsigned field_28; };   // 0x28: the register of a register leaf
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
};

struct tagLOOP {
    unsigned char pad_0[0x10];
    tagBLOCK *field_10;             // 0x10
};

extern const unsigned long RegAttrib[];

Tuple *__fastcall LurFindInIvHash(Tuple *t, tagBLOCK *block, int action, SR_Action sr);
int __fastcall LurIsInstrInLoop(tagLOOP *loop, Tuple *t);

// @ 0x1004a240 open 92% frame: the original saves ebx and esi after the early tests on the type, so that its
// first returns pop edi alone; this build saves them at the entry. A profile that keeps those returns unlikely
// delays the save of ebx but moves the loop's parameter into esi and the flag into immediates. The rest is the
// original's: the flag (1) in edi and the count in ebx, the size read as 16 bits through no local (a local makes
// c2 mask in 32 bits), and the tag of the definition through an assume. Before LurFindInIvHash the original
// stores the induction variable first and sets the arguments after.
int __fastcall LurIsWideningComparison(tagLOOP *loop, Tuple *t)
{
    unsigned base = (t->type.bits >> 12) & 0x1f;
    if (!((1 << base) & 0x1e) || base != 1)
        return 0;
    // The size is read as 16 bits, as the original does.
    if ((*(unsigned short *)&t->type.bits & 0xfff) != 4)
        return 0;
    int count = 0;
    int widened = 1;
    for (Tuple *s = t->src; s; s = s->next) {
        if (s->kind == 7)
            continue;
        if (!((1 << s->kind) & 0x66))
            return 0;
        if (s->kind == 1 && s->reg && s->reg->kind == 1 && (RegAttrib[s->reg->number] & 4))
            return 0;
        Tuple *def = s->udLink;
        if (!def)
            return 0;
        if ((s->sym->field_0 & 0x1f000) != 0x1000)
            return 0;
        unsigned tag = def->field_14 & 3;
        __assume(tag <= 3);
        if ((unsigned char)tag == 1)
            continue;
        Tuple *iv = def->udLink;       // +0x18 of the definition: its induction variable
        if (!LurFindInIvHash(iv, loop->field_10, 0, SR_None) && LurIsInstrInLoop(loop, iv))
            return 0;
        if (s->sym->field_a & 2)
            count++;
    }
    if (!count)
        widened = 0;
    return widened;
}
