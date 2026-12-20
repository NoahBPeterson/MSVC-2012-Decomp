// build: /Ob1
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

struct tagRICHTYPE {
    int field_0;
    unsigned char kind;
};
struct tagSYMBOL {
    tagSYMBOL *nextL2;
    char field_4[0x2c];
    tagRICHTYPE *type;
    unsigned char kind;
};
struct tagL2SYMTAB {
    tagSYMBOL *buckets[0x4000];
};
namespace TypeSystem {
class Builder {
public:
    int populated;
};
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
}
extern AccessControlled<int, ValidateNoWorkerWrite> P2IsCOM;
extern tagL2SYMTAB L2Symtab;
struct tagL2REPLACEDSYMTAB {
    tagSYMBOL *buckets[0x4000];
};
extern tagL2REPLACEDSYMTAB L2ReplacedSymtab;
void AddFunctionToEnclosingAggregateType(tagSYMBOL *function, tagRICHTYPE *type);

// @ 0x100fcd40 layout
void __fastcall AddFunctionsToEnclosingAggregateTypes()
{
    TypeSystem::Builder *b = TypeSystem::builder.value;
    if (!b || !b->populated || !P2IsCOM.value)
        return;
    // The bucket limit is compared with a signed branch.
    tagSYMBOL **bucket = L2Symtab.buckets;
    do {
        tagSYMBOL *sym = *bucket;
        while (sym) {
            unsigned kind = sym->kind;
            if (kind == 4 || kind == 0xe || kind == 0x10) {
                tagRICHTYPE *type = sym->type;
                if (type && type->kind == 6)
                    AddFunctionToEnclosingAggregateType(sym, type);
            }
            sym = sym->nextL2;
        }
        ++bucket;
    } while ((int)bucket < (int)L2ReplacedSymtab.buckets);
}
