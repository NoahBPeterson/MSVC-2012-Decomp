// Runs the small rewrites that come before lowering: chained block copies, locked exchanges, and add with carry.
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
    union { tagBLOCK *block; unsigned leafFlags; };
    union { int line; unsigned short lineOffset; };
    union { tagSYM *sym; unsigned char size; };
    union {
        struct {
            union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
            union { int field_2c; tagSYM *indirect; };
        };
        unsigned __int64 value;
    };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void Remove(Tuple *, int);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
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
    int field_38;
    Tuple *last;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *last;
};
struct tagFUNC {
    int field_0;
    int field_4;
    tagBLOCK **blocks;
};
struct TLSSTATE { char field_0[0xdcec]; int field_dcec; };
extern __declspec(thread) TLSSTATE tls_8;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
#include "accessors.h"
CHECKED_READ(def)
int LoTrulySmallMB(Tuple *);
int MscLockXorPeep(tagFUNC *, tagBLOCK *, Tuple *, Tuple **);
int MscAddWithCarry(tagFUNC *, tagBLOCK *, Tuple *, Tuple **);
Tuple *CgiXmmCmpPeep(Tuple *, Tuple **);
// @ 0x10097a90 forced 0,3,4,5,6,7,8,9,23,24,25,1,2,15,16,17,18,20,21,22,10,11,12,13,14,19; conv ?MscLockXorPeep@@YIHPAUtagFUNC@@PAUtagBLOCK@@PAVTuple@@PAPAV3@@Z dead=0,1; conv ?MscAddWithCarry@@YIHPAUtagFUNC@@PAUtagBLOCK@@PAVTuple@@PAPAV3@@Z dead=0,1; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; order 2 2 < 1
void MscPreLowerPeeps(tagFUNC *func)
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    bool optimize;
    if (state->field_dcec && !FWvmSafe.value)
        optimize = true;
    else
        optimize = false;
    Tuple *last = func->blocks[1]->last;
    Tuple *next;
    for (Tuple *t = func->blocks[0]->first->next; t != last; t = next) {
        if (!(t->flags & 1)) {
            next = t->next;
            continue;
        }
        next = t->next;
        {
            switch (t->opcode) {
            case 0x525: {
                Tuple *src = t->src;
                if (!LoTrulySmallMB(t) && In(src->kind, 6) && src->sym->def) {
                    Tuple *def = Read_def(src->sym);
                    unsigned base = src->type.bits >> 12 & 0x1f;
                    if ((base == 6 || base == 7) && def->opcode == 0x525 && !(def->src->leafFlags & 0x100)) {
                        Tuple::ReplaceSrc(t, src, def->src);
                        Tuple::Remove(def, 0);
                    }
                }
                break;
            }
            case 0x552:
                if (optimize)
                    MscAddWithCarry(func, 0, t, &next);
                break;
            case 0x553:
                if (optimize && !MscLockXorPeep(func, 0, t, &next))
                    CgiXmmCmpPeep(t, &next);
                break;
            }
        }
    }
}
