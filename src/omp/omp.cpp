// build: /GS
// OpenMP lowering. Functions whose source is still being worked out are kept here
// as open stubs; each is named by its address until its signature is settled.


// @ 0x101d7f10 open other: critical-section helper sequence not yet reproduced
void sub_101d7f10() {}

// @ 0x101da850 open other: OmpTransform dispatch loop not yet reproduced
void sub_101da850() {}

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

class Tuple;
struct tagSYMBOL {
    char field_0[4];
    char *name;
    char field_8[0x2d];
    unsigned char field_35;
};
struct tagSYM {
    TupleType type;
    char field_4[4];
    unsigned char storage;
    char field_9[2];
    unsigned char flags;
    char field_c[12];
    Tuple *def; // the tuple that computes it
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
    union {
        struct { tagSYM *locals; int field_2c; };
        __int64 value;
    };
    Tuple *src;
    Tuple *dst;

    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void Remove(Tuple *t, int flags);
    static void RemoveSrc(Tuple *t, Tuple *leaf);
    static Tuple *InsertSrc2(Tuple *t, Tuple *leaf);
    static Tuple *UseLeaf(Tuple *t);
    static Tuple *MakeDataAddr(unsigned long opcode, tagSYM *sym);
    static Tuple *MakeUserAddr(tagSYMBOL *sym);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char,
                           void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *ChangeToCall(Tuple *, unsigned long, Tuple *, unsigned char);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short,
                                void (__fastcall *)(Tuple *, Tuple *), Tuple *);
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
// The state of the thread, reached through a pointer to its offset 8.
struct ThreadState {
    char field_0[0xdc98];
    TupleType addressType;
};
extern __declspec(thread) char tls_8[];
extern int g_103f99a4; // FWvmSafe

static __forceinline void SetLocals(Tuple *t, tagSYM *locals)
{
    t->locals = locals;
}

static __forceinline tagSYM *scheduleTemp(int size)
{
    return SymMakeUserVar(newname(1, size, 1, PoolZero, 4, 0));
}

// @ 0x101d9a50 forced frame align on; reg s1174 ecx; reg s1175 eax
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
    SetLocals(nest->first, tls_108c0);
    SetLocals(nest->last, tls_108c0);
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
    if (tls_dcf4 && !g_103f99a4 && !convert)
        Tuple::InsertBefore(value, OmpMakeInnerLoopAssume(cond, index, upper));

    where = step;
    value = Tuple::MakeSymSimple(increment);
    if (convert)
        RdrAddCvts(&value, index->type, &where);
    unsigned long opcode = cond == 4 ? 0x52c : 0x52d;
    value = Tuple::MakeTmpBinary(opcode, index->type, Tuple::MakeSymSimple(index),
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

extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *, unsigned, const char *, ...);
extern "C" void *__cdecl _alloca(unsigned);
extern "C" unsigned __cdecl strlen(const char *);
extern "C" long __cdecl _InterlockedIncrement(volatile long *);
#pragma intrinsic(_alloca, strlen, _InterlockedIncrement)
char *pstrdup(const char *, tagMEMPOOL);

struct tagOMPHELPER {
    const char *name;
    const char *managedName;
    unsigned char fenced; // the call stands between two memory fences
    unsigned char isMetadata;
    char field_a[14];
};
extern const tagOMPHELPER OmpHelperArray[];
extern const unsigned long SymExtractOpcode[];
extern const OMPHELPER_ENUM g_1001cc68[][2];    // atomic update of a float: by operator, double
extern const OMPHELPER_ENUM g_1001cb48[][2][4]; // of an integer: by operator, unsigned, log2 of the size
extern volatile long g_103e81d8;               // numbers the call symbols
extern TupleType g_103e81e0;

// The kind of a reduction or an atomic update: its size and base type in the low byte, the operator above.
static __forceinline unsigned KindOf(Tuple *t)
{
    __assume(t != 0);
    return (unsigned)t->value;
}

// @ 0x101d7b70 forced frame align pad
void OmpAddSymAddrArg(Tuple *t, tagSYM *sym)
{
    ThreadState *state = (ThreadState *)tls_8;
    Tuple *address = Tuple::MakeTmpUnary(0x50d, state->addressType, Tuple::MakeDataAddr(SymExtractOpcode[sym->storage], sym),
                                         Tuple::InsertBefore, t);
    address->dst->sym->flags |= 0x20;
    Tuple::InsertSrc2(t, Tuple::UseLeaf(address->dst));
}

