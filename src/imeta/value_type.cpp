// build: /GS /Zc:wchar_t-
// Tells value types from classes by the name of what they extend (imeta.obj).
#include "metadata.h"

extern "C" int __cdecl wcscmp(const unsigned short *, const unsigned short *);
#pragma intrinsic(wcscmp)

// @ 0x1013d0b0 forced 0,2,3,4,7,8,9,10,11,12,14,15,16,17,18,19,20,22,23,24,26,27,5,6,13,25,21/1
int sub_1013d0b0(IMetaDataImport2 *import, unsigned type)
{
    unsigned base;
    unsigned short name[17];                    // room for the longer of the two names
    if (TokenKindOf(type) == TK_TypeRef)
        return 0;
    import->GetTypeDefProps(type, 0, 0, 0, 0, &base);
    if (TokenIsNil(base))
        return 0;
    if (TokenKindOf(base) == TK_TypeRef)
        import->GetTypeRefProps(base, 0, name, 17, 0);
    else if (TokenKindOf(base) == TK_TypeDef)
        import->GetTypeDefProps(base, name, 17, 0, 0, &base);
    else
        return 0;
    return wcscmp(name, L"System.ValueType") == 0 || wcscmp(name, L"System.Enum") == 0;
}
