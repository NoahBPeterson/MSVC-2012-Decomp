// build: /Zc:wchar_t-
#include "imeta_internal.h"

__declspec(noreturn) void assert(const unsigned short *, int);
__declspec(noreturn) void __cdecl fatal(int, ...);
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103f9990;
long __stdcall GetAssemblyRefForMSCORLIB(IMetaDataEmit *, unsigned *);
IMetaDataImport2 *sub_1013ca50(tagCILMETASCOPE *, unsigned long);

// @ 0x1013ca10 exact
int IMetaTypeHasCCTor(tagCILMETASCOPE *scope, int module, unsigned type)
{
    unsigned method = 0x06000000;
    sub_1013ca50(scope, module)->FindMethod(type, L".cctor", 0, 0, &method);
    return (method & 0x00ffffff) != 0;
}

// @ 0x1013c480 forced 0,3,4,1,2
unsigned IMetaGetClassFromMember(tagCILMETASCOPE *scope, unsigned member)
{
    unsigned owner;
    unsigned kind = member & 0xff000000;
    if (kind == 0x04000000 || kind == 0x06000000)
        scope->p18->GetMemberProps(member, &owner, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    else
        scope->p18->GetMemberRefProps(member, &owner, 0, 0, 0, 0, 0);
    return owner;
}

// @ 0x101b3fc0 forced 0,2,4,1/3; speed off
int IMetaTokenIsDefOfMethodSpec(tagCILMETASCOPE *scope, unsigned long token, unsigned long spec)
{
    if (g_103f9990.value)
        fatal(354);
    unsigned method;
    if (scope->p18->GetMethodSpecProps(spec, &method, 0, 0) < 0)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x164b);
    return method == token;
}

// @ 0x100c6490 forced 0,2/1
unsigned IMetaGetMSCorLibScope(tagCILMETASCOPE *scope)
{
    unsigned token;
    if (GetAssemblyRefForMSCORLIB(scope->p1c, &token) < 0)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x232);
    return token;
}

// @ 0x100c4b50 forced 0,2,4,1/3
unsigned long IMetaClassToken(tagCILMETASCOPE *scope, const unsigned short *name)
{
    if (!scope->mscorlib)
        scope->mscorlib = IMetaGetMSCorLibScope(scope);
    unsigned token;
    IMetaDataEmit *emit = scope->p1c;
    if (emit->methods->DefineTypeRefByName(emit, scope->mscorlib, name, &token) < 0)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x24c);
    return token;
}

// @ 0x100c4c10 forced 0,2/1
void IMetaGetSystemMethod(tagCILMETASCOPE *scope, const unsigned short *type, const unsigned short *name,
                          void *signature, int size, unsigned *method)
{
    unsigned owner = IMetaClassToken(scope, type);
    IMetaDataEmit *emit = scope->p1c;
    if (emit->methods->DefineMemberRef(emit, owner, name, signature, size, method) < 0)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x25f);
}

// @ 0x100f1980 forced 0,2/1
unsigned IMetaEmitSig(tagCILMETASCOPE *scope, unsigned char *signature, unsigned size)
{
    unsigned token;
    IMetaDataEmit *emit = scope->p1c;
    if (emit->methods->GetTokenFromSig(emit, signature, size, &token) < 0)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x1d3);
    return token;
}
