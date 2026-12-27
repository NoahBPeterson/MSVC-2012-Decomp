// build: /Oi
#include <string.h>
#include "access.h"
struct tagSYMBOL;
class Tuple {
public:
    char field_0[0x43];
    unsigned char callFlags;
    static tagSYMBOL *GetCallFeSym(Tuple *);
};
struct tagBV { void *first; };
struct tagRICHTYPE { unsigned long id; };
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    const char *name;
    char field_8[0x28];
    tagRICHTYPE *type;
    char field_34[7];
    unsigned flags;
};
#pragma pack(pop)
extern const char *g_102fa358[];
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e7290;
tagRICHTYPE *ECGGetIndirectCallTargetType(Tuple *);
tagRICHTYPE *ECGInvasionAnalysisGetInvadingTypeClosure(tagRICHTYPE *, tagBV *, int);
void ECGGetInvadingTypesFromEgressType(tagRICHTYPE *, tagBV *,
                                       tagRICHTYPE *(*)(tagRICHTYPE *, tagBV *, int));
void SbvFreeList(tagBV *);
unsigned char SbvTestBit(tagBV *, unsigned long);

// @ 0x100720e0 forced 0,1,2,4,23,24,5,6,7,8,9,10,11,12,13,14,15,17,18,19,20,3,21,22~,16; reg call edi; reg types esi; shrinkwrap off
int ECGInvasionAnalysisIsInvadingCall(Tuple *call, tagBV *types)
{
    if (call->callFlags & 2)
        return 0;
    tagSYMBOL *sym = Tuple::GetCallFeSym(call);
    if (sym) {
        if (sym->flags & 0x400)
            return 1;
        if (sym->flags & 0x8000)
            return 0;
        tagRICHTYPE *type = sym->type;
        if (!type)
            return 0;
        if (types) {
            SbvFreeList(types);
            ECGGetInvadingTypesFromEgressType(type, types, ECGInvasionAnalysisGetInvadingTypeClosure);
            return types->first != 0;
        }
        const char *name = sym->name;
        if (name) {
            for (int i = 0; g_102fa358[i]; ++i)
                if (!strcmp(name, g_102fa358[i]))
                    return 0;
        }
    } else {
        tagRICHTYPE *type = ECGGetIndirectCallTargetType(call);
        if (!type || !SbvTestBit(g_103e7290.value, type->id))
            return 0;
    }
    return 1;
}
