#include "fesymbol.h"
struct tagRICHTYPE {
    unsigned field_0;
    unsigned char kind;
};
struct tagL2SYMTAB { tagSYMBOL *buckets[0x4000]; };
extern tagL2SYMTAB L2Symtab;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> P2IsCOM;
namespace TypeSystem {
class Builder { public: int field_0; };
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
}
void AddFunctionToEnclosingAggregateType(tagSYMBOL *, tagRICHTYPE *);

// @ 0x100fcd40 forced 0,15,1,2,3,4,12,5,6,7,11,13,14,8,9,10
void AddFunctionsToEnclosingAggregateTypes()
{
    TypeSystem::Builder *builder = TypeSystem::builder.value;
    if (!builder || !builder->field_0 || !P2IsCOM.value)
        return;
    // The bucket scan compares the two addresses as signed words.
    for (tagSYMBOL **bucket = L2Symtab.buckets; (long)bucket < (long)(L2Symtab.buckets + 0x4000); ++bucket) {
        for (tagSYMBOL *sym = *bucket; sym; sym = sym->next) {
            unsigned kind = sym->kind;
            __assume(kind <= 255); // Keep the widened value for all three comparisons.
            if (kind == 4 || kind == 0xe || kind == 0x10) {
                tagRICHTYPE *type = sym->type;
                if (type && type->kind == 6)
                    AddFunctionToEnclosingAggregateType(sym, type);
            }
        }
    }
}
