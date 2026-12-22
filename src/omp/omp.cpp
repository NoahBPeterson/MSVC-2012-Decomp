// OpenMP lowering. Functions whose source is still being worked out are kept here
// as open stubs; each is named by its address until its signature is settled.


// @ 0x101d7b70 open other: TLS helper table and MakeDataAddr chain not yet reproduced
void sub_101d7b70() {}

// @ 0x101d8b30 open other: switch over the reduction kind not yet reproduced
void sub_101d8b30() {}

// @ 0x101d9890 open other: MakeCall/MakeIntrinsic sequence not yet reproduced
void sub_101d9890() {}

// @ 0x101d9680 open other: alloca/sprintf_s/newname name construction not yet reproduced
void sub_101d9680() {}

// @ 0x101d7c20 open other: atomic kind lookup through g_1001cc68 not yet reproduced
void sub_101d7c20() {}

// @ 0x101d7f10 open other: critical-section helper sequence not yet reproduced
void sub_101d7f10() {}

// @ 0x101d8600 open other: master/branch helper sequence not yet reproduced
void sub_101d8600() {}

// @ 0x101d9720 open other: metadata builder (WvmEncodeOmpArg/IMeta...) not yet reproduced
void sub_101d9720() {}

// @ 0x101d9920 open other: except/question construction not yet reproduced
void sub_101d9920() {}

// @ 0x101da850 open other: OmpTransform dispatch loop not yet reproduced
void sub_101da850() {}

// @ 0x101d7fc0 open other: flush loop and TLS pogo flag not yet reproduced
void sub_101d7fc0() {}

// @ 0x101d8bc0 open other: sections switch construction not yet reproduced
void sub_101d8bc0() {}

// @ 0x101d7cf0 open other: copyin expression rewrite not yet reproduced
void sub_101d7cf0() {}

// @ 0x101d8dd0 open other: single construct helper sequence not yet reproduced
void sub_101d8dd0() {}

// @ 0x101da4d0 open other: static schedule (no chunk size) expression tree not yet reproduced
void sub_101da4d0() {}

// @ 0x101d8710 open other: outline/parallel expression tree not yet reproduced
void sub_101d8710() {}

// @ 0x101da080 open other: static schedule (chunk size one) expression tree not yet reproduced
void sub_101da080() {}

// @ 0x101d81b0 open other: loop scheduling dispatch not yet reproduced
void sub_101d81b0() {}

