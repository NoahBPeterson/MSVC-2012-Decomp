// ssapeeps.obj: the SAR peephole, folding a shift-count definition into a shift.
#include <stddef.h>

struct tagSYM;
extern const unsigned long RegAttrib[];

extern __declspec(thread) int tls_dd08;
extern __declspec(thread) unsigned char *tls_113f4;

struct SsaUse { void *sym; class Tuple *use; };
struct SsaDefUses { unsigned count; unsigned capacity; SsaUse *list; };
extern __declspec(thread) SsaDefUses *tls_114cc;

// The operand record hanging off a register operand.
struct SsaRegister {
    char field_0[8];
    unsigned char opcode;           // +8
    char field_9[3];
    unsigned field_c;               // +0xc
    char field_10[0x10];
    unsigned number;                // +0x20
};

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    volatile unsigned char kind;    // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    unsigned type;                  // 0x10
    unsigned field_14;              // 0x14
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    unsigned field_20;              // 0x20
    unsigned char field_24;         // 0x24
    unsigned char field_25;         // 0x25
    unsigned char field_26;         // 0x26
    unsigned char field_27;         // 0x27
    union { SsaRegister *reg; __int64 immediate; struct { int field_28; int field_2c; }; };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    void set_ssa_DefNo(unsigned value);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static void RemoveSrc(Tuple *, Tuple *);
    static Tuple *PrependSrc(Tuple *, Tuple *);
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *FindDstRegInterf(Tuple *, tagSYM *);
};

Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **def);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);
Tuple *__fastcall ItfUseOrDefInRange(Tuple *a, Tuple *b, Tuple *c);
unsigned long __fastcall MapOpcode(unsigned long op);

// @ 0x101a85a0 open 84% layout: the original puts the whole peephole after the TLS guard in a cold block
int __fastcall PpSsaSar(Tuple *t, Tuple **out)
{
    if (tls_dd08)
        return 0;

    int one = 1;
    Tuple *dst = t->dst;
    if (dst->kind != one)
        return 0;
    if (!dst->reg || dst->reg->opcode != one)
        return 0;
    Tuple *src = t->src;
    if (src->kind != one)
        return 0;
    if (!src->reg || src->reg->opcode != one)
        return 0;
    if (dst->reg->field_c != src->reg->field_c)
        return 0;

    Tuple *next = src->next;
    if (next->kind != 7)
        return 0;
    unsigned short tt = (unsigned short)t->type;
    if (next->immediate < 0)
        return 0;
    if (next->immediate != (tt & 0xfff) * 8 - 1)
        return 0;

    Tuple *interf = Tuple::FindDstRegInterf(t, (tagSYM *)(tls_113f4 + 0x89e4));
    if (tls_114cc[interf->field_14 >> 2].count != 0)
        return 0;

    unsigned char kind = src->kind;
    if (((1u << (src->kind & 31)) & 6) == 0) {
        if (((1u << (src->kind & 31)) & 0x60) == 0)
            return 0;
    }
    if (kind == one) {
        SsaRegister *sr = src->reg;
        if (sr && sr->opcode == kind) {
            if (RegAttrib[sr->number] & 4)
                return 0;
        }
    }
    if (!src->prev)
        return 0;

    Tuple *dummy;
    Tuple *def = PpSsaFindDef(src, &dummy);
    if (!def)
        return 0;
    if (def->opcode != 0x288)
        return 0;
    Tuple *defNext = def->src->next;
    if (defNext->kind != 7)
        return 0;
    if ((((unsigned short)def->type ^ tt) & 0xfff) != 0)
        return 0;
    if (!defNext->immediate)
        return 0;
    int dt = ((unsigned short)def->type & 0xfff) * 8;
    if (defNext->immediate >= dt)
        return 0;
    if (def->field_2c != t->field_2c)
        return 0;

    Tuple *interf2 = Tuple::FindDstRegInterf(def, (tagSYM *)(tls_113f4 + 0x89e4));
    if (tls_114cc[interf2->field_14 >> 2].count != 0)
        return 0;
    if (ItfUseOrDefInRange(def->next, t->prev, interf2))
        return 0;
    if (tls_114cc[def->dst->field_14 >> 2].count != 1)
        return 0;

    def->opcode = MapOpcode(0x28a);
    Tuple *shift = def->src->next;
    shift->immediate = ((t->type & 0xfff) * 8) - (unsigned __int64)shift->immediate;

    SsaRemoveAllUses(t);
    t->opcode = MapOpcode(0x21b);
    Tuple::RemoveSrc(t, t->src);
    Tuple::RemoveSrc(t, t->src);
    Tuple::AppendSrc(t, interf2);
    t->src->field_14 &= ~3u;
    t->src->set_ssa_DefNo(0);
    t->src->prev = interf2;
    Tuple *phys = Tuple::MakePhysReg(t->dst->reg->number, *(TupleType *)&t->type);
    Tuple::PrependSrc(t, phys);
    Tuple::PrependSrc(t, phys);
    SsaAddAllUses(t);
    *out = t;
    return 1;
}
