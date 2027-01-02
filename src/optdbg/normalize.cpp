#include "fleet/optdbg_s039.h"

// @ 0x101dcc70 exact
tagSYM * __fastcall OptDbg::CDbgInfoGenerator::GetNormalizedSym(tagSYM *sym)
{
    while (sym) {
        unsigned char k = sym->kind;
        if (k != 4 && k != 5 && k != 7 && k != 8)
            return 0;
        tagSYM *m = sym->root;
        tagSYMBOL *p = m->symbol;
        if (!p)
            return 0;
        bool toTail = false;
        if (k == 7 || k == 8) {
            if (m == m->root)
                toTail = true;
        }
        if (!toTail) {
            sym = (tagSYM *)p->field_37;
            if (sym)
                continue;
        }
        if (!p->name_04)
            return 0;
        k = p->field_35;
        if (!k || k == 0x24)
            return SSGetBESym(p);
        return 0;
    }
    return 0;
}
