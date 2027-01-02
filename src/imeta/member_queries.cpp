// build: /GS /Zc:wchar_t-
// Questions about members and types of a metadata scope (imeta.obj).
#include "metadata.h"

long ooParentFromTypeSpec(IMetaDataImport2 *, unsigned spec, unsigned long *, unsigned *parent);
unsigned long IMetaGetMemberFlags(tagCILMETASCOPE *, unsigned member);

// @ 0x101f0250 exact
unsigned long IMetaGetFieldTypeDefToken(tagCILMETASCOPE *scope, unsigned long field)
{
    unsigned type;
    if (TokenKindOf(field) == TK_FieldDef) {
        VERIFY_AT(0x137f, scope->import->GetFieldProps(field, &type, 0, 0, 0, 0, 0, 0, 0, 0, 0) >= 0);
    } else {
        VERIFY_AT(0x1388, scope->import->GetMemberRefProps(field, &type, 0, 0, 0, 0, 0) >= 0);
    }
    return type;
}

// @ 0x101efcb0 exact
CorElementType IMetaGetBaseTypeFromTypeSpec(tagCILMETASCOPE *scope, unsigned spec, unsigned *type)
{
    const unsigned char *sig;
    unsigned long size;
    VERIFY_AT(0x764, scope->import->GetTypeSpecFromToken(spec, &sig, &size) >= 0);
    unsigned long at = IMetaSkipSigModifier(sig, size);
    const unsigned char *p = sig;
    CorElementType kind = ELEMENT_TYPE_ARRAY;
    switch (p[at]) {
    case ELEMENT_TYPE_ARRAY:
        return kind;
    case ELEMENT_TYPE_GENERICINST:
        CorSigUncompressToken(p + 2 + at, type);
        kind = ELEMENT_TYPE_GENERICINST;
    }
    return kind;
}

// @ 0x101f14c0 exact
int IMetaHasClassSecurityCheckHelper(tagCILMETASCOPE *scope, unsigned member)
{
    unsigned type = IMetaGetClassFromMember(scope, member);
    if (TokenKindOf(type) == TK_TypeRef)
        type = IMetaResolveTypeRef(scope, type, scope);
    if (!TokenIsNil(type) && TokenKindOf(type) == TK_TypeDef) {
        unsigned long flags;
        scope->import->GetTypeDefProps(type, 0, 0, 0, &flags, 0);
        if (flags & 0x40000)
            return 1;
    }
    return 0;
}

static __forceinline unsigned long CallingConvention(const unsigned char *sig)
{
    unsigned long convention = 0;
    CorSigUncompressData(sig, &convention);
    return convention;
}

// @ 0x101ee6e0 forced 0,6,1,2,3,4,5,7
int IMetaCanInlineSecurity(tagCILMETASCOPE *callerScope, unsigned caller, tagCILMETASCOPE *calleeScope, unsigned callee)
{
    unsigned long callerFlags, callerImpl;
    callerScope->import->GetMethodProps(caller, 0, 0, 0, 0, &callerFlags, 0, 0, 0, &callerImpl);
    if (callerFlags & 0x4000)
        return 0;
    if (IMetaHasClassSecurityCheckHelper(callerScope, caller))
        return 0;
    unsigned long flags, implFlags;
    const unsigned char *sig;
    calleeScope->import->GetMethodProps(callee, 0, 0, 0, 0, &flags, &sig, 0, 0, &implFlags);
    if (IMetaHasClassSecurityCheckHelper(calleeScope, callee) || (flags & 0x4000) || (implFlags & 0x28))
        return 0;
    return (CallingConvention(sig) & 5) == 0;
}

// @ 0x101f1700 exact
int IMetaIsDirectAncestor(tagCILMETASCOPE *scope, unsigned ancestor, tagCILMETASCOPE *typeScope, unsigned type)
{
    if (TokenIsNil(ancestor) || TokenIsNil(type))
        return 0;
    unsigned parent;
    typeScope->import->GetTypeDefProps(type, 0, 0, 0, 0, &parent);
    if (TokenKindOf(parent) == TK_TypeSpec) {
        unsigned long n = 0;
        VERIFY_AT(0x686, ooParentFromTypeSpec(typeScope->import, parent, &n, &parent) >= 0);
    }
    if (!TokenIsNil(parent) && TokenKindOf(parent) == TK_TypeRef)
        parent = IMetaResolveTypeRef(typeScope, parent, scope);
    return ancestor == parent;
}

