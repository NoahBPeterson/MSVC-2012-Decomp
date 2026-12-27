// May a managed function be inlined into a given caller?
#include "fleet/mdmiscw_wvm.h"
#include "context.h"

int IMetaHasSecurityCheck(tagCILMETASCOPE *scope, unsigned token);
int IMetaHasSecurityCustomAttribute(tagCILMETASCOPE *scope, unsigned token, int);
int WvmCanInlineManagedTypeMethod(tagSYMBOL *callee, tagSYMBOL *caller);

static __forceinline unsigned Bit17Of(tagSYMBOL *s) { unsigned v = s->field_3d_1; __assume(s != 0); return v; }
static __forceinline unsigned Bit20Of(tagSYMBOL *s) { unsigned v = s->field_3d_4; __assume(s != 0); return v; }
static __forceinline unsigned ImportedOf(tagSYMBOL *s) { unsigned v = s->imported; __assume(s != 0); return v; }
static __forceinline int IsMember(tagSYMBOL *s)
{
    return s->scope && s->scope->field_14 >= 0 && s->scope->field_14 <= 5;
}

// @ 0x101f63a0 exact
int WvmCanInlineEntry(tagSYMBOL *callee, tagSYMBOL *caller)
{
    CContext *state = &tlsContext;
    __assume(state != 0); // Keeps the address of the state apart from its use, as in the original.
    if (state->managed) {
        if (Bit17Of(callee) || Bit20Of(callee) || !(callee->flags5c & 0x10000))
            return 0;
        if (!ImportedOf(callee)) {
            if (IMetaHasSecurityCheck(callee->module->Scope(), callee->token))
                return 0;
            if (IMetaHasSecurityCustomAttribute(callee->module->Scope(), callee->token, IsMember(callee)))
                return 0;
            if (caller && IMetaHasSecurityCustomAttribute(caller->module->Scope(), caller->token, IsMember(callee)))
                return 0;
            if (IsMember(callee) && caller && !WvmCanInlineManagedTypeMethod(callee, caller))
                return 0;
        }
    }
    return 1;
}
