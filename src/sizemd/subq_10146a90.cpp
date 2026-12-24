// build: /O2
enum TyBaseType { TY_BASE_1 = 1 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class Tuple;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short size() const { return (unsigned short)(bits & 0xfff); }
    static __forceinline TupleType Make(TyBaseType base, unsigned short size)
    {
        TupleType type;
        type.Init(base, size, TY_ALIGN_DEFAULT);
        return type;
    }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

struct tagSYM;
struct tagSYMLINK { char field_0[0x10]; int field_10; };
struct tagSYM {
    char field_0[0xc];
    tagSYMLINK *owner;             // 0x0c
    int field_10;                 // 0x10
    int lifetime;                 // 0x14
    Tuple *def;                   // 0x18
};

class Tuple {
public:
    void *vtable;                 // 0x00
    Tuple *next;                  // 0x04
    int opcode;                   // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;        // 0x0e
    unsigned char condition;      // 0x0f
    TupleType type;               // 0x10
    int field_14;                 // 0x14
    Tuple *prev;                  // 0x18
    void *block;                  // 0x1c
    unsigned short line;          // 0x20
    unsigned short field_22;      // 0x22
    union { int field_24; tagSYM *sym; };   // 0x24
    union { int field_28; void *reg; };      // 0x28
    union { int field_2c; void *indirectSym; };  // 0x2c
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void InsertBefore(Tuple *where, Tuple *t);
};

struct tagFUNC {
    char field_0[0x48];
    unsigned firstLine;           // 0x48
};
extern __declspec(thread) unsigned tls_dcb0;   // the line in the source file
extern __declspec(thread) unsigned tls_dcbc;   // the line in the function
extern __declspec(thread) tagFUNC *tls_dccc;

Tuple *__fastcall SzoRetypeLeaf(Tuple *t, TupleType type, int);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);

static __forceinline bool IsFloat(const Tuple &t) { return (t.type.bits & 0x1f000) == 0x5000; }
static __forceinline bool FitsByte(const Tuple *leaf)
{
    int value = leaf->field_28;
    return (signed char)value == value;
}

// @ 0x10146a90 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; frame align pad; counts entry=1000 fill L18#1=20/1 L16#1=1/50 L7#1=1/99 L7#2=99/1 L9#2=1/99 L9#3=99/1 L5#1=1/3 L5#2=3/1 L5#4=10/1 L9#1=1/3 L49#1=1/0 L13#1=1/5 L5#7=0/1 L5#3=3/1 v@1=1:900,2:30,4:60,8:10; spill _next$1; reg _next$1#2 eax; slot _result$1$2876 -4; slot _reg$1$2882 -8; slot _t$1$2875 -12; slot $T2797 -16; slot _def$1$2883 -20; slot _next$1$2879 -24
// Widens the 2-byte immediates of an instruction: each goes into a 4-byte register first.
Tuple *__fastcall SmdWidenImmediate(Tuple *t)
{
    Tuple *result = 0;
    unsigned char kind = t->kind;
    if (kind >= 0xd && (kind >= 0x10 || kind < 0xe)
        && (kind == 0x11 || kind == 0xd || (kind >= 0x10 && kind <= 0x1b)))
        return 0;
    if (IsFloat(*t) || t->type.size() > 8)
        return 0;
    if (t->src && (t->src->type.size() > 8 || IsFloat(*t->src)))
        return 0;
    unsigned short line = t->line;
    tls_dcbc = line;
    if (t->line)
        tls_dcb0 = t->line + tls_dccc->firstLine;
    Tuple *next;
    for (Tuple *leaf = t->src; leaf; leaf = next) {
        next = leaf->next;
        if (leaf->kind != 7 || leaf->type.size() != 2)
            continue;
        // An immediate that the instruction can hold as one byte stays.
        unsigned opcode = t->opcode;
        switch (opcode) {
        case 0x52c:
        case 0x52e:
        case 0x531:
        case 0x532:
        case 0x533:
            if (FitsByte(leaf))
                continue;
            break;
        case 0x52d:
        case 0x53d:
            if (leaf == t->src->next && FitsByte(leaf))
                continue;
            break;
        case 0x530:
        case 0x537:
            if (leaf == t->src->next)
                continue;
            break;
        }
        TupleType old = leaf->type;
        TupleType type;
        type = TupleType::Make((TyBaseType)old.BaseType(), 4);
        Tuple *reg = Tuple::MakeTmpReg(type);
        SzoRetypeLeaf(leaf, type, 0);
        Tuple *def = Tuple::MakeUnary(0x510, type, reg, leaf, Tuple::InsertBefore, t);
        tagSYM *sym = reg->sym;
        if (sym->owner->field_10)
            SymSetSyDef(sym, def);
        else
            sym->def = def;
        Tuple *copy = Tuple::Copy(reg, MEMPOOL_DEFAULT);
        SzoRetypeLeaf(copy, old, 0);
        Tuple::ReplaceSrc(t, leaf, copy);
        if (!result)
            result = def;
    }
    return result;
}
