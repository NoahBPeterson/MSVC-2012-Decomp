// Simplifies an expression tree from the leaves up.
enum TyBaseType {};
enum TyFEAlign {};
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    TupleType(const TupleType &other) : bits(other.bits) {}
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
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
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
struct TLSSTATE { char field_0[0xf6f0]; int pass; };
extern __declspec(thread) TLSSTATE tls_8;
extern TupleType g_103e81f0;
extern TupleType g_103e81fc;
enum FPMOperation { FPM_NONE };
unsigned char FPMOperationIsAllowed(FPMOperation);
void FactCanonSort(Tuple *);
Tuple *Factoring(Tuple *, Tuple *);
Tuple *OptPopLengthConvert(Tuple *, Tuple *, Tuple *);
Tuple *OptPopFloatConvert(Tuple *, Tuple *, Tuple *);
Tuple *OptPeeps(Tuple *, Tuple *);
Tuple *OptConstFold(Tuple *, Tuple *);
// @ 0x100ae5e0 forced 0,1,5,6,7,9,10,11,12,13,21,24,25,26,14,15,17,18,19,2,4,8,16,22,23,3/20
Tuple *OptTree(Tuple *t, Tuple *parent)
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    int factor;
    if (state->pass == 2 && ((t->type.bits & 0x1f000) != 0x5000 || FPMOperationIsAllowed((FPMOperation)5)))
        factor = 1;
    else
        factor = 0;
    FactCanonSort(t);
    if (factor || t->opcode == 0x53d) {
        t = Factoring(t, parent);
        FactCanonSort(t);
    }
    if (!In(t->kind, 0xffe)) {
        Tuple *next;
        for (Tuple *src = t->src; src; src = next) {
            next = src->next;
            if (!In(src->kind, 0xffe)) {
                Tuple *convert = OptTree(src, t);
                if (convert->opcode == 0x514) {
                    if (factor) {
                        Tuple *result = OptPopLengthConvert(t, convert, parent);
                        if (result) {
                            if (result == t)
                                return OptTree(t, parent);
                            OptTree(t, result);
                            return result;
                        }
                    }
                    if (convert->type.bits == g_103e81f0.bits && convert->src->type.bits == g_103e81fc.bits &&
                        FPMOperationIsAllowed((FPMOperation)0x1f)) {
                        Tuple *result = OptPopFloatConvert(t, convert, parent);
                        if (result)
                            return result;
                    }
                }
            }
        }
    }
    return OptConstFold(OptPeeps(t, parent), parent);
}