// @ 0x101d90c0 open other: dynamic schedule expression tree not yet reproduced
void sub_101d90c0() {}

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYMBOL;
class Tuple;
struct tagSYM {
    TupleType type;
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
    union { int field_24; tagSYM *sym; };
    tagSYM *locals;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeSymSimple(tagSYM *sym);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *,
                                 void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *,
                                void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *,
                             void (__fastcall *)(Tuple *, Tuple *), Tuple *);
};
struct SymList { tagSYM *next; };
struct tagBLKNEST {
    char field_0[0x10];
    Tuple *first, *last;
};
enum tagMEMPOOL { PoolZero };
enum OMPHELPER_ENUM { StaticEnd = 11, Static32, Static64 };
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
tagSYMBOL *newlabel();
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYMBOL *OmpLibHelper(OMPHELPER_ENUM, unsigned long);
Tuple *OmpMakeHelperCall(OMPHELPER_ENUM, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
void OmpAddSymAddrArg(Tuple *, tagSYM *);
void OmpAddSymArg(Tuple *, tagSYM *);
void OmpAddIntConstArg(Tuple *, TupleType, __int64);
Tuple *OmpMakeInnerLoopAssume(unsigned char, tagSYM *, tagSYM *);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
extern __declspec(thread) tagSYM *tls_108c0;
extern __declspec(thread) int tls_dcf4;
extern int FWvmSafe;

static __forceinline tagSYM *scheduleTemp(int size)
{
    return SymMakeUserVar(newname(1, size, 1, PoolZero, 4, 0));
}

// @ 0x101d9a50 open 90% frame: aligned frame and temporary homes differ
void __fastcall OmpStaticSchedule(unsigned char cond, tagBLKNEST *nest, Tuple *start,
                                  Tuple *test, Tuple *step, Tuple *body, tagBLKNEST *inner,
                                  Tuple *end, tagSYM *index, tagSYM *initial, tagSYM *limit,
                                  tagSYM *increment, tagSYM *chunk, __int64 chunkSize,
                                  int size, int convert)
{
    tls_108c0 = 0;
    tagSYM *count = scheduleTemp(size);
    tagSYM *temps = tls_108c0;
    tagSYM *lower = scheduleTemp(size);
    tagSYM *upper = scheduleTemp(size);
    tagSYM *stride = scheduleTemp(size);
    tagSYM *bound = scheduleTemp(size);

    ((SymList *)temps)->next = nest->first->locals;
    nest->first->locals = tls_108c0;
    nest->last->locals = tls_108c0;
    OMPHELPER_ENUM helper = (OMPHELPER_ENUM)(Static32 + (size != 4));
    OmpLibHelper(helper, 0x8000000);
    Tuple *call = OmpMakeHelperCall(helper, Tuple::InsertBefore, start);
    OmpAddSymAddrArg(call, bound);
    OmpAddSymAddrArg(call, stride);
    OmpAddSymAddrArg(call, upper);
    OmpAddSymAddrArg(call, lower);
    OmpAddSymAddrArg(call, count);
    if (chunk)
        OmpAddSymArg(call, chunk);
    else
        OmpAddIntConstArg(call, count->type, chunkSize);
    OmpAddSymArg(call, increment);
    OmpAddSymArg(call, limit);
    OmpAddSymArg(call, initial);
    Tuple *finish = OmpMakeHelperCall(StaticEnd, Tuple::InsertBefore, end);

    Tuple *loop = Tuple::MakeLabel(newlabel());
    Tuple *done = Tuple::MakeLabel(newlabel());
    Tuple::InsertBefore(step, loop);
    Tuple *value = Tuple::MakeTmpCompare(0x53d, count->type, Tuple::MakeSymSimple(count),
                                      Tuple::MakeIntConst(count->type, 0), Tuple::InsertAfter, loop);
    Tuple::MakeBranch(0x546, 1, done, value->dst, value, Tuple::InsertAfter, value);

    Tuple *ready = Tuple::MakeLabel(newlabel());
    Tuple::InsertBefore(step, ready);
    value = Tuple::MakeTmpCompare(0x53d, lower->type, Tuple::MakeSymSimple(lower),
                                Tuple::MakeSymSimple(bound), Tuple::InsertBefore, ready);
    value = Tuple::MakeBranch(0x546, 2, ready, value->dst, value, Tuple::InsertAfter, value);
    Tuple::MakeUnary(0x510, upper->type, Tuple::MakeSymSimple(upper),
                     Tuple::MakeSymSimple(limit), Tuple::InsertAfter, value);

    value = Tuple::MakeTmpBinary(0x52c, upper->type, Tuple::MakeSymSimple(upper),
                                     Tuple::MakeSymSimple(stride), Tuple::InsertBefore, finish);
    Tuple::MakeUnary(0x510, upper->type, Tuple::MakeSymSimple(upper), value->dst, Tuple::InsertAfter, value);
    value = Tuple::MakeTmpBinary(0x52c, lower->type, Tuple::MakeSymSimple(lower),
                                Tuple::MakeSymSimple(stride), Tuple::InsertBefore, finish);
    Tuple::MakeUnary(0x510, lower->type, Tuple::MakeSymSimple(lower), value->dst, Tuple::InsertAfter, value);
    value = Tuple::MakeTmpBinary(0x52d, count->type, Tuple::MakeSymSimple(count),
                                     Tuple::MakeIntConst(count->type, 1), Tuple::InsertBefore, finish);
    Tuple::MakeUnary(0x510, count->type, Tuple::MakeSymSimple(count), value->dst, Tuple::InsertAfter, value);
    Tuple::MakeBranch(0x547, 0, loop, 0, 0, Tuple::InsertBefore, finish);
    Tuple::InsertBefore(finish, done);

    Tuple *where = step->prev;
    value = Tuple::MakeSymSimple(lower);
    if (convert)
        RdrAddCvts(&value, index->type, &where);
    Tuple::MakeUnary(0x510, index->type, Tuple::MakeSymSimple(index), value, Tuple::InsertAfter, where);
    value = Tuple::MakeBranch(0x547, 0, test, 0, 0, Tuple::InsertBefore, step);
    if (tls_dcf4 && !FWvmSafe && !convert)
        Tuple::InsertBefore(value, OmpMakeInnerLoopAssume(cond, index, upper));

    where = step;
    value = Tuple::MakeSymSimple(increment);
    if (convert)
        RdrAddCvts(&value, index->type, &where);
    value = Tuple::MakeTmpBinary(cond == 4 ? 0x52c : 0x52d, index->type, Tuple::MakeSymSimple(index),
                                value, Tuple::InsertAfter, where);
    Tuple::MakeUnary(0x510, index->type, Tuple::MakeSymSimple(index), value->dst, Tuple::InsertAfter, value);
    where = test;
    value = Tuple::MakeSymSimple(index);
    if (convert)
        RdrAddCvts(&value, upper->type, &where);
    value = Tuple::MakeTmpCompare(0x53d, upper->type, value, Tuple::MakeSymSimple(upper),
                                Tuple::InsertAfter, where);
    Tuple::MakeBranch(0x546, cond, body, value->dst, value, Tuple::InsertAfter, value);
    Tuple::MakeBranch(0x547, 0, step, 0, 0, Tuple::InsertBefore, body);

    if (inner) {
        Tuple *skip = Tuple::MakeLabel(newlabel());
        Tuple::InsertAfter(inner->last, skip);
        value = Tuple::MakeTmpCompare(0x53d, upper->type, Tuple::MakeSymSimple(upper),
                                    Tuple::MakeSymSimple(limit), Tuple::InsertBefore, inner->first);
        Tuple::MakeBranch(0x546, 2, skip, value->dst, value, Tuple::InsertAfter, value);
        Tuple::MakeBranch(0x547, 0, done, 0, 0, Tuple::InsertBefore, inner->last);
    }
}
