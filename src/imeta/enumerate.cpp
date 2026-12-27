// build: /GS /Zc:wchar_t-
// Walks over the methods and fields of a metadata scope (imeta.obj).
#include "metadata.h"

void IMetaGetDefdFuncSyms(tagCILMETASCOPE *, unsigned long method, int);
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> g_103f998c;                     // the type that defines the entry point

// @ 0x101ef480 forced conv ?IMetaGetDefdFuncSyms@@YIXPAUtagCILMETASCOPE@@KH@Z dead=2; frame align pad
void IMetaEnumerateDefdMethods(tagCILMETASCOPE *scope, unsigned long entryPoint, int)
{
    HCORENUM typeEnum = 0;
    unsigned type = TK_TypeDef;                 // the global methods come first
    unsigned types[100], methods[100];
    unsigned long typeCount, methodCount;
    unsigned long i, j;
    for (;;) {
        HCORENUM methodEnum = 0;
        for (;;) {
            if (!methodEnum || j >= methodCount) {
                VERIFY_AT(0xfc8, scope->import->EnumMethods(&methodEnum, type, methods, 100, &methodCount) >= 0);
                if (!methodCount)
                    break;
                j = 0;
            }
            unsigned method = methods[j++];
            if (method == entryPoint)
                g_103f998c.value = type;
            IMetaGetDefdFuncSyms(scope, method, 0);
        }
        if (methodEnum) {
            scope->import->CloseEnum(methodEnum);
            methodEnum = 0;
        }
        if (type == TK_TypeDef || i >= typeCount) {
            VERIFY_AT(0xfdf, scope->import->EnumTypeDefs(&typeEnum, types, 100, &typeCount) >= 0);
            if (!typeCount)
                break;
            i = 0;
        }
        type = types[i++];
    }
    if (typeEnum)
        scope->import->CloseEnum(typeEnum);
}

// @ 0x101efd20 exact
unsigned IMetaGetClassSize(tagCILMETASCOPE *scope, unsigned long type, int *alignment)
{
    IMetaDataImport2 *import;
    unsigned fields[100];
    HCORENUM fieldEnum = 0;
    unsigned long count;
    unsigned long i = 0;
    unsigned total = 0;
    if (TokenKindOf(type) != TK_MethodDef && TokenKindOf(type) != TK_TypeDef)
        return 1;
    import = scope->import;
    unsigned long flags;
    const unsigned char *sig;
    unsigned long sigSize;
    import->GetTypeDefProps(type, 0, 0, 0, &flags, 0);
    if (flags & 0x18) {                         // laid out by the class itself
        unsigned long size;
        if (import->GetClassLayout(type, 0, 0, 0, 0, &size) >= 0)
            return size;
    }
    for (;;) {
        if (!fieldEnum || i >= count) {
            VERIFY_AT(0xd9c, import->EnumFields(&fieldEnum, type, fields, 100, &count) >= 0);
            if (!count)
                break;
            i = 0;
        }
        unsigned field = fields[i++];
        VERIFY_AT(0xda6, import->GetFieldProps(field, 0, 0, 0, 0, &flags, &sig, &sigSize, 0, 0, 0) >= 0);
        unsigned long convention;
        const unsigned char *p = sig;
        unsigned long at = CorSigUncompressData(p, &convention);
        at += IMetaSkipSigModifier(p + at, sigSize - at);
        if (!(flags & 0x10)) {                  // not static
            unsigned kind, bytes;
            IMetaConvertCorElemType(scope, sig + at, sigSize - at, &kind, &bytes, alignment);
            total += bytes;
        }
    }
    if (fieldEnum)
        import->CloseEnum(fieldEnum);
    return total;
}
