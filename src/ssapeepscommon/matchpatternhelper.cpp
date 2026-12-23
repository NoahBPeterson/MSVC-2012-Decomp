// Whether an operand is defined by a single-use load of the store's destination with no side effects.
struct tagSYM;
struct tagBLOCK;
union tagYMMVALTYPE { unsigned words[8]; };
enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    unsigned short Size() const { return bits & 0xfff; }
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_ALIGN); }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;
    unsigned field_14;
    Tuple *def;
    unsigned field_1c;
    int field_20;
    int field_24;
    union {
        tagSYM *reg;
        __int64 value;
        struct { int field_28; tagBLOCK *blk; };
        struct { int low; int high; };
    };
    Tuple *src;
    Tuple *dst;
    static int CmpLeafs(Tuple *, Tuple *);
    static unsigned char QuerySideEffectHelper(Tuple *, unsigned char);
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9[0x17];
    unsigned number;
};
#include "accessors.h"
CHECKED_READ(kind)
extern const unsigned long RegAttrib[];
// Whether an operand is a register or memory leaf, not a reserved register.
static __forceinline int IsTracked(Tuple *p)
{
    unsigned char k = Read_kind(p);
    if (!(1 << k & 0x66))
        return 0;
    if (k == 1 && p->reg && p->reg->kind == k && (RegAttrib[p->reg->number] & 4))
        return 0;
    return 1;
}
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    void *list;
};
extern __declspec(thread) SsaDefUses *tls_114cc;
namespace PpSsaFoldMemOpEqNS {
bool IsLoad(Tuple *);
// @ 0x10185a00 forced 0,1,2,3,4,5,6,10,11,7,8,9
bool MatchPatternHelper(Tuple *, Tuple *store, Tuple *&load, Tuple *operand)
{
    if (!IsTracked(operand))
        return false;
    Tuple *def = operand->def;
    if (!def)
        return false;
    Tuple *candidate = def->def;
    load = candidate;
    if (!IsLoad(candidate) || Tuple::CmpLeafs(candidate->src, store->dst))
        return false;
    if (tls_114cc[def->field_14 >> 2].count != 1)
        return false;
    return Tuple::QuerySideEffectHelper(load, 1) ? false : true;
}
}
