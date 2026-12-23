// Appends the function's dummy parameters as fresh user variables to the parameter list.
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
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
};
struct tagSYMBOL {
    int field_0;
    const char *name;
};
enum tagMEMPOOL { POOL_0 };
struct tagFUNC {
    char field_0[0x90];
    int dummyParams;
};
tagSYMBOL *newname(unsigned int, long, unsigned short, tagMEMPOOL, int, unsigned long);
long datalloc(tagSYMBOL *);
tagSYM *SymMakeUserVar(tagSYMBOL *);
extern TupleType g_103fa808;
static __forceinline unsigned &LeafFlags(Tuple *t)
{
    return *(unsigned *)&t->block;
}
// @ 0x1008fb20 forced 0,1,2,3,5,6,4
void MdmAddDummyParams(tagFUNC *func, Tuple *params, Tuple *last)
{
    int count = func->dummyParams;
    while (count) {
        count--;
        tagSYMBOL *sym = newname(1, 8, 3, POOL_0, 4, 0);
        sym->name = "";
        datalloc(sym);
        Tuple *var = Tuple::MakeSym(0x4fc, g_103fa808, SymMakeUserVar(sym));
        if (last)
            last->next = var;
        else
            params->field_2c = (int)var;
        LeafFlags(var) |= 0x40;
        last = var;
    }
}
