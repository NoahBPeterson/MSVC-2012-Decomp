// Puts a test before a use of a variable that calls the runtime check when the variable was never written.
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
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    int field_8;
    tagSYM *owner;
};
struct RTCFRAMEDESC {
    tagSYMBOL *symbol;
    Tuple *name;
    int field_8;
};
extern TupleType g_103e79c4;
extern TupleType g_103e79cc;
extern const char g_10016844[];
extern __declspec(thread) Tuple **tls_e0c0;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) unsigned tls_dca0;
tagSYMBOL *newlabel();
tagSYMBOL *libentry(const char *, int, unsigned long);
void PogoHandleLateIntrinsicBranch(Tuple *, int);
RTCFRAMEDESC *RtcFindOrCreateSymDesc(tagSYMBOL *);
// @ 0x1018fe00 forced 0,2,4/1,3
void RtcUninitUse(Tuple *t, int index, tagSYM *sym)
{
    Tuple *test = Tuple::MakeTmpCompare(0x53d, g_103e79c4, Tuple::MakeIntConst(g_103e79c4, 0), tls_e0c0[index], Tuple::InsertBefore, t);
    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple *branch = Tuple::MakeBranch(0x546, 2, label, test->dst, test, Tuple::InsertBefore, t);
    if (tls_1073c)
        PogoHandleLateIntrinsicBranch(branch, 1);
    tagSYM *owner = sym->owner;
    if (owner != sym)
        sym = owner;
    RTCFRAMEDESC *desc = RtcFindOrCreateSymDesc(sym->symbol);
    desc->field_8 = 0;
    Tuple *name = Tuple::MakeTmpUnary(0x50d, *(TupleType *)&tls_dca0, desc->name, Tuple::InsertBefore, t);
    tagSYMBOL *check = libentry(g_10016844, 0, 0);
    Tuple *call = Tuple::MakeCall(0x545, g_103e79cc, 0, Tuple::MakeCodeAddr(0x505, check), 0, Tuple::InsertBefore, t);
    Tuple::AppendSrc(call, name->dst);
    Tuple::InsertBefore(t, label);
}
