// build: ltcg
// Late SSA peepholes: a comparison of two extended values, done in the narrow type.
//
// Linked by itself: the original relies on what the link sees in two callees, whose bodies are repeated below:
// RegGetSubRegIfCan leaves edx alone, and PpSsaFindDef does not keep its output pointer.
class Tuple;

enum TyBaseType { TY_BASE_DEFAULT = 0 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

class TupleType {
public:
    union {
        unsigned bits;              // 0x00
        struct { unsigned short size : 12; unsigned short base : 4; unsigned short align; };
        struct { unsigned size_ : 12; unsigned kind : 5; unsigned rest : 15; };
    };
    __forceinline TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short type, TyFEAlign align) { Init(base, type, align); }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

struct tagSYM {
    TupleType type;                 // 0x00
    char field_4[4];                // 0x04
    unsigned char kind;             // 0x08
    char field_9[3];                // 0x09
    tagSYM *base;                   // 0x0c
    tagSYM *next;                   // 0x10
    char field_14[0xc];             // 0x14
    unsigned number;                // 0x20
    int size;                       // 0x24
    int offset;                     // 0x28
    char field_2c[0x64 - 0x2c];
};

struct SsaUse {
    void *sym;                      // 0x00
    Tuple *use;                     // 0x04
};

struct SsaDefUses {
    unsigned count;                 // 0x00
    unsigned capacity;              // 0x04
    SsaUse *list;                   // 0x08
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    char field_d[3];                // 0x0d
    TupleType type;                 // 0x10
    struct { unsigned defKind : 2; unsigned defNo : 30; }; // 0x14
    union { Tuple *prev; Tuple *udLink; }; // 0x18: for an operand, its definition
    char field_1c[0xc];             // 0x1c
    union { struct { tagSYM *reg; int field_2c; }; __int64 value; }; // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static __int64 __fastcall FixIval(__int64, TupleType);
};

// The compiler's per-thread state. Defined here so that the file's own link gives it offset 0.
struct PeepState {
    char field_8[0x113f4 - 8];
    tagSYM *regs;                   // 0x113f4
    char field_113f8[0x114cc - 0x113f8];
    SsaDefUses *uses;               // 0x114cc, 0x114c4 of this
};
struct ThreadBlock {
    char field_0[8];
    PeepState peeps;                // 0x08
};
__declspec(thread) ThreadBlock tls_0;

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
        if (size == s->size && offset == s->offset && s->type.kind == reg->type.kind)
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
    PeepState *state = &tls_0.peeps;
    SsaDefUses *table = state->uses;
    __assume(state != 0);
    return table;
}
__forceinline unsigned UseCount(Tuple *dst)
{
    PeepState *state = &tls_0.peeps;
    __assume(state != 0);
    return state->uses[dst->defNo].count;
}

__forceinline void NarrowDef(Tuple *def, Tuple *use, TupleType type)
{
    def->type = type;
    DstOf(def)->type = type;
    Tuple *dst = DstOf(def);
    unsigned number = dst->reg->base->number;
    use->reg = dst->reg = RegGetSubReg(&tls_0.peeps.regs[number], type.size << 3, 0);
    def->opcode = MapOpcode(0x13b);
}

// @ 0x1007ec40 forced 0,5,14,15,16,34,35,36,6,7,37,38,53,54,55,83,60,2,3,4,28,29,30,31,32,33,50,51,52,75,76,89,9,10,11,12,13,17,18,23,25,26,27,43,44,45,73,74,87,88,72,47,48,49,61,62,63,66,77,78,85,68,69,70,59,39,40,41,42,90,91,71~,46,8,19,21,22,64,65,1,20,24/56,57,58,81,82,67,84,79,80,86; speed off; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; counts entry=1000000 total=1000 fill; frame align pad; reg _src1$1#2 ecx; reg _src2$1#1 ecx; reg _isSigned$1#1 edi; reg t809 eax; reg t834 eax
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
        switch (def1->opcode) {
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
        switch (def2->opcode) {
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
    TupleType type;
    if (def1) {
        if (def2) {
            if (def1->opcode != def2->opcode)
                return 0;
            TupleType size1 = def1->src->type;
            if (def2->src->type.size != size1.size)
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
    if (type.size > t->type.size)
        type = t->type;

    unsigned def = t->dst->defNo;
    __assume(def < 0x40000000);
    SsaDefUses *table = UsesTable();
    if (table[def].count != 1)
        return 0;
    switch (CCPTupCondcode(tls_0.peeps.uses[def].list[0].use)) {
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
        if (ValueOf(src1) != Tuple::FixIval(ValueOf(src1), TupleType((TyBaseType)(isSigned ? 2 : 1), type.size, TY_ALIGN_DEFAULT)))
            return 0;
    }
    if (src2->kind == 7) {
        if (ValueOf(src2) != Tuple::FixIval(ValueOf(src2), TupleType((TyBaseType)(isSigned ? 2 : 1), type.size, TY_ALIGN_DEFAULT)))
            return 0;
    }
    if (narrow) {
        Tuple *src = t->src;
        if (!RegGetSubRegIfCan(src->reg, type.size, 0))
            return 0;
        if (!RegGetSubRegIfCan(src->next->reg, type.size, 0))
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
