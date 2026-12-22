// build: ltcg /Ob1
// Assigns the known values of the globals in a set at the entry of a function.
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
    int field_14;
    Tuple *prev;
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
    static Tuple *FindNext(Tuple *, unsigned char);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static void InsertListAfter(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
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
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagBLOCK **blocks;
};
struct tagBV;
struct tagSYMTAB;
extern tagSYMTAB g_103e4e58;
extern const unsigned long SymExtractOpcode[];
unsigned long SbvNext(tagBV *);
tagSYMBOL *symtablook(tagSYMTAB *, unsigned long);
tagSYM *SymMakeUserVar(tagSYMBOL *);
Tuple *WpaConstructGlobInitValue(tagFUNC *, tagSYM *);
// @ 0x1012ce20 forced 0,1,3,5,14,6,7,8,9,11,12,13,10,15,4/2
// Finds the next tuple of a kind.
__declspec(noinline) Tuple *Tuple::FindNext(Tuple *t, unsigned char kind)
{
    t = t->next;
    while (t && t->kind != kind)
        t = t->next;
    return t;
}
void WpaGenEntryPointConstGlobInfoUse(tagFUNC *func, tagBV *globals)
{
    Tuple *entry = Tuple::FindNext((*func->blocks)->first, 0x17);
    Tuple *where = Tuple::FindNext(entry, 0x16);
    while (where) {
        if (where->opcode == 0x598)
            break;
        where = Tuple::FindNext(where, 0x16);
    }
    if (!where)
        where = entry;
    for (unsigned long n = SbvNext(globals); n != -1; n = SbvNext(0)) {
        tagSYMBOL *symbol = symtablook(&g_103e4e58, n);
        tagSYM *sym = SymMakeUserVar(symbol);
        if (symbol->storage == 1 && ((symbol->bits & 0x1f) == 3 || (symbol->bits & 0x1f) == 4 || (symbol->bits & 0x1f) == 0xc))
            sym->field_b |= 0x20;
        Tuple *value = WpaConstructGlobInitValue(func, sym);
        if (value)
            Tuple::MakeUnary(0x510, sym->type, Tuple::MakeSym(SymExtractOpcode[sym->kind], sym->type, sym), value,
                             Tuple::InsertAfter, where);
    }
}
