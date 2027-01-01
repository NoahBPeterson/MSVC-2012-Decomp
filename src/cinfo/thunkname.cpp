#include "fesymbol.h"

// Drops the six-character prefix of a thunk's name, once.
// @ 0x101b1c70 exact
void CiFixThunkName(tagSYMBOL *sym)
{
    if (sym->thunkName) {
        sym->name += 6;
        sym->thunkName = 0;
    }
}
