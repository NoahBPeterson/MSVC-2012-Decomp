// build: ltcg
#define _HAS_EXCEPTIONS 0
// @ 0x10132570 forced 0,1,2,4,5,6,7,8,11,12,13,17,19,20,21,22,23,26,3,14,15,16,9,24,25,18/10; inline ??8?$_List_const_iterator@V?$_List_val@U?$_List_simple_types@U?$pair@$$CBIPAUtagRICHTYPE@@@std@@@std@@@std@@@std@@QBE_NABV01@@Z#1 no
#include "pool.h"
#include <unordered_map>
#include <utility>

enum PARAMETERKIND { PARAMETER_0, PARAMETER_1, PARAMETER_2 = 2, PARAMETER_3 = 3, PARAMETER_4 = 4 };

struct tagRICHTYPE;
struct Argument {
    PARAMETERKIND kind;
    tagRICHTYPE *type;
    Argument *next;
};
#pragma pack(push, 1)
struct Signature {
    unsigned char kind;         // 0
    char field_1[8];
    Argument *arguments;        // 9
    unsigned parameterCount;    // 0xd
    unsigned ellipsisCount;     // 0x11
    unsigned ellipsisIndex;     // 0x15
};
#pragma pack(pop)
struct tagRICHTYPE {
    unsigned id;
    unsigned char kind;
    char field_5[0xb];
    Signature *signature;       // 0x10
};
#pragma pack(push, 1)
struct TypeArray {
    unsigned short kind;        // 0
    unsigned count;             // 2
    unsigned elements[1];       // 6
};
#pragma pack(pop)

namespace TypeSystem {
class TRP {
public:
    virtual TypeArray *GetType(unsigned id, tagRICHTYPE **out);
};
typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> > > PrimitiveTypeMap;
class LookupContext {
public:
    PrimitiveTypeMap *primitiveTI2TypeMap;   // 0
    unsigned field_4;
    TRP *trp;                               // 8
private:
    void BuildFunctionArgumentList(tagRICHTYPE *, tagRICHTYPE *, tagRICHTYPE *, unsigned, int, int);
public:
    static void AppendParameterToFuncType(tagRICHTYPE *, tagRICHTYPE *, PARAMETERKIND);
};
}

void TypeSystem::LookupContext::BuildFunctionArgumentList(tagRICHTYPE *func, tagRICHTYPE *classType, tagRICHTYPE *resultType, unsigned listIndex, int ellipsisFirst, int hasThis)
{
    int variadic = 1;
    unsigned appended = 0;
    if (resultType) {
        AppendParameterToFuncType(func, resultType, PARAMETER_0);
        ++appended;
    }
    if (hasThis) {
        AppendParameterToFuncType(func, classType, PARAMETER_1);
        ++appended;
    }
    tagRICHTYPE *unused;
    TypeArray *list = trp->GetType(listIndex, &unused);
    if (func->signature->kind == 0xc || list->count == 0 || list->elements[list->count - 1] != 0)
        variadic = 0;
    if (ellipsisFirst && variadic) {
        AppendParameterToFuncType(func, 0, PARAMETER_3);
        ++appended;
    }
    func->signature->ellipsisIndex = 0xffffffff;
    for (unsigned i = 0; i < list->count; ++i) {
        unsigned key = list->elements[i];
        tagRICHTYPE *type;
        PARAMETERKIND kind;
        if (variadic && key == 0) {
            if (func->signature->arguments == 0)
                continue;
            type = 0;
            func->signature->ellipsisIndex = func->signature->parameterCount + appended;
            kind = PARAMETER_2;
        } else {
            PrimitiveTypeMap::iterator it = primitiveTI2TypeMap->find(key);
            type = it == primitiveTI2TypeMap->end() ? 0 : it->second;
            kind = PARAMETER_4;
        }
        AppendParameterToFuncType(func, type, kind);
        ++appended;
    }
    if (ellipsisFirst && !variadic) {
        AppendParameterToFuncType(func, 0, PARAMETER_3);
        ++appended;
    }
    func->signature->ellipsisCount = appended;
}
