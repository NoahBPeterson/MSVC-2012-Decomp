#include "fesymbol.h"
#include "type_builder.h"
enum PARAMETERKIND { PARAMETER_0, PARAMETER_ELLIPSIS = 2 };
struct tagRICHTYPE;
struct Argument {
    PARAMETERKIND kind;
    tagRICHTYPE *type;
    Argument *next;
};
#pragma pack(push, 1)
struct Signature {
    char field_0[9];
    Argument *arguments;
    unsigned parameterCount;
    unsigned ellipsisCount;
    unsigned ellipsisIndex;
};
#pragma pack(pop)
struct tagRICHTYPE {
    unsigned id;
    unsigned char kind;
    char field_5[0xb];
    Signature *signature;
};
char *getmem(unsigned pool, unsigned size);
namespace TypeSystem {
class LookupContext {
public:
    static void AppendParameterToFuncType(tagRICHTYPE *function, tagRICHTYPE *type, PARAMETERKIND kind);
};

// @ 0x10135220 forced 0,1,2,5,3/4
void Builder::AddEllipsisParameter(tagSYMBOL *sym, tagRICHTYPE *type)
{
    if (type && type->kind == 6 && (sym->flags_u8 & 0x40) && !type->signature->ellipsisCount) {
        type->signature->ellipsisIndex = type->signature->parameterCount;
        ++type->signature->ellipsisCount;
        LookupContext::AppendParameterToFuncType(type, 0, PARAMETER_ELLIPSIS);
    }
}

// Adds a parameter behind the others of a function type.
// @ 0x101326c0 forced 0,1,2,3,4,6,5
void LookupContext::AppendParameterToFuncType(tagRICHTYPE *function, tagRICHTYPE *type, PARAMETERKIND kind)
{
    Argument *a = (Argument *)getmem(0x22, sizeof(Argument));
    a->kind = kind;
    a->type = type;
    a->next = 0;
    Argument *last = function->signature->arguments;
    if (last) {
        do {
            if (!last->next) {
                last->next = a;
                break;
            }
            last = last->next;
        } while (last);
    } else {
        function->signature->arguments = a;
    }
}
}
