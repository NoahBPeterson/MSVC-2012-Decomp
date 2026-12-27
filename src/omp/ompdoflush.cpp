// Turns a flush construct into a call of the runtime with the size and the address of each variable.
#include "context.h"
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
    tagSYMBOL *helper;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *InsertAfterLeaf(Tuple *, Tuple *, Tuple *);
    static Tuple *PrependSrc(Tuple *, Tuple *);
    static Tuple *MakeSymSimple(tagSYM *);
};
struct tagCORSIG;
struct tagCORSIGBUILDER;
enum OMPHELPER_ENUM { OMPHELPER_1 = 1, OMPHELPER_5 = 5, OMPHELPER_23 = 0x23 };
struct tagSYMBOL {
    char field_0[0x24];
    int size;
};
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
    char field_1c[8];
    int size;
};
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
extern TupleType g_103e81dc;
extern TupleType g_103e81e0;
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYMBOL *OmpGetCallSymbolInfo(OMPHELPER_ENUM);
tagSYMBOL *OmpLibHelper(OMPHELPER_ENUM, unsigned long);
void OmpGetLibHelperMetadata(tagSYMBOL *, OMPHELPER_ENUM, unsigned long, tagCORSIG *);
tagCORSIGBUILDER *IMetaGetNewCorsigBuilder(unsigned long, int);
tagCORSIG *IMetaGetCorsigFromCorsigBuilder(tagCORSIGBUILDER *, int);
unsigned long WvmGetCorsigFromTupleList(tagCORSIGBUILDER *, Tuple *, unsigned char);
// @ 0x101d7fc0 forced frame align on; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; conv ?IMetaGetNewCorsigBuilder@@YIPAUtagCORSIGBUILDER@@KH@Z dead=0,1; conv ?WvmGetCorsigFromTupleList@@YIKPAUtagCORSIGBUILDER@@PAVTuple@@E@Z dead=2
Tuple *OmpDoFlush(Tuple *t)
{
    t->intrinNum = 0xbb2;
    unsigned count = 0;
    Tuple *leaf = t->src;
    if (!leaf) {
        Tuple::MakeIntrinsic(0, g_103e81e0, 0, 0, 0, 0, 0, 0x218, Tuple::InsertBefore, t);
        Tuple::MakeIntrinsic(0, g_103e81e0, 0, 0, 0, 0, 0, 0x5f9, Tuple::InsertAfter, t);
    } else {
        do {
            Tuple *next = leaf->next;
            Tuple *def = leaf->sym->def;
            Tuple *size = Tuple::MakeIntConst(((TupleType &)tlsContext.pointerType), def->src->sym->size);
            Tuple *copy = Tuple::MakeTmpUnary(0x50d, ((TupleType &)tlsContext.pointerType), size, Tuple::InsertBefore, def);
            Tuple::InsertAfterLeaf(t, leaf, Tuple::UseLeaf(copy->dst));
            count++;
            leaf = next;
        } while (leaf);
    }
    Tuple *number = Tuple::MakeIntConst(g_103e81dc, count);
    Tuple *copy = Tuple::MakeTmpUnary(0x50d, g_103e81dc, number, Tuple::InsertBefore, t);
    Tuple::PrependSrc(t, Tuple::UseLeaf(copy->dst));
    if (State()->managed) {
        tagSYMBOL *symbol = OmpGetCallSymbolInfo(OMPHELPER_5);
        tagCORSIGBUILDER *builder = IMetaGetNewCorsigBuilder(0, 0);
        unsigned long length = WvmGetCorsigFromTupleList(builder, t->src->next, 0);
        t->helper = OmpLibHelper(OMPHELPER_5, 0);
        OmpGetLibHelperMetadata(symbol, OMPHELPER_5, length, IMetaGetCorsigFromCorsigBuilder(builder, 0));
        Tuple *leaf = Tuple::MakeSymSimple(SymMakeUserVar(symbol));
        Tuple *copy = Tuple::MakeTmpUnary(0x50d, leaf->type, leaf, Tuple::InsertBefore, t);
        Tuple::AppendSrc(t, Tuple::UseLeaf(copy->dst));
    }
    return t->next;
}
