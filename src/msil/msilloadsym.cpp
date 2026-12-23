// Turns a loaded symbol into an extract of its own type and widens small integer values to four bytes.
enum tagMEMPOOL { MEMPOOL_DEFAULT };
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
enum TyBaseType { TYBT_NONE };
enum TyFEAlign { TYFEA_NONE };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType() {}
    TupleType(unsigned base, unsigned short size) { Init((TyBaseType)base, size, TYFEA_NONE); }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    unsigned Base() const { return bits >> 12 & 0x1f; }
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
    union { Tuple *prev; unsigned long token; };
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
    static Tuple *Copy(Tuple *, enum tagMEMPOOL);
    static void ChangeToExtract(Tuple *);
    void set_isGcPtrRef(unsigned char);
};
#pragma pack(push, 1)
struct tagRICH { char field_0[0x3b]; unsigned bits; };
#pragma pack(pop)
struct tagRICHREF { int field_0; tagRICH *rich; };
struct tagLOADSYM { unsigned type; int field_4; unsigned char field_8; unsigned char field_9; unsigned char flags; unsigned char field_b; tagRICHREF *ref; };
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
// @ 0x101fee20 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg _result$1 ecx
Tuple *MSILLoadSym(Tuple *link, Tuple *t, Tuple *where)
{
    Tuple::ChangeToExtract(t);
    t->type.bits = ((tagLOADSYM *)t->sym)->type;
    int kind = ((tagLOADSYM *)t->sym)->ref->rich->bits & 0x1f;
    if (kind == 0xc && kind == 0xc) {
        t->set_isGcPtrRef(1);
        ((tagLOADSYM *)t->sym)->flags |= 0x40;
    }
    Tuple *result = t;
    if (t->type.Size() < 4) {
        unsigned base = t->type.Base();
        if (base != 6 && base != 7) {
            Tuple *prev = where->prev;
            RdrAddCvts(&t, TupleType(base, 4), &prev);
            result = Tuple::Copy(t, MEMPOOL_DEFAULT);
        }
    }
    result->prev = link;
    return result;
}
