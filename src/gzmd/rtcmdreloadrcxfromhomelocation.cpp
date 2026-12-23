// Reloads rcx from its home slot in the frame, after the given tuple.
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};
struct tagSYM {
    char field_0[0x20];
    unsigned number;                // 0x20
    char field_24[0x40];
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;                 // 0x10
    char field_14[0x18];
    Tuple *home;                    // 0x2c
    static Tuple *FindNext(Tuple *, unsigned char);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *head;                    // 0x1c
};
struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;              // 0x08
    char field_c[0x64];
    long frame;                     // 0x70
    char field_74[0x70];
    unsigned field_e4;
    unsigned field_e8;
};
struct TLS0 {
    char field_0[0x113f4];
    tagSYM *regs;                   // 0x113f4
    char field_113f8[0x56c];
    int homeIndex;                  // 0x11964
};
extern __declspec(thread) TLS0 tls_0;
extern TupleType g_103fa6dc;
tagSYM *RegGetSubReg(tagSYM *, int, int);
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
// @ 0x10197040 forced 0,2,3,4,5,7,9,8,1/6
Tuple *RtcMDReloadRCXFromHomeLocation(tagFUNC *f, Tuple *at)
{
    Tuple *entry = Tuple::FindNext((*f->blocks)->head, 0x17);
    TupleType pointer = g_103fa6dc;
    TupleType type;
    if (f->field_e4 & 0x80000)
        type = pointer;
    else {
        Tuple *home = entry->home;
        if (!home || !In(home->type.bits >> 12 & 0x1f, 0x1e))
            return at;
        type = home->type;
    }
    long offset = f->frame + tls_0.homeIndex * 8 + 8;
    if ((f->field_e4 & 0x1000) || (f->field_e8 & 0x100))
        offset += 8;
    unsigned long number = RegGetSubReg(&tls_0.regs[2], (type.bits & 0xfff) * 8, 0)->number;
    return Tuple::MakeUnary(0x13b, type, Tuple::MakePhysReg(number, type),
                            Tuple::MakeIndir(0x4fe, type, 0, offset, Tuple::MakePhysReg(5, pointer), 0, 1, 0xff),
                            Tuple::InsertAfter, at);
}
