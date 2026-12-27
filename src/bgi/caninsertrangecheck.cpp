// Whether a check of a buffer access against the size of the buffer can go before it.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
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
    int bits;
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
    static Tuple *FindDefSymBBLimited(Tuple *, tagSYM *, Tuple **, int);
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    Tuple *writer;                  // 0x38
    Tuple *last;
    int writes;                     // 0x40
    int uses;                       // 0x44
    int field_48;
    int field_4c[6];
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
struct tagFUNC;
tagSYM *ItfSimplePasIndex(unsigned index);
int CanInsertRangeCheckForSym(tagFUNC *func, tagSYM *sym, Tuple *t, Tuple *leaf, __int64 size);
int CanInsertRangeCheckForFixupSym(tagFUNC *func, tagSYM *sym, Tuple *t, Tuple *leaf, __int64 size);
static __forceinline int IsEnabled()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->optimizing;
}
// @ 0x101c5870 forced conv ?FindDefSymBBLimited@Tuple@@SIPAV1@PAV1@PAUtagSYM@@PAPAV1@H@Z dead=3; conv ?CanInsertRangeCheckForSym@@YIHPAUtagFUNC@@PAUtagSYM@@PAVTuple@@2_J@Z dead=0; conv ?CanInsertRangeCheckForFixupSym@@YIHPAUtagFUNC@@PAUtagSYM@@PAVTuple@@2_J@Z dead=0; reg _index$1 ecx; reg _def$1 edx; reg _address$1 edi; reg t272 edx
int CanInsertRangeCheck(tagFUNC *func, Tuple *t, Tuple *leaf, __int64 size)
{
    Tuple *base = leaf->src;
    __int64 offset = leaf->field_38;
    if (offset > 0)
        return 0;
    tagSYM *pointer = leaf->indirect;
    if (pointer) {
        if (leaf->reg && pointer->first != ItfSimplePasIndex((unsigned)leaf->reg))
            return 0;
        return CanInsertRangeCheckForFixupSym(func, pointer, t, leaf, size);
    }
    if (!IsEnabled() || FWvmSafe.value || !base || leaf->dst || !leaf->reg)
        return 0;
    tagSYM *index = ItfSimplePasIndex((unsigned)leaf->reg);
    if (!index)
        return 0;
    if (In(base->kind, 6) && base->sym->kind == 3 && !base->sym->def) {
        Tuple *found;
        Tuple *def = Tuple::FindDefSymBBLimited(t, base->sym, &found, 0);
        if (def && def->opcode == 0x114) {
            Tuple *address = def->src;
            if (address->indirect)
                return CanInsertRangeCheckForFixupSym(func, address->indirect, def, address, size - offset);
        }
    }
    return CanInsertRangeCheckForSym(func, index, t, leaf, size);
}
