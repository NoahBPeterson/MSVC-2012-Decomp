// Gives the memory-location index an intrinsic reads, or asks the target code for other tuples.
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
};
struct TLSSTATE {
    char field_0[0xdcec];
    int pasEnabled;
};
extern __declspec(thread) TLSSTATE tls_8;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
unsigned MscGetSrcPasIndex(Tuple *);
static __forceinline int IsKind(unsigned char kind, int wanted)
{
    return kind == wanted;
}
// @ 0x101ac950 forced 0,1,2,4,3,7,8,5,6
unsigned CgiGetSrcPasIndex(Tuple *t)
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    if (!state->pasEnabled || FWvmSafe.value)
        return 0;
    unsigned char kind = t->kind;
    if (kind != 0x12)
        return MscGetSrcPasIndex(t);
    int number = kind == 0x12 ? t->intrinNum : 0;
    if (number < 0xb6a)
        return MscGetSrcPasIndex(t);
    if (number > 0xb73)
        return MscGetSrcPasIndex(t);
    return 1;
}
