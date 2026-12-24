// build: ltcg /GS /Oi /Zc:wchar_t-
// What the inheritance graph records about a type: whether it is a value type, and which of the runtime's own
// types it is (imeta.obj).
#include "metadata.h"

extern "C" int __cdecl wcscmp(const unsigned short *, const unsigned short *);
#pragma intrinsic(wcscmp)
extern "C" __declspec(dllimport) unsigned short *__cdecl wcsstr(const unsigned short *, const unsigned short *);

struct tagOONODE {
    char field_0[0x30];
    unsigned char elementType;                  // 0x30: a CorElementType
    char field_31[3];
    unsigned hasCctor : 1;                      // 0x34
    unsigned isValueType : 1;
    unsigned hasShortcut : 1;                   // elementType says which type it is
};

// A further module of a multi-module assembly.
struct ImportNode {
    IMetaDataImport2 *import;                   // 0x00
    int field_4;
    unsigned short *name;                       // 0x08
    ImportNode *next;                           // 0x0c
};
struct ScopeModules {
    char field_0[0x14];
    ImportNode *others;                         // 0x14: of a tagCILMETASCOPE
};

// The function of scope_names.cpp. The whole-program link has to see its body: which registers it uses decides
// the order of the caller's first instructions.
__declspec(noinline) IMetaDataImport2 *sub_1013ca50(tagCILMETASCOPE *scope, unsigned long module)
{
    if (module == -1)
        return scope->import;
    ImportNode *node = ((ScopeModules *)scope)->others;
    for (; node && module; --module)
        node = node->next;
    return node->import;
}

int sub_1013d0b0(IMetaDataImport2 *import, unsigned type);

// @ 0x1013ca70 forced 0,1,3,172,173,4,5,6,7,8,9,11,13,14,15,16,17,18,20,21,22,23,24,25,26,28,30,31,32,33,34,35,37,39,40,41,42,43,44,46,48,49,50,51,52,53,55,57,58,59,60,61,62,64,66,67,68,69,70,71,73,75,76,77,78,79,80,82,84,85,86,87,88,89,91,93,94,95,96,97,98,100,102,103,104,105,106,107,109,111,112,113,114,115,116,118,120,121,122,123,124,125,127,129,130,131,132,133,134,136,139,140,141,142,143,144,146,148,149,150,151,152,153,155,159,160,161,162,163,164,166,168,169,170,171,137,138,10,19,27,36,45,54,63,72,81,90,99,74,157,158,108,117,126,128,135,145,154,165,29,38,65,92,101,110,119,167,12,47,56,83,147,156/2
void IMetaSetTypeProperties(tagOONODE *node, unsigned type, tagCILMETASCOPE *scope, int module)
{
    IMetaDataImport2 *import = sub_1013ca50(scope, module);
    unsigned short name[20];
    if (TokenKindOf(type) != TK_TypeRef)
        import->GetTypeDefProps(type, name, 20, 0, 0, 0);
    else
        import->GetTypeRefProps(type, 0, name, 20, 0);
    if (wcsstr(name, L"System.") == name) {
        const unsigned short *shortName = name + 7;
        int kind;                               // not set when the type has none, as in the original
        int known = 1;
        node->isValueType = 1;
        if (!wcscmp(shortName, L"Void"))
            kind = 1;
        else if (!wcscmp(shortName, L"Boolean"))
            kind = 2;
        else if (!wcscmp(shortName, L"Char"))
            kind = 3;
        else if (!wcscmp(shortName, L"SByte"))
            kind = 4;
        else if (!wcscmp(shortName, L"Byte"))
            kind = 5;
        else if (!wcscmp(shortName, L"Int16"))
            kind = 6;
        else if (!wcscmp(shortName, L"UInt16"))
            kind = 7;
        else if (!wcscmp(shortName, L"Int32"))
            kind = 8;
        else if (!wcscmp(shortName, L"UInt32"))
            kind = 9;
        else if (!wcscmp(shortName, L"Int64"))
            kind = 10;
        else if (!wcscmp(shortName, L"UInt64"))
            kind = 11;
        else if (!wcscmp(shortName, L"Single"))
            kind = 12;
        else if (!wcscmp(shortName, L"Double"))
            kind = 13;
        else if (!wcscmp(shortName, L"String")) {
            kind = 14;
            node->isValueType = 0;
        } else if (!wcscmp(shortName, L"Object")) {
            kind = 0x1c;
            node->isValueType = 0;
        } else if (!wcscmp(shortName, L"IntPtr"))
            kind = 0x18;
        else if (!wcscmp(shortName, L"UIntPtr"))
            kind = 0x19;
        else if (!wcscmp(shortName, L"ValueType")) {
            known = 0;
            node->isValueType = 1;
        } else {
            known = 0;
            node->isValueType = sub_1013d0b0(import, type);
        }
        node->hasShortcut = known;
        if (known)
            node->elementType = kind;
    } else {
        node->hasShortcut = 0;
        node->isValueType = sub_1013d0b0(import, type);
    }
}
