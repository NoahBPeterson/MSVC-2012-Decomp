// build: /Oi
#include "tuple.h"
#include <string.h>
#include "context.h"
class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
};
struct Summary {
    char field_0[0x50];
    BottomUpInformation bottomUp;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[6];
    unsigned attributes;
    char field_3f[0x19];
    Summary *summary;
};
#pragma pack(pop)
extern const char *const g_10005c64[8];
char *namestring2(tagSYMBOL *, unsigned char);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x10082e20 forced 0,2,3,4,5,6,7,8,9,10,11,1,13,12; shrinkwrap off
int BpIsRareCall(Tuple *call)
{
    Tuple *src = call->src;
    if (src->kind != 4)
        return 0;
    tagSYMBOL *entry = (tagSYMBOL *)src->sym;
    if (entry->flags & 0x80)
        return 1;
    if (entry->kind == 4 && (entry->attributes & 0x8000)) {
        Summary *summary = entry->summary;
        if (summary->bottomUp.get_ipIsNoReturn())
            return 1;
    }
    _strlwr_s(namestring2(entry, 0), strlen(namestring2(entry, 0)) + 1);
    char *name = namestring2(entry, 0);
    _ReadWriteBarrier(); // The scratch buffer is located after the name lookup.
    strcpy_s(tlsContext.tls_b9c4, sizeof(tlsContext.tls_b9c4), name);
    for (unsigned i = 0; i < 8; ++i)
        if (strstr(tlsContext.tls_b9c4, g_10005c64[i]))
            return 1;
    return 0;
}
