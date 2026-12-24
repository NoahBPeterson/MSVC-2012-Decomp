// Fold a two-register add into the addressing modes of all its users.
#include "accessors.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *parent;
    char field_10[0x10];
    unsigned number;
    char field_24[0x64 - 0x24];
};

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

struct tagBLOCK {
    char field_0[0x20];
    class Tuple *end;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    unsigned ssa;
    Tuple *udLink;
    unsigned flags;
    char field_20[8];
    union { tagSYM *reg; unsigned field_28; };
    union { tagBLOCK *block; tagSYM *sym; };
    Tuple *src;
    Tuple *dst;
    long displacement;
    unsigned char field_3c;

    static Tuple *FindDstRegInterf(Tuple *, tagSYM *);
    static Tuple *FindMemRef(Tuple *, Tuple *, Tuple **);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeEa(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    void set_ssa_DefNo(unsigned);
};

struct SsaUse {
    Tuple **operand;
    Tuple *instruction;
};
struct SsaDefUses {
    unsigned count, capacity;
    SsaUse *list;
};

struct ThreadState {
    char field_0[0x1073c];
    int mode;
    char field_10740[0x113f4 - 0x10740];
    tagSYM *registers;
    char field_113f8[0x114cc - 0x113f8];
    SsaDefUses *uses;
};
extern __declspec(thread) ThreadState tls_0;
extern const unsigned long RegAttrib[];

int PpCanPropagateForward(Tuple *, Tuple *, Tuple *);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
void PpSsaTupRemove(Tuple *);
tagSYM *RegGetSubReg(tagSYM *, int, int);

CHECKED_READ(kind)

static __forceinline bool isRegister(Tuple *t)
{
    return t->kind == 1 && t->reg && t->reg->kind == 1;
}

static __forceinline bool tracked(Tuple *t)
{
    if (!(1u << (Read_kind(t) & 31) & 6) && !(1u << (Read_kind(t) & 31) & 0x60))
        return false;
    return !(t->kind == 1 && t->reg && t->reg->kind == 1 && (RegAttrib[t->reg->number] & 4));
}

static __forceinline void resizeRegister(Tuple *leaf, int width)
{
    leaf->reg = RegGetSubReg(&tls_0.registers[leaf->reg->parent->number], width * 8, 0);
}

static __forceinline void linkUse(Tuple *&operand, Tuple *def)
{
    operand->ssa &= ~3u;
    operand->set_ssa_DefNo(0);
    operand->udLink = def;
}

// @ 0x100e8cb0 open 83% layout: the original splits the subregister resize and uncommon tracked kinds into cold blocks
int __fastcall PpSsaAddReg(Tuple *t, Tuple **out)
{
    if (tls_0.mode == 1)
        return 0;
    Tuple *interf = Tuple::FindDstRegInterf(t, &tls_0.registers[0x161]);
    if (tls_0.uses[interf->ssa >> 2].count)
        return 0;
    Tuple *dst = t->dst;
    if (!isRegister(dst))
        return 0;
    Tuple *src = t->src;
    if (!isRegister(src) || dst->reg->parent != src->reg->parent)
        return 0;
    if (!isRegister(src->next) || !tracked(src) || !src->udLink || dst->reg->number == 0x15)
        return 0;

    // Validate every use before mutating any operand.
    unsigned id = dst->ssa >> 2;
    if (tls_0.uses[id].count > 3)
        return 0;
    for (unsigned i = 0; i < tls_0.uses[id].count; ++i) {
        Tuple **slot = tls_0.uses[id].list[i].operand;
        Tuple *user = tls_0.uses[id].list[i].instruction;
        Tuple *leaf = *slot;
        if (leaf->type.Size() > t->type.Size() ||
            !(1u << ((leaf->type.bits >> 12) & 31) & 0x1e) || !(leaf->flags & 0x80))
            return 0;
        Tuple *other;
        Tuple *mem = Tuple::FindMemRef(user, leaf, &other);
        if (mem->dst || mem->sym || !PpCanPropagateForward(t->src->next, t, user))
            return 0;
    }

    Tuple *baseDef = t->src->udLink;
    Tuple *indexDef = t->src->next->udLink;
    Tuple *sum = t->dst;
    for (unsigned i = 0; i < tls_0.uses[id].count; ) {
        Tuple **slot = tls_0.uses[id].list[i].operand;
        Tuple *user = tls_0.uses[id].list[i].instruction;
        SsaRemoveAllUses(user);
        int pass = 0;
        for (Tuple *mem = user->dst; ; mem = user->src) {
            for (; mem; mem = mem->next) {
                unsigned char kind = mem->kind;
                if (!(1u << (kind & 31) & 0x60) || !mem->src || mem->src->udLink != sum)
                    continue;
                TupleType addressType = mem->src->type;
                Tuple *replacement;
                if (kind == 6) {
                    replacement = Tuple::MakeIndir(0x4ff, mem->type, mem->sym, mem->displacement,
                        t->src, t->src->next, mem->field_28, mem->field_3c);
                    replacement->flags ^= (replacement->flags ^ mem->flags) & 0x2000;
                    replacement->flags ^= (replacement->flags ^ mem->flags) & 0x100;
                } else {
                    replacement = Tuple::MakeEa(0x4ff, mem->type, mem->sym, mem->displacement,
                        t->src, t->src->next);
                }
                if (replacement->src->type.Size() != addressType.Size()) {
                    Tuple::ChangeLeafType(replacement->src, addressType);
                    resizeRegister(replacement->src, addressType.Size());
                    Tuple::ChangeLeafType(replacement->dst, addressType);
                    resizeRegister(replacement->dst, addressType.Size());
                }
                if (mem == user->dst)
                    mem = Tuple::ReplaceDst(user, mem, replacement);
                else
                    mem = Tuple::ReplaceSrc(user, mem, replacement);
                linkUse(replacement->src, baseDef);
                linkUse(replacement->dst, indexDef);
            }
            if (pass++)
                break;
        }
        SsaAddAllUses(user);
        // Removal may have moved the next use into the current slot.
        if (tls_0.uses[id].list[i].operand == slot)
            ++i;
    }
    *out = t->block->end;
    PpSsaTupRemove(t);
    return 1;
}
