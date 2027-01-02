// build: /Zc:wchar_t-
#include <wchar.h>
#include "accesscontrolled.h"

struct tagCILMETASCOPE {
    char field_0[0x34];
    int borrowed;
};
struct tagASSEMBLYLIST {
    unsigned field_0;
    unsigned short *name, *path;
    unsigned token;
    tagCILMETASCOPE scope;
    tagASSEMBLYLIST *next;
};
class NoValidation;
extern AccessControlled<tagASSEMBLYLIST *, NoValidation> AssemblyList;
char *getmem(unsigned, unsigned);

// @ 0x1013d730 forced 0,1,2,7,8,3,4,5,6,10,11/9; shrinkwrap off
tagCILMETASCOPE *IMetaFindAssemblyByWeakName(unsigned short *name, unsigned token)
{
    tagASSEMBLYLIST *entry = AssemblyList.value;
    unsigned i = 0;
    while (name[i] != ',')
        ++i;
    name[i] = 0;
    for (; entry; entry = entry->next) {
        unsigned short *candidate = entry->name;
        if (candidate && wcsstr(candidate, name) == candidate) {
            tagASSEMBLYLIST *alias = (tagASSEMBLYLIST *)getmem(0x20, sizeof(*alias));
            *alias = *entry;
            alias->token = token;
            alias->scope.borrowed = 1;
            alias->name = name;
            entry->next = alias;
            return &alias->scope;
        }
    }
    return 0;
}
