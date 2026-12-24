// build: ltcg
// A singleton can fold only when its definition and use lists permit replacing the register.
#include "tuple.h"
struct tagBV;
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLREGION {
    char pad_0[0x10];
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs, *uses;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    char pad_8[0x1c];
    tagBV *field_24;
    char pad_28[8];
    Tuple *mem;
    char pad_34[0x18];
    unsigned flags;
};
struct AllocatorTls {
    char pad_0[0xf64c];
    Tuple **instructions;
};
struct ThreadBlock {
    char pad_0[8];
    AllocatorTls state;
};
__declspec(thread) ThreadBlock tls_0;
// The original reaches one read through a pointer to the state; the others name the variable.
static __forceinline AllocatorTls *State()
{
    AllocatorTls *state = &tls_0.state;
    __assume(state != 0);
    return state;
}
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

int NColSourceOfLoadCanBeFolded(tagNCOLREGION *, tagNCOLLIFETIME *);
int NColCanReplaceWithMem(tagNCOLREGION *, tagSYM *, tagBV *, Tuple *);

// As in peeps/storedst.cpp, the link sees that MscIsTupCopy ignores its second argument.
extern const TupleType g_103e7370, g_103e736c, g_103e7368;
static bool CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = type.BaseType();
    return kind >= 12 && kind <= 14 && (type.bits & 0xfff) <= 16;
}

__declspec(noinline) int MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!CopyOperandType(t->src->type) || !CopyOperandType(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return (t->type.bits & 0xfff) < 16;
    default:
        return 0;
    }
}

// @ 0x100cabf0 forced speed off; shrinkwrap off; counts entry=10000 fill L11#1=45/55 L11#2=1/99 L16#1=1/99 L16#2=1/99 L16#3=1/99 L16#4=1/99 L16#5=0/100 L16#6=100/0 L16#7=50/50 L16#8=99/1 L2#1=40/60 L20#1=1/99 L20#2=1/99 L20#3=1/99 L22#1=99/1 L26#1=1/99 L26#2=1/99 L26#3=50/50 L26#4=1/99 L26#5=99/1 L4#1=99/1 L4#2=99/1 L9#1=1/99 L9#2=99/1; prio _region$1 first; prio _life$1 2; reg t408 edx; reg t393 ecx; reg t394 ecx
int NColIsFoldableSingleton(tagNCOLREGION *region, tagNCOLLIFETIME *life)
{
    if (!NColSourceOfLoadCanBeFolded(region, life)) {
        if (region->ranges->start == region->ranges->end &&
            NColCanReplaceWithMem(region, life->sym, life->field_24, life->mem))
            return 1;
        return 0;
    }
    tagNCOLTUPNUMLIST *def = region->defs;
    if (def && def->next)
        return 0;
    if ((life->flags & 0x80) && def) {
        Tuple *t = tls_0.state.instructions[def->position];
        if (region->uses && !region->uses->next &&
            !(MscIsTupCopy(t, 0) && t->dst->kind == KIND_REG &&
              (t->src->kind == 2 || t->src->kind == 6) && !t->dst->next) &&
            t != tls_0.state.instructions[region->uses->position])
            return 0;
    }
    tagNCOLTUPNUMLIST *use = region->uses;
    if (use && use->next && region->ranges->start != region->ranges->end) {
        use = use->next;
        if (use->next)
            return 0;
        Tuple *t = State()->instructions[use->position];
        if (!MscIsTupCopy(t, 0) || KindOf(t->src) != KIND_REG ||
            (t->dst->kind != 2 && t->dst->kind != 6) || Tuple::CmpLeafs(t->dst, life->mem))
            return 0;
    }
    return 1;
}
