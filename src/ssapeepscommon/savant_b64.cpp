// Late SSA peepholes: the fold of a shift, and the two pattern tests they share.
//
// The layouts are read off 17.00.61030. A thread-local name states its offset
// in the thread's block (AGENTS.md, "How names are checked").

class Tuple;

enum TyBaseType { TY_BASE_DEFAULT = 0 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

struct SizeAndBase { unsigned short size : 12; unsigned short base : 4; };

class TupleType {
public:
    union {
        unsigned bits;              // 0x00
        struct { unsigned short size : 12; unsigned short base : 4; unsigned short align; };
        SizeAndBase half;
    };
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short type, TyFEAlign align) { Init(base, type, align); }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

struct tagSYM {
    char field_0[8];                // 0x00
    unsigned char kind;             // 0x08
    char field_9[3];                // 0x09
    tagSYM *base;                   // 0x0c
    char field_10[0x10];            // 0x10
    unsigned number;                // 0x20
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

union IndexFlags {
    struct { unsigned scale : 4; unsigned field_0_4 : 3; unsigned singleUse : 1; };
    unsigned bits;
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    struct { unsigned defKind : 2; unsigned defNo : 30; }; // 0x14
    union { Tuple *prev; Tuple *udLink; };          // 0x18
    union {                                         // 0x1c
        struct { unsigned scale : 4; unsigned field_1c_4 : 3; unsigned singleUse : 1; };
        IndexFlags flags_1c;
    };
    unsigned field_20;              // 0x20
    union { void *field_24; Tuple *symTuple; };     // 0x24
    union {
        struct { union { tagSYM *reg; int field_28; }; int field_2c; }; // 0x28
        __int64 value;
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *__fastcall FindDstRegInterf(Tuple *, tagSYM *);
    static Tuple *__fastcall FindMemRef(Tuple *, Tuple *, Tuple **);
    static Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall ChangeLeafType(Tuple *, TupleType);
    static void __fastcall MoveBefore(Tuple *, Tuple *);
    static __int64 __fastcall FixIval(__int64, TupleType);
    void set_ssa_DefNo(unsigned);
};

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) char *tls_113f4;
extern __declspec(thread) char tls_8[];
extern __declspec(thread) SsaDefUses *tls_114cc;
extern __declspec(thread) char *tls_850;

extern const unsigned long RegAttrib[];

unsigned long __fastcall MapOpcode(unsigned long);
void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall PpSsaTupRemove(Tuple *);
Tuple *__fastcall PpSsaFindDef(Tuple *, Tuple **);
tagSYM *__fastcall RegGetSubReg(tagSYM *, int, int);
int __fastcall PpSsaNotUseCarryOverflow(Tuple *, Tuple *, int);
unsigned char __fastcall CCPTupCondcode(Tuple *);
Tuple *__fastcall ItfUseInRange(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupReplaceSpecificDst(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall PpSsaDefInRange(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);
tagSYM *__fastcall RegGetSubRegIfCan(tagSYM *, int, int);

// Fields are read through accessors that assert the pointer: the originals load them again at each use.
#define READER(type, name, owner, field) \
    __forceinline type name(owner *p) { __assume(p != 0); return p->field; }
READER(tagSYM *, RegOf, Tuple, reg)
READER(Tuple *, NextOf, Tuple, next)
READER(Tuple *, SrcOf, Tuple, src)
READER(Tuple *, DstOf, Tuple, dst)
READER(unsigned, OpcodeOf, Tuple, opcode)
__forceinline unsigned char KindOf(Tuple *p) { unsigned char kind = p->kind; __assume(p != 0); return kind; }
__forceinline __int64 ValueOf(Tuple *p) { __assume(p != 0); return p->value; }
__forceinline bool IsReg(Tuple *leaf)
{
    return leaf->kind == 1 && RegOf(leaf) && RegOf(leaf)->kind == 1;
}
__forceinline bool IsIntConst(Tuple *leaf) { unsigned char kind = *(volatile unsigned char *)&leaf->kind; __assume(leaf != 0); return kind == 7; }
__forceinline SsaDefUses *UsesOf(unsigned def)
{
    SsaDefUses *table = tls_114cc;
    __assume(table != 0);
    return &table[def];
}
__forceinline SsaDefUses *UsesAgain(unsigned def) { return &(*(SsaDefUses *volatile *)&tls_114cc)[def]; }
__forceinline unsigned CountAgain(unsigned def)
{
    SsaDefUses *table = *(SsaDefUses *volatile *)&tls_114cc;
    __assume(table != 0);
    return table[def].count;
}
// Fields the original loads once more although it has them already.
template<class T> __forceinline T Again(const T &field) { return *(const volatile T *)&field; }
// The word at +0x35c of the options block is 1.
__forceinline bool SettingIsOne() { unsigned short v = *(unsigned short *)(tls_850 + 0x35c); return v == 1; }
__forceinline tagSYM *Flags() { return (tagSYM *)(tls_113f4 + 0x89e4); }

// The kind tests keep their mask in a value: the compiler then leaves the
// `shl`/`and` pair alone instead of turning it into a `test` (docs/codegen.md).
__forceinline int Reg12Mask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

__forceinline int Reg56Mask(unsigned char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1019c6d0 open 89% regalloc: with registers forced only the end of the leaf loop differs: the original reloads the use and the pass there, after each leaf it changed, this build once after the loop; also one copy of the leaf before set_ssa_DefNo
int __fastcall PpSsaFoldShl(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    if (!IsReg(dst))
        return 0;
    Tuple *src = t->src;
    if (!IsReg(src))
        return 0;
    if (Again(dst->reg)->base != Again(src->reg)->base)
        return 0;
    if (!IsIntConst(Again(src->next)))
        return 0;
    __int64 value = ValueOf(Again(src->next));
    int amount = (int)value;
    if (amount != 4 && (unsigned __int64)amount > 3)
        return 0;

    if (UsesOf(Tuple::FindDstRegInterf(t, Flags())->defNo)->count != 0)
        return 0;

    unsigned def = dst->defNo;
    unsigned i = 0;
    if (UsesOf(def)->count > 0) {
        unsigned short size;            // stored as volatile: the original keeps it in a word of the frame
        *(volatile unsigned short *)&size = t->type.size;
        do {
            void *sym = UsesAgain(def)->list[i].sym;
            Tuple *use = UsesAgain(def)->list[i].use;
            Tuple *name = *(Tuple **)sym;
            if (name->type.size > size)
                return 0;
            if (!name->singleUse)
                return 0;
            Tuple *head;
            Tuple *mem = Tuple::FindMemRef(use, name, &head);
            Tuple *index = mem->dst;
            if (index && mem->scale > 0)
                return 0;
            if (amount == 4 && !index)
                return 0;
            if (mem->src && index && mem->src->udLink == index->udLink)
                return 0;
            Tuple *result = use->dst;
            if (result && result->next) {
                Tuple *n = Again(result->next);
                if (Reg12Mask(n->kind) && n->symTuple->prev)
                    return 0;
            }
            i++;
        } while (i < CountAgain(def));
    }

    Tuple *srcDef = src->udLink;
    for (unsigned j = 0; j < CountAgain(def);) {
        void *sym = UsesAgain(def)->list[j].sym;
        Tuple *use = UsesAgain(def)->list[j].use;
        if (amount != 4)
            SsaRemoveAllUses(use);
        Tuple *leaf = use->dst;
        int pass = 0;
        for (;;) {
            for (; leaf; leaf = leaf->next) {
                if (!Reg56Mask(leaf->kind))
                    continue;
                IndexFlags flags = leaf->flags_1c;
                if ((flags.bits & 0xf) != 0 && leaf)       // the second half is always true; it keeps the test on the whole word
                    continue;
                Tuple *base = leaf->src;
                if (!(base && base->udLink == dst) && !(leaf->dst && leaf->dst->udLink == dst))
                    continue;
                switch (leaf->opcode) {
                case 0x4fe:
                    leaf->src = 0;
                    leaf->dst = base;
                    leaf->opcode = MapOpcode(0x501);
                    break;
                case 0x4ff:
                    if (base->udLink == dst) {
                        leaf->src = leaf->dst;
                        leaf->dst = base;
                    }
                    break;
                }
                if (amount == 4) {
                    flags.scale = 3;
                    leaf->flags_1c = flags;
                } else {
                    flags.scale = amount;
                    leaf->flags_1c = flags;
                    TupleType type = leaf->dst->type;
                    Tuple *r = Tuple::ReplaceSrc(use, leaf->dst, srcDef);
                    if (r->type.size != type.size) {
                        Tuple::ChangeLeafType(r, type);
                        r->reg = RegGetSubReg((tagSYM *)(tls_113f4 + r->reg->base->number * 0x64), type.size << 3, 0);
                        r->defKind = 0;
                        r->set_ssa_DefNo(0);
                        r->udLink = srcDef;
                    }
                }
            }
            if (pass++)
                break;
            leaf = use->src;
        }
        if (amount != 4)
            SsaAddAllUses(use);
        if (UsesAgain(def)->list[j].sym == sym)
            j++;
    }

    if (amount != 4) {
        Tuple *next = t->next;
        PpSsaTupRemove(t);
        *out = next->udLink;
    } else {
        t->opcode = MapOpcode(3);
        SsaRemoveAllUses(t);
        Tuple::ReplaceSrc(t, t->src->next, t->src);
        SsaAddAllUses(t);
        *out = t;
    }
    return 1;
}

__forceinline bool IsUnsignedWiden(unsigned op) { return op == 0x15c || op == 0x15b || op == 0x15d; }
__forceinline bool IsSignedWiden(unsigned op) { return op == 0x162 || op == 0x160 || op == 0x161; }

__forceinline int SetsCarry(Tuple *def)
{
    Tuple *dst;
    Tuple *from = PpSsaFindDef(def->src, &dst);
    if (from) {
        switch (from->opcode) {
        case 0x11f: case 0x123: case 0x124: case 0x126: case 0x2b2:
            return 1;
        }
    }
    return 0;
}

// @ 0x1007ff90 open 90% regalloc: carry set at the top gives the 0 in a frame slot from the start; with registers forced 20 instructions are left, all registers (dst in eax, defSize in eax) and the second shift of 1 for the kind masks; fit does not prove it
int __fastcall PpSsaTest(Tuple *t, Tuple **out)
{
    int carry = 0;
    if (tls_1073c == 1)
        return 0;

    Tuple *src = t->src;
    if (!IsReg(src))
        return 0;
    if (!IsReg(src->next))
        return 0;
    if (Again(Again(src->reg)->number) != Again(Again(src->next)->reg)->number)
        return 0;
    unsigned char kind = Again(src->kind);
    if (!Reg12Mask(kind) && !Reg56Mask(kind))
        return 0;
    if (Again(src->kind) == 1) {
        tagSYM *reg = Again(src->reg);
        if (reg && reg->kind == 1 && (RegAttrib[reg->number] & 4))
            return 0;
    }
    if (!src->udLink)
        return 0;

    Tuple *dst = t->dst;
    if (UsesOf(dst->defNo)->count != 1)
        return 0;
    Tuple *use = UsesOf(dst->defNo)->list[0].use;
    if (!use)
        return 0;

    Tuple *defDst;
    Tuple *def = PpSsaFindDef(src, &defDst);
    if (!def)
        return 0;

    if (OpcodeOf(def) == 0x75 || OpcodeOf(def) == 0xf7)
        carry = SetsCarry(def);
    if (!PpSsaNotUseCarryOverflow(t, dst, carry))
        return 0;

    unsigned char cc = CCPTupCondcode(use);
    int equality = 0;
    if (cc == 1 || cc == 2)
        equality = 1;

    int size = t->type.size;
    for (;;) {
        int line = t->field_2c;
        if (def->field_2c != line)
            return 0;
        int defSize = def->type.size;
        if (defSize != size) {
            if (defSize <= size || !equality)
                return 0;
            if (!SettingIsOne())
                return 0;
            if (def->opcode != 0x28a)
                return 0;
            Tuple *shifted = def->src;
            if (!IsIntConst(Again(shifted->next)))
                return 0;
            __int64 amount = ValueOf(Again(shifted->next));
            if ((__int64)(size << 3) + amount != (defSize << 3))
                return 0;
            size = defSize;
            break;
        }
        unsigned op = def->opcode;
        if (op != 0x13b) {
            if (!IsUnsignedWiden(op) && !(equality && IsSignedWiden(op)))
                break;
            size = SrcOf(def)->type.size;
        }
        def = PpSsaFindDef(SrcOf(def), &defDst);
        if (!def)
            return 0;
    }

    switch (OpcodeOf(def)) {
    case 3: case 0xa: case 0x75: case 0xf7: case 0x169: case 0x16d: case 0x29e: case 0x2b5:
        break;
    case 0x21a: case 0x288: case 0x28a: {
        Tuple *shifted = def->src;
        if (!IsIntConst(Again(shifted->next)))
            return 0;
        __int64 value = ValueOf(Again(shifted->next));
        int amount = (int)value;
        if (amount <= 0 || amount >= size << 3)
            return 0;
        if (amount != 1 && !SettingIsOne())
            return 0;
        break;
    }
    default:
        return 0;
    }

    if ((NextOf(SrcOf(def)) && Reg56Mask(NextOf(SrcOf(def))->kind))
        || ItfUseInRange(def->next, t->prev, defDst)
        || (NextOf(SrcOf(def)) && PpSsaDefInRange(def->next, t->prev, NextOf(SrcOf(def))))
        || UsesOf(Tuple::FindDstRegInterf(def, Flags())->defNo)->count != 0) {
        Tuple *end = t->prev->next;
        Tuple *next;
        for (Tuple *p = def->next; p != end; p = next) {
            next = p->next;
            if (!(p->flags & 1))
                continue;
            if (!Tuple::FindDstRegInterf(p, Flags()))
                continue;
            if (p->opcode != 0x2b5)
                return 0;
            Tuple *tested = p->src;
            if (!IsReg(tested) || !IsReg(tested->next))
                return 0;
            if (Again(Again(tested->reg)->number) != Again(Again(tested->next)->reg)->number)
                return 0;
            if (UsesOf(Tuple::FindDstRegInterf(def, Flags())->defNo)->count != 0)
                return 0;
            if (ItfUseOrDefInRange(def, p->prev, p->dst))
                return 0;
            if (ItfUseOrDefInRange(next, t->prev, p->dst))
                return 0;
            Tuple::MoveBefore(def, p);
        }
    } else {
        Tuple::MoveBefore(t, def);
    }

    Tuple *defFlags = Tuple::FindDstRegInterf(def, Flags());
    if (UsesOf(defFlags->defNo)->count != 0)
        return 0;
    PpSsaTupReplaceSpecificDst(def, defFlags, Tuple::FindDstRegInterf(t, Flags()));
    *out = t->next;
    PpSsaTupRemove(t);
    return 1;
}

__forceinline unsigned UseCount(Tuple *dst)
{
    char *state = tls_8;
    __assume(state != 0);
    return (*(SsaDefUses **)(state + 0x114c4))[dst->defNo].count;
}

__forceinline void NarrowDef(Tuple *def, Tuple *use, TupleType type)
{
    def->type = type;
    DstOf(def)->type = type;
    Tuple *dst = DstOf(def);
    dst->reg = use->reg = RegGetSubReg((tagSYM *)(tls_113f4 + dst->reg->base->number * 0x64), type.size << 3, 0);
    def->opcode = MapOpcode(0x13b);
}

// @ 0x1007ec40 open 93% regalloc: the size test and all loads are now the original's; left: the original keeps 1 in a frame slot from the start, isSigned in edi over the last tests and the first FixIval, and t->src in a local before the two RegGetSubRegIfCan calls (writing that local costs 1% in the plain build, helps with registers forced); needs conv:?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z=dead=3; fit does not prove it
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

    if (UsesOf(t->dst->defNo)->count != 1)
        return 0;
    switch (CCPTupCondcode(UsesOf(t->dst->defNo)->list[0].use)) {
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
        __int64 value = ValueOf(src1);
        if (value != Tuple::FixIval(ValueOf(src1), TupleType((TyBaseType)(isSigned ? 2 : 1), type.size, TY_ALIGN_DEFAULT)))
            return 0;
    }
    if (src2->kind == 7) {
        __int64 value = ValueOf(src2);
        if (value != Tuple::FixIval(ValueOf(src2), TupleType((TyBaseType)(isSigned ? 2 : 1), type.size, TY_ALIGN_DEFAULT)))
            return 0;
    }
    if (narrow) {
        if (!RegGetSubRegIfCan(t->src->reg, type.size, 0))
            return 0;
        if (!RegGetSubRegIfCan(t->src->next->reg, type.size, 0))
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
