// build: /GS
// OpenMP lowering (omp.obj): a critical section becomes a call to the library's lock helper, fenced on both
// sides, and a matching unlock call after the end of the block. In a file of its own so that OmpMakeHelperCall
// stays a call.
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple;
struct tagSYMBOL;
struct tagSYM {
    TupleType type;
    char field_4[0x14];
    Tuple *def;                 // +0x18, the tuple that computes it
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    tagSYM *sym;                // +0x24
    int field_28;
    int field_2c;
    Tuple *src;                 // +0x30
    Tuple *dst;

    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeUserAddr(tagSYMBOL *sym);
    static Tuple *ChangeToCall(Tuple *, unsigned long, Tuple *, unsigned char);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short,
                                void (__fastcall *)(Tuple *, Tuple *), Tuple *);
};
struct tagBLKNEST {
    char field_0[0x10];
    Tuple *first, *last;
};
enum OMPHELPER_ENUM { EnterCritical = 4, LeaveCritical = 0x10 };
tagSYMBOL *OmpLibHelper(OMPHELPER_ENUM, unsigned long);
Tuple *OmpMakeHelperCall(OMPHELPER_ENUM, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
void OmpAddSymArg(Tuple *, tagSYM *);
Tuple *OmpFindNextInstr(Tuple *t);
tagBLKNEST *OtlGetBlkNestNode(Tuple *t);
extern TupleType g_103e81e0;

// @ 0x101d7f10 open 91% other: the dead opcode of MakeIntrinsic and the padded call of MakeUserAddr, as in OmpMakeHelperCall; with dead=0 only that pad and the registers it moves differ
Tuple *OmpDoCritical(Tuple *t)
{
    Tuple *next = OmpFindNextInstr(t);
    Tuple *end = OtlGetBlkNestNode(next)->last;
    tagSYM *lock = t->src->sym->def->src->sym;
    Tuple *call = Tuple::ChangeToCall(t, 0x545, Tuple::MakeUserAddr(OmpLibHelper(EnterCritical, 0)), 0);
    Tuple::MakeIntrinsic(0ul, g_103e81e0, 0, 0, 0, 0, 0, 0x218, Tuple::InsertBefore, call);
    Tuple::MakeIntrinsic(0ul, g_103e81e0, 0, 0, 0, 0, 0, 0x5f9, Tuple::InsertAfter, call);
    OmpAddSymArg(OmpMakeHelperCall(LeaveCritical, Tuple::InsertAfter, end), lock);
    return next;
}
