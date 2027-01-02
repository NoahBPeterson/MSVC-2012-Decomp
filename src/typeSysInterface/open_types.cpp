#include <string.h>
#include "accesscontrolled.h"
struct tagRICHTYPE { unsigned id; };
extern const char *g_10304000[];
namespace TypeSystem {
extern AccessControlled<int, ValidateNoWorkerWrite> fTypesAreClosedByDefault;
char *GetTypeName(tagRICHTYPE *);
unsigned char AnnotateIfTypeIsKnownOpen(unsigned);

// @ 0x10133210 forced 0~,6,8,1,2,3/4,5,7; shrinkwrap off
void AnnotateIfTypeIsKnownOpen(tagRICHTYPE *type)
{
    char *name = GetTypeName(type);
    if (!name || !fTypesAreClosedByDefault.value)
        return;
    for (int i = 0; *g_10304000[i]; ++i) {
        if (strstr(name, g_10304000[i]) == name) {
            AnnotateIfTypeIsKnownOpen(type->id);
            return;
        }
    }
}
}
