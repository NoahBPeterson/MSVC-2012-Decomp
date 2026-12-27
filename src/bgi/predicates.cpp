// Predicates and small transformations from bgi.obj.
#include "fleet/bgi_s028.h"

// @ 0x101c8880 exact
int IsVaAList(Tuple *t, Tuple *t2)
{
    if (t->field_48 == 0xdd) {
        Tuple *b = t2->src;
        if (b->kind == 3) {
            Tuple *c = (Tuple *)b->field_24;
            if (*(unsigned char *)&c->opcode == 5) {
                if (HasVaAListName((tagSYM *)c))
                    return 1;
            }
        }
    }
    return 0;
}

// ChangeToAddress (0x101c5cf0) is in bgi/change_to_address.cpp: it needs the whole-program link.

// @ 0x101c63f0 exact
const char *ColorMemoryFunctionName(int len, PadType pad)
{
    if (len == 2) {
        if (pad == PAD_1) return "_guard_grant_write_pad";
        return "_guard_grant_write";
    }
    if (pad == PAD_1) return "_guard_revoke_write_pad";
    return "_guard_revoke_write";
}
