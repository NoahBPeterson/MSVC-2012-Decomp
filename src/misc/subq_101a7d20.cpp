// misc.obj: whether a symbol can skip a global refetch.
#include "tuple.h"
#include "context.h"

struct tagSYMBOL {
    char field_0[0x3f];
    unsigned char field_3f;
};
struct tagSYM {
    char field_0[4];
    tagSYM *field_4;         // 0x04
    unsigned char kind;     // 0x08
    char field_9[3];
    tagSYM *field_c;        // 0x0c
};
struct tagMOD {
    char field_0[0x398];
    unsigned flags;         // 0x398
};

#pragma warning(disable: 4483)
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsDoubleMask@@@@QAEPAUtagSYMBOL@@XZ")();
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsFloatMask@@@@QAEPAUtagSYMBOL@@XZ")();
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAllOnesMask@@@@QAEPAUtagSYMBOL@@XZ")();
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantNegFloatMask@@@@QAEPAUtagSYMBOL@@XZ")();
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantNegDoubleMask@@@@QAEPAUtagSYMBOL@@XZ")();
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsDoubleMask256@@@@QAEPAUtagSYMBOL@@XZ")();
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsFloatMask256@@@@QAEPAUtagSYMBOL@@XZ")();
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAllOnesMask256@@@@QAEPAUtagSYMBOL@@XZ")();
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantNegFloatMask256@@@@QAEPAUtagSYMBOL@@XZ")();
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantNegDoubleMask256@@@@QAEPAUtagSYMBOL@@XZ")();

__forceinline tagSYMBOL *AbsDoubleMask() { return __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsDoubleMask@@@@QAEPAUtagSYMBOL@@XZ")(); }
__forceinline tagSYMBOL *AbsFloatMask() { return __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsFloatMask@@@@QAEPAUtagSYMBOL@@XZ")(); }
__forceinline tagSYMBOL *AllOnesMask() { return __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAllOnesMask@@@@QAEPAUtagSYMBOL@@XZ")(); }
__forceinline tagSYMBOL *NegFloatMask() { return __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantNegFloatMask@@@@QAEPAUtagSYMBOL@@XZ")(); }
__forceinline tagSYMBOL *NegDoubleMask() { return __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantNegDoubleMask@@@@QAEPAUtagSYMBOL@@XZ")(); }
__forceinline tagSYMBOL *AbsDoubleMask256() { return __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsDoubleMask256@@@@QAEPAUtagSYMBOL@@XZ")(); }
__forceinline tagSYMBOL *AbsFloatMask256() { return __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsFloatMask256@@@@QAEPAUtagSYMBOL@@XZ")(); }
__forceinline tagSYMBOL *AllOnesMask256() { return __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAllOnesMask256@@@@QAEPAUtagSYMBOL@@XZ")(); }
__forceinline tagSYMBOL *NegFloatMask256() { return __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantNegFloatMask256@@@@QAEPAUtagSYMBOL@@XZ")(); }
__forceinline tagSYMBOL *NegDoubleMask256() { return __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantNegDoubleMask256@@@@QAEPAUtagSYMBOL@@XZ")(); }

// @ 0x101a7d20 forced 0,16,17/1,2,3,5,6,7,8,9,10,11,12,13,14,15,4; frame align on
unsigned char __fastcall MscAvoidGlobalRefetchingSym(tagSYM *sym)
{
    if (!(tlsContext.module->flags & 0x4000))
        return 0;
    if (sym->kind != 7)
        return 0;
    tagSYMBOL *s = (tagSYMBOL *)sym->field_4;
    if (!s) {
        s = (tagSYMBOL *)sym->field_c->field_4;
        if (!s)
            return 1;
    }
    if ((s->field_3f & 0xe) == 8)
        return 0;
    if (s == NegDoubleMask() || s == NegFloatMask() || s == AbsDoubleMask() || s == AbsFloatMask() ||
        s == AllOnesMask() || s == NegDoubleMask256() || s == NegFloatMask256() || s == AbsDoubleMask256() ||
        s == AbsFloatMask256() || s == AllOnesMask256())
        return 0;
    return 1;
}
