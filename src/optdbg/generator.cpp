// CDbgInfoGenerator static helpers (optdbg.obj).
#include "fleet/optdbg_s038.h"
#include "block.h"
#include "fesymbol.h"

namespace OptDbg {

void CDbgInfoGenerator::CollectBinaryAnnotation()
{
}

// @ 0x101dbeb0 forced conv ?ExposeImplicitDefinition@CDbgInfoGenerator@OptDbg@@IAEXPAVTuple@@@Z dead=0
void CDbgInfoGenerator::ExposeImplicitDefinition()
{
    Tuple *t = func->graph->last->last;
    while (t) {
        if (t->flags & 1)
            ExposeImplicitDefinition(t);
        t = t->prev;
    }
}

// (also written as 0x101dcb20 in src/optdbg/basereg.cpp, open there; that one counts) schedule: only the jump displacement differs (jne to +0x1c vs +0xc)
tagSYM *CDbgInfoGenerator::GetBaseRegister(tagFUNC *func, tagSYM *sym)
{
    tagSYMBOL *f = sym->symbol;
    if (f->storage != 1)
        return func->paramBase;
    if ((f->field_3f & 0xe) == 6 || (f->field_42 & 0x80))
        return func->paramBase;
    return func->frameSym;
}

} // namespace OptDbg
