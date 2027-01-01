// build: ltcg /Ob1 /GS
// Whether inlining would move code between two sections that have to stay apart.
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
#include "fesymbol.h"
#include <string.h>
#include <stdlib.h>
#pragma intrinsic(strcmp)
__declspec(noinline) tagSYMBOL *extract_base_text_segm(tagSYMBOL *segment)
{
    return *((unsigned char *)segment + 0x4b) == 7 ? *(tagSYMBOL **)((char *)segment + 0x5e) : segment;
}
// @ 0x100bc4c0 forced 0,1,21,2,3,4,5,6,7,20/8,9,10,11,12,13,14,15,16,17,18,19; reg _caller$GSCopy$1 edx
int InlBadSegmentCrossing(tagSYMBOL *caller, tagSYMBOL *callee)
{
    if (caller->field_5c & 0x2080)
        return 0;
    tagSYMBOL *to = caller->segment;
    tagSYMBOL *from = callee->segment;
    if (callee->flags & 0x20)
        from = extract_base_text_segm(from);
    if (caller->flags & 0x20)
        to = extract_base_text_segm(to);
    if (strncmp(from->name, "PAGE", 4))
        return !strncmp(to->name, "PAGE", 4);
    char fromName[0x101e];
    char toName[0x101e];
    strcpy_s(fromName, 0x101e, from->name);
    strcpy_s(toName, 0x101e, to->name);
    char *fromEnd = strchr(fromName, '$');
    char *toEnd = strchr(toName, '$');
    if (fromEnd)
        *fromEnd = 0;
    if (toEnd)
        *toEnd = 0;
    return strcmp(fromName, toName) != 0;
}
