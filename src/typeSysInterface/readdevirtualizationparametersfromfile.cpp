// Reads the type ids and names that stay open for devirtualization from the parameter file.
#include <stdio.h>
#include <string.h>
#include "accesscontrolled.h"
#pragma intrinsic(strcmp)
struct tagBV;
struct tagRICHTYPE { unsigned id; };
void SbvSetBit(tagBV *, unsigned long);
extern char g_103faa00[];
namespace TypeSystem {
extern AccessControlled<char, ValidateNoWorkerWrite> devirtParamFileName[260];
extern AccessControlled<int, ValidateNoWorkerWrite> fTypesAreClosedByDefault;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> closenessExceptions;
tagRICHTYPE *GetTypeWithId(unsigned);
char *GetTypeName(tagRICHTYPE *);
// @ 0x101b3940 forced 0,26/1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25; frame align pad
void ReadDevirtualizationParametersFromFile()
{
    if (devirtParamFileName[0].value == 0)
        return;
    FILE *file = _fsopen((char *)devirtParamFileName, "r", 0x20);
    if (!file) {
        printf("Devirtualization parameter file '%s' not opened.\n", (char *)devirtParamFileName);
        return;
    }
    if (fTypesAreClosedByDefault.value) {
        unsigned id;
        unsigned a, b, length;
        int count;
        while ((count = fscanf_s(file, "%u %u %u %u", &id, &a, &b, &length)) != -1) {
            if (count != 4) {
                wprintf(L"Reading error in '%s'\n", (char *)devirtParamFileName);
                break;
            }
            count = fscanf_s(file, "%s", g_103faa00, length + 1);
            if (count == -1 || count != 1) {
                wprintf(L"Reading error in '%s'.\n", (char *)devirtParamFileName);
                break;
            }
            tagRICHTYPE *type = GetTypeWithId(id);
            if (type) {
                char *name = GetTypeName(type);
                if (name && !strcmp(name, g_103faa00))
                    SbvSetBit(closenessExceptions.value, type->id);
            }
        }
    }
    fclose(file);
}
}
