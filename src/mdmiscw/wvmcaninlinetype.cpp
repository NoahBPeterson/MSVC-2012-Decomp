// build: ltcg
// May a method of a managed type be inlined into a method of another type or module, as far as access rights go?
#include "fleet/mdmiscw_wvm.h"
#include "context.h"

struct InlineeUse {
    InlineeUse *next;
    union { tagSYMBOL *sym; unsigned long key; };
    char field_8[2];
    unsigned char field_a_0 : 1;                     // sym, not key
};
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;                               // +4
    char field_8[0x14 - 8];
    InlineeUse *uses;
};

int IMetaCanInlineSecurity(tagCILMETASCOPE *callerScope, unsigned callerToken, tagCILMETASCOPE *scope, unsigned token);
unsigned IMetaGetClassFromMember(tagCILMETASCOPE *scope, unsigned token);
tagOONODE *ooFindType(tagOOHASH *classes, unsigned token);
unsigned IMetaFindTypeFromScope(tagCILMETASCOPE *scope, tagCILMETASCOPE *from, unsigned token);
int WvmIsBaseClassInitialization(tagCILMETASCOPE *callerScope, unsigned callerClass, unsigned caller,
                                 tagCILMETASCOPE *scope, unsigned cls, unsigned token);
int IMetaIsConstructor(tagCILMETASCOPE *scope, unsigned token);
unsigned long IMetaGetMemberFlags(tagCILMETASCOPE *scope, unsigned token);
tagSYMBOL *symlook(unsigned long key, tagMOD *module);
int IMetaIsTypeToken(unsigned token);
unsigned IMetaGetTokenFromMemberRef(tagCILMETASCOPE *scope, unsigned token);
int WvmIsKnownPublicMember(tagCILMETASCOPE *scope, unsigned, unsigned token);
unsigned long IMetaGetInlineeMemberFlags(tagCILMETASCOPE *scope, unsigned token, unsigned cls);
int ooIsAncestorToken(tagOOHASH *classes, unsigned token, unsigned ancestor);

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

// The body of src/cg/edges.cpp: the caller below relies on this callee leaving edx alone.
__declspec(noinline) tagCALLGRAPHNODE *CgFindNode(tagSYMBOL *sym)
{
    for (tagCALLGRAPHNODE *n = CGnodes.value; n; n = n->next)
        if (n->symbol == sym)
            return n;
    return 0;
}

enum {
    TOKEN_MODULE_TYPE = 0x2000000, TOKEN_TYPE_MASK = 0xff000000, TOKEN_FIELD = 0x4000000, TOKEN_METHOD = 0x6000000,
    TOKEN_MEMBERREF = 0xa000000, TOKEN_TYPESPEC = 0x1b000000,
};

static __forceinline tagOOHASH *Classes(tagMOD *module)
{
    __assume(module != 0);
    return module->classes;
}

static __forceinline tagCILMETASCOPE *ScopeOf(tagMOD *module)
{
    __assume(module != 0);
    return &module->scope;
}

// The assertion keeps the mask apart from the comparison, which looks at the low byte only.
static __forceinline int AllOf(unsigned long flags, unsigned char mask)
{
    unsigned long set = flags & mask;
    __assume(mask != 0);
    return (unsigned char)set == mask;
}

// @ 0x101f6560 forced conv ?WvmIsKnownPublicMember@@YIHPAUtagCILMETASCOPE@@II@Z dead=1; reg sym esi; frame align pad; reg set#2 ecx
int WvmCanInlineManagedTypeMethod(tagSYMBOL *callee, tagSYMBOL *caller)
{
    tagCILMETASCOPE *scope = ScopeOf(callee->module);
    tagCILMETASCOPE *callerScope = ScopeOf(caller->module);
    unsigned token = callee->token_9e;
    unsigned callerToken = caller->token_9e;
    if (!IMetaCanInlineSecurity(callerScope, callerToken, scope, token))
        return 0;
    unsigned cls = IMetaGetClassFromMember(scope, token);
    unsigned callerClass = IMetaGetClassFromMember(callerScope, callerToken);
    if (ooFindType(Classes(callee->module), cls)->field_34_3)
        return 0;
    if (callerClass != TOKEN_MODULE_TYPE) {
        if (scope == callerScope) {
            if (cls == callerClass)
                return 1;
        } else if (cls == IMetaFindTypeFromScope(scope, callerScope, callerClass))
            return 1;
        if (WvmIsBaseClassInitialization(callerScope, callerClass, callerToken, scope, cls, token) && FWvmSafe.value)
            return 0;
    }
    int beforeInit = ooFindType(Classes(callee->module), cls)->field_34_0;
    if (IMetaIsConstructor(scope, token) && beforeInit)
        return 0;
    if ((IMetaGetMemberFlags(scope, token) & 0x10) && beforeInit)
        return 0;
    if (cls == TOKEN_MODULE_TYPE)
        return 1;
    if (!CGnodes.value)
        return 0;
    for (InlineeUse *use = CgFindNode(callee)->uses; use; use = use->next) {
        tagSYMBOL *sym;
        if (use->field_a_0)
            sym = use->sym;
        else {
            if (!use->key)
                continue;
            sym = symlook(use->key, callee->module);
        }
        tagCILMETASCOPE *symScope = ScopeOf(sym->module);
        if (!(sym->flags & SYMBOL_HAS_TOKEN))
            continue;
        unsigned member = sym->kind == 4 ? ((SymbolScope *)sym->field_54_symbol)->token : sym->token;
        if (IMetaIsTypeToken(member))
            continue;
        if ((member & TOKEN_TYPE_MASK) == TOKEN_MEMBERREF) {
            unsigned definition = IMetaGetTokenFromMemberRef(symScope, member);
            if (!definition) {
                unsigned memberClass = IMetaGetClassFromMember(symScope, member);
                if (!(memberClass & 0xffffff))
                    continue;
                if (!WvmIsKnownPublicMember(symScope, memberClass, member))
                    return 0;
                continue;
            }
            if (definition == TOKEN_TYPESPEC)
                continue;
            member = definition;
        }
        if ((member & TOKEN_TYPE_MASK) != TOKEN_FIELD && (member & TOKEN_TYPE_MASK) != TOKEN_METHOD)
            continue;
        unsigned long access = IMetaGetInlineeMemberFlags(symScope, member, callerClass);
        if (!access)
            return 0;
        if (AllOf(access, 6) || AllOf(access, 3))
            continue;
        if (AllOf(access, 5)) {
            if (IMetaGetClassFromMember(symScope, member) & 0x1000000)
                ; // Falls out to the checks below; this way round for the order of the two jumps.
            else
                continue;
        } else if (!((unsigned char)access & 6)) {
            if (access & 1)
                return 0;
            continue;
        }
        unsigned ancestor = IMetaGetClassFromMember(callerScope, callerToken);
        unsigned memberClass = FWvmSafe.value ? cls : IMetaGetClassFromMember(symScope, member);
        CContext *state = &tlsContext;
        __assume(state != 0); // Keeps the address of the state apart from its use, as in the original.
        if (!state->module->classes)
            return 0;
        if (scope != callerScope) {
            ancestor = IMetaFindTypeFromScope(scope, callerScope, ancestor);
            if (!(ancestor & 0xffffff))
                return 0;
        }
        if (!ooIsAncestorToken(Classes(callee->module), memberClass, ancestor))
            return 0;
        if (access & 1)
            return 0;
    }
    return 1;
}
