// build: /GS /Zc:wchar_t-
// Reads the type-system configuration file: default closedness, the easy-debug switch, dump and devirtualization file names and the open types.
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "accesscontrolled.h"
struct tagBV;
struct tagRICHTYPE { unsigned id; };
void SbvSetBit(tagBV *, unsigned long);
namespace TypeSystem {
extern AccessControlled<int, ValidateNoWorkerWrite> fTypesAreClosedByDefault;
extern AccessControlled<int, ValidateNoWorkerWrite> fEasyDebugHelper;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> closenessExceptions;
extern AccessControlled<char, ValidateNoWorkerWrite> typeDumpFileName[260];
extern AccessControlled<char, ValidateNoWorkerWrite> devirtParamFileName[260];
void SetDefaultConfiguration();
tagRICHTYPE *GetTypeWithVftables(const char *);
// Parses the whole file; false after the first error, which it has already reported.
static __forceinline bool ParseConfiguration(wchar_t *const name, char *word)
{
    FILE *file;
    errno_t error = _wfopen_s(&file, name, L"r");
    if (error) {
        wprintf(L"Configuration file '%s' not opened. Error number: %d.\n", name, error);
        return false;
    }
    int seenDefault = 0;
    int seenOpen = 0;
    int seenDump = 0;
    int seenDevirt = 0;
    int seenDebug = 0;
    while (fscanf_s(file, "%s", word, 0x800) != -1) {
        if (!_strcmpi("defaultCloseness", word)) {
            if (seenDefault) {
                wprintf(L"Error in '%s': multiple definitions for defaultCloseness.\n", name);
                return false;
            }
            if (fscanf_s(file, " = %s", word, 0x800) == -1) {
                wprintf(L"Error in '%s': illegal format for setting defaultCloseness\n", name);
                wprintf(L"    Expected format: defaultCloseness = closed/open\n");
                return false;
            }
            int closed = memcmp("closed", word, 7);
            if (closed && memcmp("open", word, 5)) {
                wprintf(L"Error in '%s': illegal format for setting defaultCloseness\n", name);
                wprintf(L"    Expected format: defaultCloseness = closed/open\n");
                return false;
            }
            fTypesAreClosedByDefault.value = closed == 0;
            seenDefault = 1;
        } else if (!_strcmpi("easyDebugHelper", word)) {
            if (seenDebug) {
                wprintf(L"Error in '%s': multiple definitions for easyDebugHelper.\n", name);
                return false;
            }
            if (fscanf_s(file, " = %s", word, 0x800) == -1 || _strcmpi("true", word) && _strcmpi("false", word)) {
                wprintf(L"Error in '%s': illegal format for setting easyDebugHelper\n", name);
                wprintf(L"    Expected format: easyDebugHelper = true/false\n");
                return false;
            }
            int differs = memcmp("true", word, 5);
            __assume(differs != 0x7fffffff);
            seenDebug = 1;
            fEasyDebugHelper.value = differs == 0;
        } else if (!_strcmpi("dumpTypesToFile", word)) {
            if (seenDump) {
                wprintf(L"Error in '%s': multiple definitions for dumpTypesToFile.\n", name);
                return false;
            }
            if (fscanf_s(file, " = %s", word, 0x800) == -1) {
                wprintf(L"Error in '%s': illegal format for setting dumpTypesToFile\n", name);
                wprintf(L"    Expected format, for example: dumpTypesToFile = \"c:\\abc\\def\\g.txt\n\"");
                return false;
            }
            strcpy_s((char *)typeDumpFileName, 0x104, word);
            seenDump = 1;
        } else if (!_strcmpi("devirtualizationParamFile", word)) {
            if (seenDevirt) {
                wprintf(L"Error in '%s': multiple definitions for devirtualizationParamFile.\n", name);
                return false;
            }
            if (fscanf_s(file, " = %s", word, 0x800) == -1) {
                wprintf(L"Error in '%s': illegal format for setting devirtualizationParamFile\n", name);
                wprintf(L"    Expected format, for example: devirtualizationParamFile = \"c:\\abc\\def\\g.txt\n\"");
                return false;
            }
            strcpy_s((char *)devirtParamFileName, 0x104, word);
            seenDevirt = 1;
        } else if (!_strcmpi("closenessExceptions", word)) {
            if (seenOpen) {
                wprintf(L"Error in '%s': multiple definitions for closenessExceptions.\n", name);
                return false;
            }
            char c;
            do {
                c = (char)fgetc(file);
                if (c == EOF) {
                    wprintf(L"Error in '%s': '=' expected after 'closenessExceptions'\n", name);
                    return false;
                }
            } while (isspace(c));
            if (c != '=') {
                wprintf(L"Error in '%s': '=' expected after 'closenessExceptions'\n", name);
                return false;
            }
            for (;;) {
                if (fscanf_s(file, "%s", word, 0x800) == -1) {
                    wprintf(L"Error in '%s': illegal format for setting closenessExceptions\n", name);
                    wprintf(L"    Expected format, for example: closenessExceptions = type1 \\\n");
                    wprintf(L"                                                        type2 \\\n");
                    wprintf(L"                                                        type3\n");
                    wprintf(L"    Note there is a space between a type name and '\\'\n");
                    return false;
                }
                tagRICHTYPE *type = GetTypeWithVftables(word);
                if (type)
                    SbvSetBit(closenessExceptions.value, type->id);
                else
                    printf("Warning: closeness exception type %s is not found\n", word);
                do {
                    c = (char)fgetc(file);
                    if (c == EOF)
                        return true;
                } while (c != '\n' && isspace(c));
                switch (c) {
                case '\n':
                    break;
                case '\\':
                    continue;
                default:
                    wprintf(L"Reading error in '%s': illegal format for setting closenessExceptions\n", name);
                    wprintf(L"    Expected format, for example: closenessExceptions = type1\\\n");
                    wprintf(L"                                                        type2\\\n");
                    wprintf(L"                                                        type3\n");
                    return false;
                }
                break;
            }
            seenOpen = 1;
        } else {
            wprintf(L"Reading error in '%s': Unrecognized configuration:\n", name);
            printf("    %s\n", word);
            return false;
        }
    }
    return true;
}
// @ 0x100f7b30 forced 0,60/1,2,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,56,27,28,29,30,31,32,33,34,35,36,37,38,39,53,40,41,42,43,44,45,47,48,49,50,51,3,52,54,55,46,57,58,59
void ReadConfiguration(wchar_t *const name)
{
    char word[0x800];
    SetDefaultConfiguration();
    if (!name)
        return;
    if (!ParseConfiguration(name, word)) {
        SetDefaultConfiguration();
        wprintf(L"Error happened in parsing configuration file %s.\n", name);
        wprintf(L"Assume default setting.\n");
    }
}
}
