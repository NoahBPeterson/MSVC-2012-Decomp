// Copy propagation against the direction of the copy.
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(src)
CHECKED_READ(sym)
CHECKED_READ(dst)

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;
};
class Tuple;
struct tagSYM {
    char pad_0[0xc];
    tagSYM *base;                // 0xc, the symbol itself unless it is part of another
    void *others;                // 0x10
    char pad_14[4];
    Tuple *def;                  // 0x18
    void *node;                  // 0x1c
    char pad_20[0x1c];
    void *field_3c;              // 0x3c
    char pad_40[8];
    void *field_48;              // 0x48
};
class Tuple {
public:
    char pad_0[4];
    Tuple *next;                 // 0x4
    unsigned opcode;             // 0x8
    unsigned char kind;          // 0xc
    char pad_d[3];
    TupleType type;              // 0x10
    char pad_14[0x10];
    tagSYM *sym;                 // 0x24
    tagSYM *field_28;            // 0x28
    char pad_2c[4];
    Tuple *src;                  // 0x30
    Tuple *dst;                  // 0x34

    static Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *old, Tuple *dst);
    static Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *__fastcall FindPrevInstrBB(Tuple *t);
};
void __fastcall GoptRemove(Tuple *t);
void __fastcall SymFree(tagSYM *sym);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);

// The mask in a local, returned by value, keeps the full-width `and eax, 6` of the original (docs/codegen.md);
// the expression in place lets the compiler narrow the test.
static __forceinline int SymKindMask(unsigned kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// `x = y` where y was set just for this copy: let the instruction that defines y write x, and delete the copy. The
// definition must stand directly in front unless x has a recorded definition already.
// @ 0x10064210 forced 0,1,2,3,4,5,6,7,8,10,11,12,16,17,13,14,15,18,19,25,21,22,23,24,9~,20; speed off; reg dst$2 edx; frame align pad; reg used$1 ecx; counts entry=10000000 fill L3#1=2002547/7997453 L6#2=3025/1509810 L6#3=3020/1506790 L9#1=3022/3023 L11#2=756/756 L11#3=1133/1133 L13#1=944/945 L15#1=472/472 L20#1=236/236 L20#2=118/118 L22#1=177/177 L22#2=88/89 L25#1=44/44 L26#1=22/22 L33#1=44/44 L33#2=22/22 L39#1=1514347/491222; reg t394 eax; reg t390 ecx
unsigned char __fastcall GoptLocalReverseCopyPropagation(Tuple *copy)
{
    Tuple *src = copy->src;
    if (Read_kind(copy->src) != 1)
        return 0;
    Tuple *dst = copy->dst;
    if (!SymKindMask(Read_kind(dst)) || (!dst->sym->node && !dst->sym->def))
        return 0;
    Tuple *def = Read_sym(copy->src)->def;
    if (!def)
        return 0;
    if ((!SymKindMask(dst->kind) || !dst->sym->def) && def != Tuple::FindPrevInstrBB(copy))
        return 0;
    if (!copy->type.IsCompatibleWith(def->type))
        return 0;
    if (Read_kind(def) != 0xc)
        return 0;
    tagSYM *used = src->sym;
    // The checked accessors keep the load of the kind in front of its test.
    tagSYM *sym = Read_dst(def)->sym;
    if (Read_kind(def->dst) == 1 && sym != Read_dst(def)->field_28)
        return 0;
    if (used != sym || sym->base != sym)
        return 0;
    dst = Tuple::ReplaceDst(def, def->dst, dst);
    if (dst->sym->def) {
        if (dst->sym->base->others)
            SymSetSyDef(dst->sym, def);
        else
            dst->sym->def = def;
    }
    Tuple::ChangeLeafType(dst, def->type);
    GoptRemove(copy);
    if (!sym->field_3c && !sym->field_48)
        SymFree(sym);
    return 1;
}
