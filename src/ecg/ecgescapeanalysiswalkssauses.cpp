// build: ltcg /EHs-c-
// Escape analysis: follows values from use to use through the SSA form and notes the class types
// that pointers among them let escape.
#include "pool.h"
#include <list>

struct tagFUNC;
struct tagRICHTYPE {
    unsigned id;
    unsigned char kind;
    char field_5[0xb];
    tagRICHTYPE *pointee;
    tagRICHTYPE *base;
};
struct tagBV;
enum tagMEMPOOL { POOL_FUNC = 8 };
class Tuple;
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x17];
    int number;
};
// What SSA form knows of one definition.
struct SsaDef {
    char field_0[0x14];
    unsigned field_14;      // its number, above two flags
    Tuple *instruction;     // the instruction it stands in
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char field_e[0xa];
    SsaDef *definition;
    char field_1c[0xc];
    tagSYM *reg;
    char field_2c[4];
    Tuple *results;
};
struct TLSSTATE { char field_0[0x114d4]; unsigned field_114d4; };
extern __declspec(thread) TLSSTATE tls_8;
extern const unsigned long RegAttrib[];
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
void FbvSetBit(tagBV *, unsigned long);
unsigned char FbvTestAndSetBit(tagBV *, unsigned long);
void BvFreePbv(tagBV *);
tagRICHTYPE *ECGGetTupleType(Tuple *);
tagRICHTYPE *ECGInvasionAnalysisGetEscapingTypeClosure(tagRICHTYPE *, tagBV *, int);
int sub_1018abd0(Tuple *);
namespace TypeSystem {
// As in typeSysInterface/ptrclass.cpp. It leaves ecx alone, which the function below relies on.
__declspec(noinline) int IsPointerToClassOrStructure(tagRICHTYPE *type)
{
    if (type->kind == 7) {
        tagRICHTYPE *t = type->pointee;
        if (t) {
            while (t->kind == 5)
                t = t->base;
            if (t->kind == 3 || t->kind == 4)
                return 1;
        }
    }
    return 0;
}
}

typedef std::list<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleList;
// The original keeps these calls.
template<> __declspec(noinline) bool TupleList::const_iterator::operator!=(const TupleList::const_iterator &right) const
{
    return _Ptr != right._Ptr;
}
template<> void TupleList::clear();

static __forceinline unsigned DefinitionCount()
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    return state->field_114d4;
}

// @ 0x1018a920 open
void ECGEscapeAnalysisWalkSSAUses(tagFUNC *, TupleList work, tagBV *types)
{
    if (work.empty())
        return;
    tagBV *seen = FbvCreate(POOL_FUNC, DefinitionCount() + 1);
    for (TupleList::iterator i = work.begin(); i != work.end(); ++i)
        FbvSetBit(seen, (*i)->definition->field_14 >> 2);
    while (!work.empty()) {
        Tuple *t = work.front();
        work.pop_front();
        tagRICHTYPE *type = ECGGetTupleType(t);
        if (type && TypeSystem::IsPointerToClassOrStructure(type)) {
            ECGInvasionAnalysisGetEscapingTypeClosure(type, types, 1);
            continue;
        }
        Tuple *instruction = t->definition->instruction;
        if (!instruction || !(instruction->flags & 1) || !sub_1018abd0(instruction))
            continue;
        for (Tuple *result = instruction->results; result; result = result->next) {
            if (!(1 << result->kind & 0x66))
                continue;
            if (result->kind == 1 && result->reg && result->reg->kind == 1 && (RegAttrib[result->reg->number] & 4))
                continue;
            if (result->definition) {
                unsigned number = result->definition->field_14 >> 2;
                if (number && !FbvTestAndSetBit(seen, number))
                    work.push_back(result);
            }
        }
    }
    BvFreePbv(seen);
}
