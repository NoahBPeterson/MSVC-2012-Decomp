// An SSA peephole of ssapeeps.obj: a move followed by an addition becomes a lea.
struct tagSYM;
enum TyBaseType { TYPE_NONE };
enum TyFEAlign { ALIGN_NONE };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    unsigned bits;                                      // bits 0..11: the size in bytes, 12..16: the base type
    __forceinline unsigned short Size() const { return bits & 0xfff; }
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c: 1: register, 7: integer constant
    unsigned char flags;                                // 0x0d
    unsigned char field_e;                              // 0x0e
    unsigned char condition;                            // 0x0f
    TupleType type;                                     // 0x10
    unsigned linkKind : 2;                              // 0x14: 2: ud_link leads to the definition
    unsigned defNumber : 30;
    union { Tuple *prev; Tuple *ud_link; };             // 0x18
    int field_1c;                                       // 0x1c
    int field_20;                                       // 0x20
    int field_24;                                       // 0x24
    union { __int64 value; struct { tagSYM *reg; int field_2c; }; };  // 0x28
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    void set_ssa_DefNo(unsigned value);
    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *sym);
    static void MoveAfter(Tuple *where, Tuple *t);
    static Tuple *MakeEa(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *a, Tuple *b);
    static void RemoveSrc(Tuple *t, Tuple *src);
    static void RemoveDst(Tuple *t, Tuple *dst);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
};

struct tagSYM {
    TupleType type;                                     // 0x00
    int field_4;                                        // 0x04
    unsigned char kind;                                 // 0x08: 1: register
    char pad_9[3];
    tagSYM *field_c;                                    // 0x0c: the register it is a part of, or itself
    char pad_10[0x20 - 0x10];
    unsigned number;                                    // 0x20
    int size;                                           // 0x24
    int field_28;                                       // 0x28: where the part starts
    char pad_2c[0x64 - 0x2c];
};

struct SsaUse {
    void *sym;                                          // 0x00
    Tuple *use;                                         // 0x04
};

struct SsaDefUses {
    unsigned count;                                     // 0x00
    unsigned capacity;                                  // 0x04
    SsaUse *list;                                       // 0x08
};

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) tagSYM *tls_113f4;            // the machine registers
extern __declspec(thread) SsaDefUses *tls_114cc;        // by number of the definition
extern __declspec(thread) int tls_115ac;
extern const unsigned long RegAttrib[];

unsigned long __fastcall MapOpcode(unsigned long op);
void __fastcall SsaAddAllUses(Tuple *t);
void __fastcall SsaRemoveAllUses(Tuple *t);
tagSYM *__fastcall RegGetSubReg(tagSYM *set, int bit, int n);
void __fastcall PpSsaTupRemove(Tuple *t);
Tuple *__fastcall PpSsaDefInRange(Tuple *a, Tuple *b, Tuple *c);

