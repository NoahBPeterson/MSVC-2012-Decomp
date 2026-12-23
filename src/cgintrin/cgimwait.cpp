// Expands mwait with its two operands in their fixed registers.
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
    static Tuple *MakeMultiSrc(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
struct TLSSTATE {
    char field_0[0xdc98];
    TupleType pointerType;
};
extern __declspec(thread) TLSSTATE tls_8;
extern TupleType g_103fa5e4;
Tuple *CgiLoadPrecolored(unsigned long, TupleType, Tuple *, Tuple *);
void CgiTransferPAS(Tuple *, Tuple *);
// @ 0x1024da40 forced conv ?MakeMultiSrc@Tuple@@SIPAV1@KVTupleType@@PAV1@1111P6IX11@Z1@Z dead=5,6,7
Tuple *CgiMwait(Tuple *t, Tuple **const args)
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    Tuple *hints = CgiLoadPrecolored(2, state->pointerType, args[0], t);
    Tuple *extensions = CgiLoadPrecolored(1, g_103fa5e4, args[1], t);
    Tuple *instr = Tuple::MakeMultiSrc(0x168, g_103fa5e4, hints, extensions, 0, 0, 0, 0, t);
    CgiTransferPAS(instr, t);
    return instr;
}
