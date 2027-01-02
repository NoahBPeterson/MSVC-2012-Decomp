// build: /Oi /Zc:wchar_t-
#include <wchar.h>
#include "accesscontrolled.h"

struct Import {
    virtual void __stdcall slot0() = 0;
    virtual void __stdcall slot1() = 0;
    virtual void __stdcall Release() = 0;
};
struct ImportNode {
    Import *reader;
    unsigned field_4, field_8;
    ImportNode *next;
};
struct tagCILMETASCOPE {
    char field_0[0x14];
    ImportNode *readers;
    Import *metadata;
    unsigned field_1c;
    Import *assembly;
    char field_24[0x10];
    int borrowed;
};
struct tagASSEMBLYLIST {
    unsigned field_0;
    unsigned short *name, *path;
    unsigned token;
    tagCILMETASCOPE scope;
    tagASSEMBLYLIST *next;
};
struct comment {
    comment *next;
    int kind;
    char *text;
};
class NoValidation;
extern AccessControlled<tagASSEMBLYLIST *, NoValidation> AssemblyList;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<comment *, ValidateNoWorkerWrite> Comment_list;
int CoffAddAssembly(char *, tagASSEMBLYLIST **);
void IMetaOpenImportedScope(tagASSEMBLYLIST *, unsigned short *);

// @ 0x1013c090 forced 0,1,6,7,2,5,3,4,8,9,10,11
void IMetaGetImportedMetaData()
{
    if (!Ltcg.value) {
        for (comment *item = Comment_list.value; item; item = item->next) {
            tagASSEMBLYLIST *entry;
            if (item->kind == 13 && CoffAddAssembly(item->text, &entry))
                IMetaOpenImportedScope(entry, entry->path);
        }
    } else {
        for (tagASSEMBLYLIST *entry = AssemblyList.value; entry; entry = entry->next)
            IMetaOpenImportedScope(entry, entry->path);
    }
}

// @ 0x1013d3b0 forced 0,3,4,5,6,7,9,10,11,1,2,12,14,15,13,8; speed off
tagCILMETASCOPE *IMetaFindAssemblyByName(const unsigned short *name, unsigned token)
{
    for (tagASSEMBLYLIST *entry = AssemblyList.value; entry; entry = entry->next) {
        if (entry->name && !wcscmp(entry->name, name)) {
            entry->token = token;
            return &entry->scope;
        }
    }
    return 0;
}

// @ 0x101b25f0 forced 0,1,2,3,4,5,6,7,8,9,10,14,15,16,17,11,12,13
void IMetaCloseImportedScopes()
{
    for (tagASSEMBLYLIST *entry = AssemblyList.value; entry; entry = entry->next) {
        tagCILMETASCOPE &scope = entry->scope;
        if (scope.metadata) {
            if (!scope.borrowed)
                scope.metadata->Release();
            scope.metadata = 0;
        }
        if (scope.assembly) {
            if (!scope.borrowed)
                scope.assembly->Release();
            scope.assembly = 0;
        }
        for (ImportNode *node = scope.readers; node; node = node->next) {
            if (!scope.borrowed)
                node->reader->Release();
            node->reader = 0;
        }
        scope.readers = 0;
    }
}
