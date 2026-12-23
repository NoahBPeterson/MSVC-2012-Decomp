// Makes the tuple that reports a failed indirect-call check: a library call, or a trap intrinsic.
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
    static Tuple *Copy(Tuple *, enum tagMEMPOOL);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
};
struct tagMOD;
struct TLSSTATE { char field_0[0x848]; tagMOD *module; };
extern __declspec(thread) TLSSTATE tls_8;
enum tagMEMPOOL { POOL_0 };
struct tagMOD { char field_0[0x398]; unsigned flags; };
extern TupleType g_103e79a8;
extern const char g_10027d4c[];
tagSYMBOL *libentry(const char *, int, unsigned long);
// @ 0x101c7010 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0
Tuple *IndirectCallCheckFailInstruction(Tuple *t, Tuple *where)
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    Tuple *result;
    if ((state->module->flags & 0x78000000) == 0x18000000) {
        tagSYMBOL *lib = libentry(g_10027d4c, 0, 0);
        Tuple *code = Tuple::MakeCodeAddr(0x505, lib);
        Tuple *call = Tuple::MakeCall(0x545, g_103e79a8, 0, code, 4, Tuple::InsertBefore, where);
        result = Tuple::MakeTmpUnary(0x50d, t->type, Tuple::Copy(t, POOL_0), Tuple::InsertBefore, call);
        Tuple::AppendSrc(call, result->dst);
    } else
        result = Tuple::MakeIntrinsic(0, g_103e79a8, 0, 0, 0, 0, 0, 0x21f, Tuple::InsertBefore, where);
    return result;
}
