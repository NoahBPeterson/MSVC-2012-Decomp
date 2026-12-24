// build: ltcg
// Late SSA peepholes: a test of a register against itself, dropped when the instruction before sets the flags.
//
// The layouts are read off 17.00.61030. Linked by itself: the original's stack slots show that the link saw
// PpSsaFindDef (its body is repeated below) not keep its output pointer.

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
    __forceinline TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short type, TyFEAlign align) { Init(base, type, align); }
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
    static void __fastcall MoveBefore(Tuple *, Tuple *);
};

// The compiler's per-thread state. Defined here so that the file's own link gives it offset 0.
struct PeepState {
    char field_8[0x850 - 8];
    char *options;                  // 0x850
    char field_854[0x1073c - 0x854];
    int field_1073c;                // 0x1073c
    char field_10740[0x113f4 - 0x10740];
    char *regs;                     // 0x113f4
    char field_113f8[0x114cc - 0x113f8];
    SsaDefUses *uses;               // 0x114cc
};
struct ThreadBlock {
    char field_0[8];
    PeepState peeps;                // 0x08
};
__declspec(thread) ThreadBlock tls_0;

extern const unsigned long RegAttrib[];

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
int __fastcall PpSsaNotUseCarryOverflow(Tuple *, Tuple *, int);
unsigned char __fastcall CCPTupCondcode(Tuple *);
Tuple *__fastcall ItfUseInRange(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupReplaceSpecificDst(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall PpSsaDefInRange(Tuple *, Tuple *, Tuple *);

// Fields are read through accessors that assert the pointer: the originals load them again at each use.
#define READER(type, name, owner, field) \
    __forceinline type name(owner *p) { __assume(p != 0); return p->field; }
READER(tagSYM *, RegOf, Tuple, reg)
READER(Tuple *, NextOf, Tuple, next)
READER(Tuple *, SrcOf, Tuple, src)
READER(unsigned, OpcodeOf, Tuple, opcode)
__forceinline unsigned char KindOf(Tuple *p) { unsigned char kind = p->kind; __assume(p != 0); return kind; }
__forceinline __int64 ValueOf(Tuple *p) { __assume(p != 0); return p->value; }
__forceinline bool IsReg(Tuple *leaf)
{
    return KindOf(leaf) == 1 && RegOf(leaf) && RegOf(leaf)->kind == 1;
}
__forceinline bool IsIntConst(Tuple *leaf) { unsigned char kind = *(volatile unsigned char *)&leaf->kind; __assume(leaf != 0); return kind == 7; }
__forceinline SsaDefUses *UsesTable()
{
    PeepState *state = &tls_0.peeps;
    SsaDefUses *table = state->uses;
    __assume(state != 0);
    return table;
}
__forceinline SsaDefUses *UsesOf(unsigned def)
{
    SsaDefUses *table = tls_0.peeps.uses;
    __assume(table != 0);
    return &table[def];
}
// Fields the original loads once more although it has them already.
template<class T> __forceinline T Again(const T &field) { return *(const volatile T *)&field; }
// The word at +0x35c of the options block is 1.
__forceinline bool SettingIsOne() { unsigned short v = *(unsigned short *)(tls_0.peeps.options + 0x35c); return v == 1; }
__forceinline tagSYM *Flags() { return (tagSYM *)(tls_0.peeps.regs + 0x89e4); }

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

__forceinline bool IsUnsignedWiden(unsigned op) { return op == 0x15c || op == 0x15b || op == 0x15d; }
__forceinline bool IsSignedWiden(unsigned op) { return op == 0x162 || op == 0x160 || op == 0x161; }

// @ 0x1007ff90 forced 0,3,4,5,6,7,8,9,10,11,15,16,17,18,12,13,14,19,20,21,25,26,27,28,30,31,32,33,48,49,60,61,62,63,64,65,87,88,57,58,59,102,103,104,105,106,108,109,52,1,2,29,41,50,51~,110,111,112,113,114,107,34,35,36,42,22,23,24,38,39,40,45,46,47,37,115,116,93,94,95,96,97,66,67,75,68,80,82,83,90,72,73,69,70,76,77,84,89,78,79,71,74~,85,86,91,92,117,118,119,98,99,120,121,122,123,124,125,126,81~/100,101,43,44,53,54,55,56; speed off; conv ?PpSsaNotUseCarryOverflow@@YIHPAVTuple@@0H@Z dead=0; cse L14#1 off; cse L14#2 off; frame align pad; swap 198; prio t1327 last; prio t1379 64; counts entry=1000000 total=1000 fill L14#1=1/0 L63#1=1/9
int __fastcall PpSsaTest(Tuple *t, Tuple **out)
{
    int carry = 0;
    if (tls_0.peeps.field_1073c == 1)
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
    unsigned dstDef = dst->defNo;
    __assume(dstDef < 0x40000000);
    if (UsesTable()[dstDef].count != 1)
        return 0;
    Tuple *use = tls_0.peeps.uses[dstDef].list[0].use;
    if (!use)
        return 0;

    Tuple *defDst;
    Tuple *def = PpSsaFindDef(src, &defDst);
    if (!def)
        return 0;

    if (OpcodeOf(def) == 0x75 || OpcodeOf(def) == 0xf7) {
        Tuple *fromDst;
        Tuple *from = PpSsaFindDef(def->src, &fromDst);
        if (from) {
            switch (from->opcode) {
            case 0x11f: case 0x123: case 0x124: case 0x126: case 0x2b2:
                carry = 1;
                break;
            }
        }
    }
    if (!PpSsaNotUseCarryOverflow(t, dst, carry))
        return 0;

    unsigned char cc = CCPTupCondcode(use);
    int equality;
    if (cc == 1 || cc == 2)
        equality = 1;
    else
        equality = 0;

    int size = t->type.size;
    for (;;) {
        if (def->field_2c != t->field_2c)
            return 0;
        if (def->type.size != size) {
            int defSize = def->type.size;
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
        if (def)
            continue;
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
    unsigned flagsDef = defFlags->defNo;
    __assume(flagsDef < 0x40000000);
    if (UsesOf(flagsDef)->count != 0)
        return 0;
    PpSsaTupReplaceSpecificDst(def, defFlags, Tuple::FindDstRegInterf(t, Flags()));
    *out = t->next;
    PpSsaTupRemove(t);
    return 1;
}
