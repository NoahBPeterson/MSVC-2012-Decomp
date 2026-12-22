#include "tuple.h"
class ValidateNoWorkerAccess;
template<class T, class V> class AccessControlled {
public:
    T value;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;
    char field_35[6];
    unsigned attributes;
};
#pragma pack(pop)
int InlMightInlineEntry(tagSYMBOL *, tagSYMBOL *);
extern unsigned g_103fa9fc; // Initialization guard for the local counter.

// @ 0x1017fd90 forced 0,2,3,4,5,6,7,8,9,20,10,11,13,14,15,16,17,18,12,19,1
unsigned PtInlEstInstrCount(Tuple *t)
{
    static AccessControlled<unsigned, ValidateNoWorkerAccess> argcount;
    if (!(g_103fa9fc & 1)) {
        g_103fa9fc |= 1;
        argcount.value = 0;
    }
    unsigned args = argcount.value;
    switch (t->kind) {
    case 14: {
        argcount.value = 0;
        tagSYMBOL *entry = Tuple::GetCallFeSym(t);
        if (entry && entry->kind == 4 && (entry->attributes & 0x8000) && InlMightInlineEntry(entry, 0))
            return args + 1 < 8 ? 8 : args + 1;
        return args + 1;
    }
    case 18:
        argcount.value = 0;
        return args + 1;
    case 20:
    case 22:
        return 0;
    }
    if (t->opcode == 0x50d || t->opcode == 0x524) {
        ++argcount.value;
        return 0;
    }
    return 1;
}
