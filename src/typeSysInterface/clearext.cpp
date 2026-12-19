// Clears field_24 on every aggregate type in TypeSystem::typeTable.
#include "pool.h"
#include <vector>

struct tagRICHTYPE {
    char pad_00[0x24];
    int field_24; // 0x24
};

class ValidateNoWorkerWrite {};

template <class T, class V>
class AccessControlled {
public:
    T value;
};

namespace TypeSystem {
typedef std::vector<tagRICHTYPE *, UTCPoolAllocator<0, tagRICHTYPE *> > TypeTable;
extern AccessControlled<TypeTable *, ValidateNoWorkerWrite> typeTable;

int __fastcall IsAggregateType(tagRICHTYPE *type);

// @ 0x1018e380 open 46% inline: whole body; original keeps the vector iterator operator!= out-of-line with an ebp frame, whereas stock /O1 inlines it
void __fastcall ClearAggregateTypeExtensions()
{
    for (TypeTable::iterator it = typeTable.value->begin(); it != typeTable.value->end(); ++it) {
        tagRICHTYPE *type = *it;
        if (IsAggregateType(type))
            type->field_24 = 0;
    }
}
} // namespace TypeSystem