static __forceinline Tuple *NextOf(Tuple *t) { __assume(t != 0); return t->next; }
static __forceinline bool HasNext(Tuple *t) { __assume(t != 0); return t->next != 0; }
static __forceinline unsigned char KindOf(Tuple *t) { __assume(t != 0); return t->kind; }
static __forceinline tagSYM *RegOf(Tuple *t) { __assume(t != 0); return t->reg; }
static __forceinline Tuple *LinkOf(Tuple *t) { __assume(t != 0); return t->ud_link; }
static __forceinline __int64 ValueOf(Tuple *t) { return t->value; }
static __forceinline unsigned DefNumber(Tuple *def) { return def->defNumber; }
static __forceinline int IsRegOrSym(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsIndirect(Tuple *t)
{
    int mask = (1 << KindOf(t)) & 0x60;
    if (!mask)
        return 0;
    return mask;
}
// Where the table of uses is. Going through the address of the variable makes every count load the table again.
static __forceinline SsaDefUses **UsesTable() { return &tls_114cc; }
static __forceinline unsigned UseCount(unsigned n) { SsaDefUses **table = UsesTable(); __assume(table != 0); return (*table)[n].count; }
static __forceinline bool IsRealReg(Tuple *t) { return KindOf(t) == 1 && t->reg && t->reg->kind == 1; }
// A register the attributes mark as not to be touched.
static __forceinline bool IsReservedReg(Tuple *t)
{
    return IsRealReg(t) && (RegAttrib[t->reg->number] & 4);
}
static __forceinline bool IsIntConst(Tuple *t) { return KindOf(t) == 7; }

// The variable gives the original's `and eax, 3; cmp al, 2`.
static __forceinline unsigned char LinkKindOf(Tuple *t) { unsigned kind = t->linkKind; return (unsigned char)kind; }
// The definition a use is linked to.
static __forceinline Tuple *DefinitionOf(Tuple *use)
{
    Tuple *link = LinkOf(use);
    if (link && LinkKindOf(link) == 2)
        return link->ud_link;
    return 0;
}

// Give a register operand another type, and the part of its register that has that size.
static __forceinline tagSYM *PartOf(Tuple *t, const TupleType &type)
{
    unsigned number = t->reg->field_c->number;
    int bits = (type.bits & 0xfff) * 8;
    return RegGetSubReg(&tls_113f4[number], bits, 0);
}

// Turn a mov/add or lea of a value whose 32-bit offset is known into a lea.
// @ 0x100e7380 forced 0,1,3,4,5,6,7,8,9,10,11,12,16,18,19,20,21,22,23,24,25,27,28,90,91,2~,13,14,15~,29,30,31,32,33,34,35,36,37,38,50,58,59,60,61,62,69,70,71,72,73,74,75,76,77,78,79,80,84,85,86,87,88,89,39,40,41,42,43,44,45,46,47,48,49~,66,68,81,83,51,52,53,54,55,56,57,65,82,67,64,26/17,63; reg _other$1 edx; reg s1995 ecx; reg _offset$1#2 eax
int __fastcall PpSsaMovAddToLea(Tuple *t, Tuple **out)
{
    if (tls_1073c == 1)
        return 0;
    if (t->opcode == 0x29e && !IsIntConst(NextOf(t->src)))
        return 0;

    Tuple *flags = Tuple::FindDstRegInterf(t, &tls_113f4[353]);
    if (UseCount(DefNumber(flags)) != 0)
        return 0;

    if (!IsRealReg(t->dst))
        return 0;
    if (!IsRealReg(t->src))
        return 0;
    if (RegOf(t->dst)->field_c != RegOf(t->src)->field_c)
        return 0;
    if (HasNext(t->src) && !IsIntConst(NextOf(t->src)) && !IsRealReg(NextOf(t->src)))
        return 0;
    if (!IsRegOrSym(t->src) && !IsIndirect(t->src))
        return 0;
    if (IsReservedReg(t->src))
        return 0;
    if (!t->src->ud_link)
        return 0;

    Tuple *move = DefinitionOf(t->src);
    if (!move || move->opcode != 0x13b)
        return 0;
    if (move->dst->next)
        return 0;
    Tuple *from = move->src;
    if (!IsRealReg(move->src))
        return 0;
    if (RegOf(move->src)->field_28 - RegOf(move->src)->field_c->field_28)
        return 0;
    if (move->field_2c != t->field_2c)
        return 0;
    if (UseCount(DefNumber(move->dst)) > 1)
        return 0;

    if (tls_115ac && HasNext(t->src) && IsRealReg(NextOf(t->src))) {
        unsigned a = RegOf(from)->number;
        unsigned b = RegOf(NextOf(t->src))->number;
        if (a != b && (a == 0x1e || a == 6 || a == 0x16 || a == 0xe) && (b == 0x16 || b == 0x1e || b == 6 || b == 0xe))
            return 0;
    }

    Tuple *next = t->next;
    if (move != t->prev) {
        if (PpSsaDefInRange(move->next, t->prev, from)) {
            if (HasNext(t->src)) {
                Tuple *other = NextOf(t->src);
                if (!IsRealReg(other))
                    return 0;
                if (PpSsaDefInRange(move->next, t->prev, other))
                    return 0;
            }
            Tuple::MoveAfter(move, t);
        }
    }

    __int64 offset;
    switch (t->opcode) {
    case 3:
        offset = IsIntConst(NextOf(t->src)) ? ValueOf(NextOf(t->src)) : 0;
        break;
    case 0x29e:
        offset = -ValueOf(NextOf(t->src));
        break;
    case 0x75:
        offset = -1;
        break;
    case 0xf7:
        offset = 1;
        break;
    }
    if (offset < -0x7fffffffi64 - 1 || offset > 0x7fffffff)
        return 0;

    SsaRemoveAllUses(t);
    TupleType type = t->type;
    if (type.Size() < 4)
        type = TupleType((TyBaseType)type.BaseType(), 4, (TyFEAlign)4);

    if (type.Size() != move->src->type.Size()) {
        move->src->type = type;
        Tuple *part = move->src;
        part->reg = PartOf(part, type);
    }

    Tuple *address;
    if (HasNext(t->src) && !IsIntConst(NextOf(t->src))) {
        if (type.Size() != NextOf(t->src)->type.Size()) {
            t->src->next->type = type;
            Tuple *list = t->src;
            list->next->reg = PartOf(list->next, type);
        }
        address = Tuple::MakeEa(0x4ff, type, 0, (long)offset, NextOf(t->src), move->src);
        address->src->linkKind = 0;
        address->src->set_ssa_DefNo(0);
        address->src->ud_link = LinkOf(NextOf(t->src));
        address->dst->linkKind = 0;
        address->dst->set_ssa_DefNo(0);
        address->dst->ud_link = LinkOf(move->src);
    } else {
        address = Tuple::MakeEa(0x4fe, type, 0, (long)offset, move->src, 0);
        address->src->linkKind = 0;
        address->src->set_ssa_DefNo(0);
        address->src->ud_link = LinkOf(move->src);
    }

    if (HasNext(t->src))
        Tuple::RemoveSrc(t, NextOf(t->src));
    Tuple::ReplaceSrc(t, t->src, address);
    if (type.Size() != t->dst->type.Size()) {
        t->dst->type = type;
        Tuple *part = t->dst;
        part->reg = PartOf(part, type);
    }
    t->type = type;
    Tuple::RemoveDst(t, flags);
    t->opcode = MapOpcode(0x114);
    SsaAddAllUses(t);
    PpSsaTupRemove(move);
    *out = next->prev;
    return 1;
}

