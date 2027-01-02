// build: ltcg
// Late SSA peepholes: a comparison of two extended values, done in the narrow type.
//
// Linked by itself: the original relies on what the link sees in two callees, whose bodies are repeated below:
// RegGetSubRegIfCan leaves edx alone, and PpSsaFindDef does not keep its output pointer.
#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
#include "context.h"
class Tuple;
#include "symbol.h"

enum TyBaseType { TY_BASE_DEFAULT = 0 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

struct SsaUse {
    void *sym;                      // 0x00
    Tuple *use;                     // 0x04
};

struct SsaDefUses {
    unsigned count;                 // 0x00
    unsigned capacity;              // 0x04
    SsaUse *list;                   // 0x08
};

unsigned long __fastcall MapOpcode(unsigned long);
void __fastcall PpSsaTupRemove(Tuple *);
// The body of PpSsaFindDef as in ssapeepscommon/definitions.cpp: the link sees that it does not keep the output pointer.
__declspec(noinline) Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **definition)
{
    Tuple *def = use->udLink;
    *definition = def;
    if (def) {
        int tag = def->defKind;
        __assume(tag <= 3);
        if ((unsigned char)tag == 2)
            return def->udLink;
    }
    return 0;
}
tagSYM *__fastcall RegGetSubReg(tagSYM *, int, int);
unsigned char __fastcall CCPTupCondcode(Tuple *);
Tuple *__fastcall PpSsaDefInRange(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);

// The part of a register with this size and offset, or 0. The function's own body is in src/regtab/subreg.cpp.
__declspec(noinline) tagSYM *__fastcall RegGetSubRegIfCan(tagSYM *reg, int size, int offset)
{
    for (tagSYM *s = reg->base; s; s = s->next)
        if (size == s->size && offset == s->offset && s->type.Base() == reg->type.Base())
            return s;
    return 0;
}

// Not a function of the original: it stands in for the callers elsewhere that pass another offset. Without one the link
// takes the offset for the constant 0, and PpSsaCmp no longer pushes a 0.
tagSYM *__fastcall RegGetSubRegSameOffset(tagSYM *reg, int size) { return RegGetSubRegIfCan(reg, size, reg->offset); }

// Fields are read through accessors that assert the pointer: the original loads them again at each use.
#define READER(type, name, owner, field) \
    __forceinline type name(owner *p) { __assume(p != 0); return p->field; }
READER(tagSYM *, RegOf, Tuple, reg)
READER(Tuple *, DstOf, Tuple, dst)
__forceinline unsigned char KindOf(Tuple *p) { unsigned char kind = p->kind; __assume(p != 0); return kind; }
__forceinline __int64 ValueOf(Tuple *p) { __assume(p != 0); return p->value; }
__forceinline bool IsReg(Tuple *leaf)
{
    return leaf->kind == 1 && RegOf(leaf) && RegOf(leaf)->kind == 1;
}
__forceinline SsaDefUses *UsesTable()
{
    CContext *state = &tlsContext;
    SsaDefUses *table = state->uses;
    __assume(state != 0);
    return table;
}
__forceinline unsigned UseCount(Tuple *dst)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->uses[dst->defNo].count;
}

__forceinline void NarrowDef(Tuple *def, Tuple *use, TupleType type)
{
    def->type = type;
    DstOf(def)->type = type;
    Tuple *dst = DstOf(def);
    unsigned number = dst->reg->base->number;
    use->reg = dst->reg = RegGetSubReg(&tlsContext.registers[number], type.Size() << 3, 0);
    def->opcode_u32 = MapOpcode(0x13b);
}