// @ 0x101f0120 exact
void IMetaGetFieldInfo(tagCILMETASCOPE *scope, unsigned long field, unsigned *type, unsigned *bytes, tagCORSIG **out, int)
{
    const unsigned char *sig;
    unsigned long size;
    if (TokenKindOf(field) == TK_FieldDef) {
        VERIFY_AT(0x133e, scope->import->GetFieldProps(field, 0, 0, 0, 0, 0, &sig, &size, 0, 0, 0) >= 0);
    } else {
        VERIFY_AT(0x1349, scope->import->GetMemberRefProps(field, 0, 0, 0, 0, &sig, &size) >= 0);
    }
    const unsigned char *p = sig;
    tagCORSIG *typeSig;                         // first holds the calling convention, which nobody needs
    unsigned long n = CorSigUncompressData(p, (unsigned long *)&typeSig);
    size -= n;
    IMetaGetTypeSig(p + n, size, &typeSig, 8);
    if (out)
        *out = typeSig;
    if (type && bytes)
        IMetaConvertCorElemType(scope, typeSig->data, typeSig->length, type, bytes, 0);
}

// @ 0x101f0dd0 exact
unsigned IMetaGetTokenFromMemberRef(tagCILMETASCOPE *scope, unsigned ref)
{
    unsigned short name[0x101e];
    unsigned member = 0;
    unsigned parent;
    unsigned type;
    const unsigned char *sig;
    unsigned long size;
    scope->import->GetMemberRefProps(ref, &parent, name, 0x101e, 0, &sig, &size);
    if (TokenKindOf(parent) != TK_TypeRef) {
        if (TokenKindOf(parent) == TK_FieldDef || TokenKindOf(parent) == TK_MethodDef)
            return parent;
        if (TokenKindOf(parent) == TK_TypeSpec) {
            if (IMetaGetBaseTypeFromTypeSpec(scope, parent, &type) == ELEMENT_TYPE_GENERICINST)
                parent = type;
            else
                return TK_TypeSpec;
        }
        if (scope->import->FindMember(parent, name, sig, size, &member) >= 0)
            return member;
    }
    return 0;
}

// @ 0x101f0a20 forced 0,1,2,3,4,5,6,7,8,20,9,10,11,12,13,14,15,16,17,18,19
char IMetaGetMethodType(tagCILMETASCOPE *scope, unsigned long token)
{
    if (TokenKindOf(token) == TK_MethodSpec) {
        if (g_103f9990.value)
            fatal(354);
        VERIFY_AT(0xffb, scope->import->GetMethodSpecProps(token, (unsigned *)&token, 0, 0) >= 0);
    }
    if (TokenKindOf(token) == TK_MemberRef)
        return -1;
    unsigned type;
    unsigned long flags;
    VERIFY_AT(0x1007, scope->import->GetMethodProps(token, &type, 0, 0, 0, &flags, 0, 0, 0, 0) >= 0);
    if (type != TK_TypeDef) {
        unsigned long typeFlags;
        VERIFY_AT(0x100c, scope->import->GetTypeDefProps(type, 0, 0, 0, &typeFlags, 0) >= 0);
        if (typeFlags & 0x20)
            return 0;
        if (flags & 0x10)
            return 3;
        if (flags & 0x40)
            return 2;
        return 1;
    }
    return 6;
}

// @ 0x101f0770 exact
unsigned long IMetaGetInlineeMemberFlags(tagCILMETASCOPE *scope, unsigned member, unsigned caller)
{
    unsigned long flags = IMetaGetMemberFlags(scope, member);
    if ((flags & 7) == 1 || (flags & 7) == 0)
        return flags;
    unsigned type = IMetaGetClassFromMember(scope, member);
    if (TokenKindOf(type) == TK_TypeRef)
        type = IMetaResolveTypeRef(scope, type, scope);
    // The access of an enclosing class limits the member's own.
    while (type != caller) {
        if (TokenIsNil(type) || TokenKindOf(type) != TK_TypeDef)
            break;
        unsigned long typeFlags;
        scope->import->GetTypeDefProps(type, 0, 0, 0, &typeFlags, 0);
        unsigned long access = typeFlags & 7;
        if (access < 2)
            break;
        if (access == 3) {
            flags = flags & ~7 | 1;
            break;
        }
        if ((flags & 7) != 2) {
            if (access == 6)
                flags = flags & ~7 | 2;
            else if ((flags & 7) != 4) {
                if (access == 4)
                    flags = flags & ~7 | 4;
                else if ((flags & 7) != 5 && access == 7)
                    flags = flags & ~7 | 5;
            }
        }
        if (scope->import->GetNestedClassProps(type, &type) < 0)
            break;
        if (TokenKindOf(type) == TK_TypeRef)
            type = IMetaResolveTypeRef(scope, type, scope);
    }
    return flags;
}
