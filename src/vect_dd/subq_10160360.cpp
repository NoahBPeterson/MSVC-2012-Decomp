// @ 0x10160360 forced 0,14,15,16,17,18,19,20,21,1,2,3,5,6,8,9,10,11,4,12,13/7; frame align pad; order 11 5 < 2; order 11 6 < 4

#include "pool.h"
#include <utility>
#include <map>
#include "accessors.h"

CHECKED_READ(next)
CHECKED_READ(kind)
CHECKED_READ(definition)

enum tagMEMPOOL { DefaultPool = 0 };
struct tagBLOCK;
struct tagSYM;
struct VectRecord;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[7];
    int field_14;
    Tuple *prev;
    char field_1c[8];
    tagSYM *sym;
    __int64 value;
    Tuple *src;
    Tuple *dst;
    int field_38;
    VectRecord *loopInfo;

    static Tuple *Copy(Tuple *, tagMEMPOOL);
    void set_ssa_DefNo(unsigned);
    static tagBLOCK *FindBlock(Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static void ChangeSDSUtoSDMU(Tuple *);
    // noalias: the original was linked as a whole program, so the compiler knew that the address of the operand is not kept.
    // The variable then shares its stack slot with values that are done with.
    __declspec(noalias) static Tuple *FindUse(Tuple *, Tuple **);
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    Tuple *definition;      // 0x18
    char field_1c[4];
    unsigned field_20;      // 0x20
};

typedef std::map<std::pair<unsigned long, __int64>, Tuple *, std::less<std::pair<unsigned long, __int64> >,
                 UTCPoolAllocator<33, std::pair<std::pair<unsigned long, __int64>, Tuple *> > > RefMap;

// Without a body: the original calls this operator.
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<const std::pair<unsigned long, __int64>, Tuple *> > > RefVal;
template<> __declspec(noinline) bool std::_Tree_const_iterator<RefVal>::operator==(const std::_Tree_const_iterator<RefVal> &) const;

struct VectRecord {
    char field_0[0x58];
    Tuple *insertionPoint;
    char field_5c[0x80];
    RefMap *refs;
};

// The assertion after the read keeps the load apart from the compare.
static __forceinline unsigned char KindOf(const Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}
template<int Pool, class T> T *Allocate();

bool VECT_IsInvariantStructAccess(Tuple *, Tuple *);
bool VECT_ControlDependenceDistributable(Tuple *, struct tagBLOCK *);
void SduMoveTreeBefore(Tuple *, Tuple *);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
void SduRemoveTree(Tuple *);

class DataDependence {
    static bool DD_HoistStructAccessesInAddressExpressions(Tuple *, Tuple *, Tuple *);
};

bool DataDependence::DD_HoistStructAccessesInAddressExpressions(Tuple *loop, Tuple *stmt, Tuple *def)
{
    if (def->opcode == 0x512) {
        if (def->field_14 == (int)(size_t)stmt && VECT_IsInvariantStructAccess(def, loop)) {
            VectRecord *record = loop->loopInfo;
            if (!record->refs)
                record->refs = Allocate<33, RefMap>();
            Tuple *t = def->src->src->sym->definition->src;
            __int64 offset;
            unsigned long symbol;
            // The barriers make c2 load next again after the test, as the original does. A volatile read does that too, but
            // counts as a use of every local whose address is taken, and then these cannot share stack slots. The symbol's
            // number is read on both paths: c2 merges the loads, but counts the uses first, and they decide the slots.
            if (KindOf(Read_next(t)) == 7) {
                _ReadWriteBarrier();
                offset = Read_next(t)->value;
                symbol = t->sym->field_20;
            } else {
                _ReadWriteBarrier();
                offset = t->value;
                symbol = Read_next(t)->sym->field_20;
            }
            std::pair<unsigned long, __int64> key(symbol, offset);
            record = loop->loopInfo;
            RefMap::iterator it = record->refs->find(key);
            if (it == record->refs->end()) {
                tagBLOCK *block = Tuple::FindBlock(def);
                if (VECT_ControlDependenceDistributable(loop, block)) {
                    Tuple::ChangeSDSUtoSDMU(def);
                    SduMoveTreeBefore(loop->loopInfo->insertionPoint, def);
                    Tuple *copy = Tuple::Copy(def->dst, DefaultPool);
                    copy->field_14 &= ~3;
                    copy->set_ssa_DefNo(0);
                    copy->prev = def->dst;
                    loop->loopInfo->refs->insert(std::make_pair(key, copy));
                    def->field_14 = 0;
                    return true;
                }
                return false;
            }
            // A hit reuses the saved operand and removes the old definition.
            Tuple *replacement = it->second;
            Tuple *input;
            Tuple *use = Tuple::FindUse(def, &input);
            SsaRemoveAllUses(use);
            Tuple::ReplaceSrc(use, input, replacement);
            SsaAddAllUses(use);
            SsaRemoveAllUses(def);
            SduRemoveTree(def);
            return true;
        }
    }
    bool result = false;
    for (Tuple *t = def->src; t;) {
        // Recursion can replace a source in this list.
        Tuple *next = t->next;
        if (((1 << t->kind) & 6) && Read_definition(t->sym))
            result |= DD_HoistStructAccessesInAddressExpressions(loop, stmt, Read_definition(t->sym));
        t = next;
    }
    return result;
}
