// Whether a symbol is reached through an address because it is a managed value type.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    unsigned state : 2;
    unsigned number : 30;
    Tuple *def;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    void __thiscall set_ssa_DefNo(unsigned);
};
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
struct tagSYM {
    TupleType type;
    struct tagSYMBOL *symbol;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *owner;
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24[4];
    int field_34;
    struct tagPAS *members;
    int field_3c[2];
    unsigned char field_44;
    char field_45[15];
    tagSYMBOL *type_symbol;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmMbRequiresIndir;
unsigned char WvmTypeIsSmallMbEquivBase(TupleType, tagSYM *);
static __forceinline int IsManaged(TupleType type)
{
    unsigned base = type.bits >> 12 & 0x1f;
    return base == 6 || base == 7;
}
static __forceinline int NeedsAddress(tagSYM *sym, tagSYMBOL *symbol)
{
    if (sym != sym->owner && !WvmTypeIsSmallMbEquivBase(sym->type, sym))
        return 1;
    if (!IsManaged(sym->type) && symbol && (symbol->bits & 0x1f) == 6)
        return 1;
    if (FWvmMbRequiresIndir.value && IsManaged(sym->owner->type))
        return 1;
    return 0;
}
static __forceinline unsigned BaseOf(tagSYMBOL *symbol)
{
    unsigned base = symbol->bits & 0x1f;
    __assume(base <= 0x1e);
    return base;
}
static __forceinline int NeedsAddressFirst(tagSYM *sym, tagSYMBOL *symbol)
{
    if (sym != sym->owner && !WvmTypeIsSmallMbEquivBase(sym->type, sym))
        return 1;
    if (!IsManaged(sym->type) && symbol && BaseOf(symbol) == 6)
        return 1;
    if (FWvmMbRequiresIndir.value && IsManaged(sym->owner->type))
        return 1;
    return 0;
}
// @ 0x100ebd40 forced 0,4,5,7,8,9,10,11,15,16,17,18,19,32,33,1,2,3,20,21,22,23,14/6~,12,13~,24,25,26,27,28,29,30,31~
unsigned char WvmSymRequiresIndir(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->owner->symbol;
    unsigned char kind = sym->kind;
    if ((kind == 4 || kind == 5 || kind == 3 || kind == 6) && !sym->def) {
        if (NeedsAddressFirst(sym, symbol))
            return 1;
        if (!sym->owner->next && sym->field_9 & 0x80)
            return 1;
    }
    if (symbol && (sym->kind == 7 || sym->kind == 8)) {
        if (symbol->flags & 0x1000000) {
            if (symbol->field_3f & 0x20)
                return 1;
            if (sym->owner != sym)
                return 1;
        } else if (NeedsAddress(sym, symbol))
            return 1;
    }
    return 0;
}