static __forceinline int Log2(unsigned size)
{
    int log2 = 0;
    while (size >>= 1)
        ++log2;
    return log2;
}

// @ 0x101d7c20 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?MakeUserAddr@Tuple@@SIPAV1@PAUtagSYMBOL@@@Z align; frame align pad
Tuple *OmpDoAtomic(Tuple *t)
{
    Tuple *next = t->next;
    Tuple *leaf = t->src;
    Tuple *def = leaf->sym->def;
    unsigned kind = KindOf(def->src);
    Tuple::RemoveSrc(t, leaf);
    Tuple::Remove(def, 0);
    unsigned base = kind & 0x60;
    int op = kind & 0xf00;
    unsigned size = kind & 0x1f;
    OMPHELPER_ENUM helper;
    if (base == 0x40) {
        helper = g_1001cc68[op >> 8][size == 8];
    } else {
        int isUnsigned = base == 0x20;
        helper = g_1001cb48[op >> 8][isUnsigned][Log2(size)];
    }
    Tuple::ChangeToCall(t, 0x545, Tuple::MakeUserAddr(OmpLibHelper(helper, 0)), 0);
    return next;
}

// @ 0x101d8b30 forced conv ?MakeUserAddr@Tuple@@SIPAV1@PAUtagSYMBOL@@@Z align; frame align pad
Tuple *OmpDoReduction(Tuple *t)
{
    OMPHELPER_ENUM helper;
    unsigned kind = (unsigned)t->src->sym->def->src->value;
    __assume(kind != 0);
    switch ((unsigned char)kind) {
    case 1: helper = (OMPHELPER_ENUM)0x16; break;
    case 2: helper = (OMPHELPER_ENUM)0x17; break;
    case 4: helper = (OMPHELPER_ENUM)0x18; break;
    case 8: helper = (OMPHELPER_ENUM)0x19; break;
    case 0x21: helper = (OMPHELPER_ENUM)0x1a; break;
    case 0x22: helper = (OMPHELPER_ENUM)0x1b; break;
    case 0x24: helper = (OMPHELPER_ENUM)0x1c; break;
    case 0x28: helper = (OMPHELPER_ENUM)0x1d; break;
    case 0x44: helper = (OMPHELPER_ENUM)0x1e; break;
    case 0x48: helper = (OMPHELPER_ENUM)0x1f; break;
    default: __assume(0);
    }
    return Tuple::ChangeToCall(t, 0x545, Tuple::MakeUserAddr(OmpLibHelper(helper, 0)), 0);
}

// @ 0x101d9680 exact
tagSYMBOL *OmpGetCallSymbolInfo(OMPHELPER_ENUM helper)
{
    unsigned size = strlen(OmpHelperArray[helper].name) + 0x19;
    char *text = (char *)_alloca(size);
    sprintf_s(text, size, "%s%s$%d", "$VarArgs$", OmpHelperArray[helper].name, _InterlockedIncrement(&g_103e81d8));
    tagSYMBOL *sym = newname(3, 4, 2, (tagMEMPOOL)4, 1, 0);
    sym->field_35 = 0;
    sym->name = pstrdup(text, (tagMEMPOOL)4);
    return sym;
}

// @ 0x101d9890 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; conv ?MakeUserAddr@Tuple@@SIPAV1@PAUtagSYMBOL@@@Z align; frame align pad
Tuple *OmpMakeHelperCall(OMPHELPER_ENUM helper, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where)
{
    Tuple *call = Tuple::MakeCall(0x545, g_103e81e0, 0, Tuple::MakeUserAddr(OmpLibHelper(helper, 0)), 0, insert, where);
    if (OmpHelperArray[helper].fenced) {
        Tuple::MakeIntrinsic(0ul, g_103e81e0, 0, 0, 0, 0, 0, 0x218, Tuple::InsertBefore, call);
        Tuple::MakeIntrinsic(0ul, g_103e81e0, 0, 0, 0, 0, 0, 0x5f9, Tuple::InsertAfter, call);
    }
    return call;
}
