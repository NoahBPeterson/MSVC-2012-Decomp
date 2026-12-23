// CDbgInfoGenerator static helpers (optdbg.obj).
#include "fleet/optdbg_s038.h"

namespace OptDbg {

void CDbgInfoGenerator::CollectBinaryAnnotation()
{
}

// @ 0x101dbeb0 forced conv ?ExposeImplicitDefinition@CDbgInfoGenerator@OptDbg@@IAEXPAVTuple@@@Z dead=0
void CDbgInfoGenerator::ExposeImplicitDefinition()
{
    struct Inner { char field_0[4]; void *field_4; };
    struct Outer { char field_0[0x20]; Tuple *field_20; };
    Inner *inner = (Inner *)func->field_8;
    Outer *outer = (Outer *)inner->field_4;
    Tuple *t = outer->field_20;
    while (t) {
        if (t->flags & 1)
            ExposeImplicitDefinition(t);
        t = t->prev;
    }
}

// (also written as 0x101dcb20 in src/optdbg/basereg.cpp, open there; that one counts) schedule: only the jump displacement differs (jne to +0x1c vs +0xc)
tagSYM *CDbgInfoGenerator::GetBaseRegister(tagFUNC *func, tagSYM *sym)
{
    tagFUNC *f = (tagFUNC *)sym->field_4;
    if (f->field_34 != 1)
        return (tagSYM *)func->field_78;
    if ((f->field_3f & 0xe) == 6 || (f->field_42 & 0x80))
        return (tagSYM *)func->field_78;
    return (tagSYM *)func->field_74;
}

} // namespace OptDbg