// @ 0x1007ec40 forced 0,5,14,15,16,34,35,36,6,7,37,38,53,54,55,83,60,2,3,4,28,29,30,31,32,33,50,51,52,75,76,89,9,10,11,12,13,17,18,23,25,26,27,43,44,45,73,74,87,88,72,47,48,49,61,62,63,66,77,78,85,68,69,70,59,39,40,41,42,90,91,71~,46,8,19,21,22,64,65,1,20,24/56,57,58,81,82,67,84,79,80,86; speed off; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; counts entry=1000000 total=1000 fill; frame align pad; reg _src1$1#2 ecx; reg _src2$1#1 ecx; reg _isSigned$1#1 edi; reg t841 eax; reg t866 eax
int __fastcall PpSsaCmp(Tuple *t, Tuple **out)
{
    Tuple *src1 = t->src;
    Tuple *src2 = src1->next;
    Tuple *def1 = 0;
    Tuple *def2 = 0;
    int isSigned = 0;
    Tuple *dst;

    if (src1->kind != 7) {
        if (!IsReg(src1))
            return 0;
        def1 = PpSsaFindDef(src1, &dst);
        if (!def1)
            return 0;
        if (def1->field_2c != t->field_2c)
            return 0;
        if (UseCount(dst) != 1)
            return 0;
        switch (def1->opcode_u32) {
        case 0x15b: case 0x15c: case 0x15d:
            isSigned = 0;
            break;
        case 0x160: case 0x161: case 0x162:
            isSigned = 1;
            break;
        default:
            return 0;
        }
    }
    if (src2->kind != 7) {
        if (!IsReg(src2))
            return 0;
        def2 = PpSsaFindDef(src2, &dst);
        if (!def2)
            return 0;
        if (def2->field_2c != t->field_2c)
            return 0;
        if (UseCount(dst) != 1)
            return 0;
        switch (def2->opcode_u32) {
        case 0x15b: case 0x15c: case 0x15d:
            isSigned = 0;
            break;
        case 0x160: case 0x161: case 0x162:
            isSigned = 1;
            break;
        default:
            return 0;
        }
    }

    int narrow = 0;
    TupleType type(0);
    if (def1) {
        if (def2) {
            if (def1->opcode_u32 != def2->opcode_u32)
                return 0;
            TupleType size1 = def1->src->type;
            if (def2->src->type.Size() != size1.Size())
                return 0;
            if (def1->src->kind != 1 && KindOf(def2->src) != 1)
                narrow = 1;
        }
        if (PpSsaDefInRange(narrow ? def1 : def1->next, t->prev, def1->src))
            return 0;
        type = def1->src->type;
    }
    if (def2) {
        if (PpSsaDefInRange(narrow ? def2 : def2->next, t->prev, def2->src))
            return 0;
        type = def2->src->type;
    }
    if (type.Size() > t->type.Size())
        type = t->type;

    unsigned def = t->dst->defNo;
    __assume(def < 0x40000000);
    SsaDefUses *table = UsesTable();
    if (table[def].count != 1)
        return 0;
    switch (CCPTupCondcode(tlsContext.uses[def].list[0].use)) {
    case 1: case 2:
        break;
    case 3: case 4: case 5: case 6:
        if (isSigned)
            return 0;
        break;
    case 7: case 8: case 9: case 0xa:
        if (!isSigned)
            return 0;
        break;
    default:
        return 0;
    }

    if (src1->kind == 7) {
        if (ValueOf(src1) != Tuple::FixIval(ValueOf(src1), TupleType((TyBaseType)(isSigned ? 2 : 1), type.Size(), TY_ALIGN_DEFAULT)))
            return 0;
    }
    if (src2->kind == 7) {
        if (ValueOf(src2) != Tuple::FixIval(ValueOf(src2), TupleType((TyBaseType)(isSigned ? 2 : 1), type.Size(), TY_ALIGN_DEFAULT)))
            return 0;
    }
    if (narrow) {
        Tuple *src = t->src;
        if (!RegGetSubRegIfCan(src->reg, type.Size(), 0))
            return 0;
        if (!RegGetSubRegIfCan(src->next->reg, type.Size(), 0))
            return 0;
    }

    t->type = type;
    src1->type = type;
    src2->type = type;
    if (!def1) {
        src1->value = Tuple::FixIval(src1->value, type);
    } else if (narrow) {
        NarrowDef(def1, src1, type);
    } else {
        PpSsaTupReplaceSrc(t, src1, def1->src);
        PpSsaTupRemove(def1);
    }
    if (!def2) {
        src2->value = Tuple::FixIval(src2->value, type);
    } else if (narrow) {
        NarrowDef(def2, src2, type);
    } else {
        PpSsaTupReplaceSrc(t, src2, def2->src);
        PpSsaTupRemove(def2);
    }
    *out = t;
    return 1;
}
