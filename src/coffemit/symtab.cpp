// Symbol-table access (coffemit.obj).
#include "coffemit.h"

struct tagMOD {
    char field_0[0x2d8];
    unsigned __int64 token;
};
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
};
struct tagCOFF_SYM {
    int field_0;
    int field_4;
    tagSYMBOL *symbol;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_SYM> *, ValidateNoWorkerWrite> g_103e6fe4;

// @ 0x1011b010 exact
unsigned __int64 CoffGetSymToken(void *item)
{
    tagSYMBOL *symbol = ((tagCOFF_SYM *)item)->symbol;
    if (symbol && symbol->module)
        return symbol->module->token;
    return 0;
}

// @ 0x101b6600 forced frame align on
void* __fastcall CoffGetSym(unsigned* idx, unsigned* out)
{
    for (;;) {
        if (*idx >= g_103e6fe4.value->limit)
            break;
        tagCOFF_SYM* p = g_103e6fe4.value->Find(*idx);
        ++*idx;
        if (p->field_0 > 4)
            continue;
        *out = *idx - 1;
        return p;
    }
    return 0;
}
