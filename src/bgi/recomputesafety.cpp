// Clears the protection of every local of the function and marks the guarded lists protected again.
#include "fesymbol.h"
#include "context.h"
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
struct _tag_NSYMLIST {
    unsigned count;
    tagSYMLIST *head;
    tagSYMLIST *tail;
    unsigned pool;
};
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlledBase {
public:
    operator const T() const;
};
struct tagSYM { char field_0[0x3c]; int protect; };
struct LocalEntry {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *sym;
    char field_10[0x54];
};
struct LocalChunk {
    LocalChunk *next;
    LocalEntry *end;
    int field_8;
    LocalEntry entries[1];
};
struct tagBESYMTAB { char field_0[0x10]; LocalChunk *chunks; };
struct tagFUNC;
extern _tag_NSYMLIST g_103e7954;
void SetProtected(_tag_NSYMLIST);
// @ 0x101c8b50 forced conv ??B?$AccessControlledBase@U_tag_NSYMLIST@@VValidateNoWorkerWrite@@@@QBE?BU_tag_NSYMLIST@@XZ dead=0
void RecomputeSafety(tagFUNC *fn)
{
    for (LocalChunk *c = tlsContext.symtab->chunks; c; c = c->next)
        for (LocalEntry *e = c->entries; e < c->end; e++)
            if (e->kind != 0x10)
                e->sym->protect = 0;
    SetProtected((*(_tag_NSYMLIST *)tlsContext.unsafeLocals));
    SetProtected((*(_tag_NSYMLIST *)tlsContext.tls_b96c));
    SetProtected((AccessControlledBase<_tag_NSYMLIST, ValidateNoWorkerWrite> &)g_103e7954);
}
