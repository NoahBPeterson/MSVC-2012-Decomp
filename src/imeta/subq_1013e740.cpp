// build: ltcg /Ob1 /Zc:wchar_t-
// IMetaGetTypeSigFromToken: the type signature that names a token as a CORSIG,
// optionally prefixed by a CorElementType byte.
#include "metadata.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagOOHASH;
struct tagOONODE {
    char field_0[0x30];
    unsigned char kind;
    char field_31[3];
    unsigned char flags_34;
};
struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;          // 0x2f4
    tagOOHASH *typeHash;            // 0x328
};
int ooTypeHasShortcut(tagOOHASH *, unsigned token, CorElementType *);
tagOONODE *ooFindType(tagOOHASH *, unsigned token);
unsigned long CorSigCompressToken(unsigned token, void *out);
void IMetaGetMethodSigFromToken(tagCILMETASCOPE *, unsigned long token, const unsigned char **sig, unsigned long *size);

// The bodies of this one and of CorSigCompressToken are those of oograph/shortcut.cpp and imeta.cpp. They stand here
// because the linked compiler saw that neither keeps the address it is given.
__declspec(noinline) int ooTypeHasShortcut(tagOOHASH *hash, unsigned token, CorElementType *type)
{
    if (TokenKindOf(token) != TK_TypeSpec) {
        tagOONODE *node = ooFindType(hash, token);
        if (node->flags_34 & 4) {
            *type = (CorElementType)node->kind;
            return 1;
        }
    }
    return 0;
}

static __forceinline unsigned long PutElementType(CorElementType type, unsigned char *out)
{
    *out = (unsigned char)type;
    return 1;
}
static __forceinline int IsValueType(tagOONODE *node)
{
    unsigned char bit = node->flags_34 & 2;
    __assume(node != 0);
    return bit;
}

// @ 0x1013e740 forced 0,1,21,23,25,26,27,2,12,13,15,19,20,14,22/3,4,6,8,11,9~,7,5,10,16,17,18,24; corder _spare < _value < _mod$1
tagCORSIG *IMetaGetTypeSigFromToken(tagMOD *mod, unsigned token, int withPrefix, CorElementType prefix)
{
    tagCILMETASCOPE *scope = &mod->scope;
    tagCORSIG *result = 0;
    const unsigned char *sig;
    unsigned long size = 0;
    unsigned long spare;            // the compressed token, later the bytes to copy
    unsigned at = 0;

    do {
        unsigned kind = TokenKindOf(token);
        if (kind == TK_TypeSpec) {
            scope->import->GetTypeSpecFromToken(token, &sig, &size);
            break;
        }
        if (kind == TK_TypeRef || kind == TK_TypeDef) {
            unsigned long value;    // the shortcut, or the size of the compressed token
            if (ooTypeHasShortcut(mod->typeHash, token, (CorElementType *)&value)) {
                size = (withPrefix != 0) + 1;
                result = (tagCORSIG *)getmem(0, size + 4);
                if (withPrefix)
                    at += PutElementType(prefix, result->data + at);
                result->data[at] = (unsigned char)value;
            } else {
                value = CorSigCompressToken(token, &spare);
                size = (withPrefix != 0) + 1 + value;
                result = (tagCORSIG *)getmem(0, size + 4);
                if (withPrefix)
                    at += PutElementType(prefix, result->data + at);
                int isValue = IsValueType(ooFindType(mod->typeHash, token));
                __assume(isValue <= 2);      // these two keep the choice in 32 bits, as in the original
                CorElementType type = isValue ? ELEMENT_TYPE_VALUETYPE : (CorElementType)0x12;
                __assume(type != 0);
                at += PutElementType(type, result->data + at);
                memcpy(result->data + at, &spare, value);
            }
            result->length = size;
        } else if (kind == TK_FieldDef) {
            scope->import->GetFieldProps(token, 0, 0, 0, 0, 0, &sig, &size, 0, 0, 0);
            // volatile, here and below: the original reads and steps these in memory
            const unsigned char *start = *(const unsigned char *volatile *)&sig;
            sig = start + 1;
            --size;
        } else if (kind == TK_MethodDef) {
            IMetaGetMethodSigFromToken(scope, token, &sig, &size);
            break;
        } else if (kind == TK_MemberRef) {
            scope->import->GetMemberRefProps(token, 0, 0, 0, 0, &sig, &size);
            if (*sig != 6)
                break;
            ++sig;
            --size;
        } else {
            return 0;
        }
        _ReadWriteBarrier();                // keeps the test, which the stores through result decide
        if (result)
            return result;
    } while (0);

    spare = *(volatile unsigned long *)&size;
    if (withPrefix)
        ++*(volatile unsigned long *)&size;
    result = (tagCORSIG *)getmem(0, size + 4);
    if (withPrefix)
        at += PutElementType(prefix, result->data + at);
    memcpy(result->data + at, sig, spare);
    result->length = size;
    return result;
}

// Kept behind the function above: its cold piece ends where the next one starts.
__declspec(noinline) unsigned long CorSigCompressToken(unsigned token, void *out)
{
    unsigned long kind = TokenKindOf(token);
    unsigned long index = token & 0xffffff;
    if (index > 0x3ffffff)
        return (unsigned long)-1;
    unsigned long compressed = index << 2;
    if (kind == TK_TypeRef)
        compressed |= 1;
    else if (kind == TK_TypeSpec)
        compressed |= 2;
    else if (kind == 0x72000000)
        compressed |= 3;
    return CorSigCompressData(compressed, out);
}
