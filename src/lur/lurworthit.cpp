#include "lur.h"
#include "context.h"

struct tagFUNC { char pad[0xc]; int field_c; };
struct tagMOD { char pad[0x394]; int flags; };

struct tagMOD;
struct LurState {
    int field_ef7c, field_ef80, field_ef84, field_ef88, field_ef8c, field_ef90, field_ef94, field_ef98;
    int field_ef9c, field_efa0, field_efa4, field_efa8, field_efac, field_efb0, field_efb4;
};

// @ 0x1009b6f0 forced 0,2,3,5,6,7,4,1
int __fastcall LurWorthIt(tagFUNC *func)
{
    if (tlsContext.module->flags & 0x40000000)
        return 0;
    if (tlsContext.profileMode == 1)
        return 0;
    if (func->field_c) {
        ((LurState &)tlsContext.tls_ef7c).field_ef7c = 0;
        ((LurState &)tlsContext.tls_ef7c).field_ef80 = 0;
        ((LurState &)tlsContext.tls_ef7c).field_ef84 = 0;
        ((LurState &)tlsContext.tls_ef7c).field_ef88 = 0;
        ((LurState &)tlsContext.tls_ef7c).field_efa4 = 1;
        ((LurState &)tlsContext.tls_ef7c).field_efac = 1;
        ((LurState &)tlsContext.tls_ef7c).field_ef98 = 1;
        ((LurState &)tlsContext.tls_ef7c).field_ef90 = 0;
        ((LurState &)tlsContext.tls_ef7c).field_efa0 = 0;
        ((LurState &)tlsContext.tls_ef7c).field_ef94 = 0;
        ((LurState &)tlsContext.tls_ef7c).field_efb0 = 1;
        ((LurState &)tlsContext.tls_ef7c).field_efa8 = 1;
        ((LurState &)tlsContext.tls_ef7c).field_ef8c = 0;
        ((LurState &)tlsContext.tls_ef7c).field_efb4 = 1;
        return 1;
    }
    return 0;
}
