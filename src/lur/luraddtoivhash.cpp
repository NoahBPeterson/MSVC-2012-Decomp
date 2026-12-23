// build: ltcg /Ob1
// Makes the new variable that stands for an induction variable and notes it in the loop's hash tables.
enum SR_Action { SR_0 };
struct tagSYM;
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
    unsigned short line;
    unsigned short field_22;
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
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    void set_ssa_DefNo(unsigned);
};
struct tagSYMLINK {
    char field_0[0x10];
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;             // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYMLINK *owner;              // 0x0c
    int field_10;
    int field_14;
    Tuple *def;                     // 0x18
    int field_1c;
    int number;                     // 0x20
    int field_24;
    int offset;                     // 0x28
    char field_2c[0xb];
    char field_37[0xd];
    unsigned char flags_44;         // 0x44
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
struct IVENTRY {
    Tuple *iv;
    unsigned defNo;
    SR_Action action;
    tagSYM *sym;
    IVENTRY *next;
};
struct IVRENAME {
    tagSYM *sym;
    unsigned owner;
    IVRENAME *next;
    SR_Action action;
};
struct LurThreadState {
    char field_0[0xf0dc];
    IVENTRY *entries[64];           // 0xf0dc
    IVRENAME *renames[64];          // 0xf1dc
    char field_f2dc[0x2200];
    unsigned lastDefNo;             // 0x114dc
};
__declspec(thread) LurThreadState tls_0;
char *getmem(unsigned pool, unsigned size);
tagSYM *LurFindInIvRenameHash(tagSYM *, SR_Action);
tagSYM *SymMakeTmpVar(TupleType);
void SymPromoteTmpvar(tagSYM *, int);
struct TupleFlags {
    char field_0[0x14];
    unsigned link : 2;
    unsigned defNo : 30;
    int prev;
    unsigned field_1c : 6;
    unsigned isAddress : 1;
};
__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value) { field_14 = (field_14 & 3) | (value << 2); }
// @ 0x1008f280 forced 0,1,3,5,6,2,4; frame align pad
Tuple *LurAddToIvHash(Tuple *iv, TupleType type, int isAddress, SR_Action action)
{
    Tuple *copy;
    if (In(iv->kind, 6) && iv->sym->def)
        copy = Tuple::MakeTmpReg(type);
    else {
        tagSYM *sym = LurFindInIvRenameHash(iv->sym, action);
        if (!sym) {
            sym = SymMakeTmpVar(type);
            SymPromoteTmpvar(sym, 1);
            unsigned hash = (unsigned)iv->sym->owner >> 3;
            IVRENAME *rename = (IVRENAME *)getmem(0x16, sizeof(IVRENAME));
            rename->sym = iv->sym;
            rename->owner = (unsigned)sym->owner;
            rename->action = action;
            hash &= 0x3f;
            IVRENAME **bucket = &tls_0.renames[hash];
            rename->next = *bucket;
            *bucket = rename;
        }
        copy = Tuple::MakeSym(0x4fc, type, sym);
    }
    tls_0.lastDefNo++;
    copy->set_ssa_DefNo(tls_0.lastDefNo);
    ((TupleFlags *)copy)->link = 2;
    ((TupleFlags *)copy)->isAddress = isAddress;
    unsigned defNo = ((TupleFlags *)iv)->defNo;
    IVENTRY *entry = (IVENTRY *)getmem(0x16, sizeof(IVENTRY));
    entry->defNo = defNo;
    entry->iv = copy;
    entry->sym = iv->sym;
    defNo &= 0x3f;
    entry->action = action;
    IVENTRY **bucket = &tls_0.entries[defNo];
    entry->next = *bucket;
    *bucket = entry;
    return copy;
}
