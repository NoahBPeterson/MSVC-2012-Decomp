// build: /GS
// Runtime checks for the /RTC runtime library.
#include "fleet/tuple_s087.h"

struct tagSYMBOL;
tagSYMBOL *__fastcall libentry(const char *, int, unsigned long);

// @ 0x10251080 exact
Tuple *__fastcall RtcMDGetOverflowFnName(Tuple *t)
{
    char name[28];
    char *p = name + 4;
    unsigned char c1 = (unsigned char)t->src->type.bits;
    for (int i = 0; i < 18; i++)
        p[i] = "_RTC_Check_#_to_#"[i];
    *(unsigned short *)(p + 18) = 0;
    p[20] = 0;
    p[11] = c1 + '0';
    p[16] = '0' + (char)t->type.bits;
    return Tuple::MakeCodeAddr(0x505, libentry(p, 0, 0));
}
