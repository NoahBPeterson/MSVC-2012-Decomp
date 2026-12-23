// Makes the name of the wrapper of a function by adding a prefix, after the leading question mark of a decorated name.
#include <stdio.h>
#include <string.h>
#pragma intrinsic(strlen)
extern const char g_10027dcc[];
extern const char g_100167d8[];
char *getmem(unsigned, unsigned);
// @ 0x101c9960 exact
const char *_GetWrapperName(char *name, const char *prefix)
{
    unsigned size = strlen(prefix) + 1 + strlen(name);
    char *buf = getmem(0, size);
    if (*name == '?')
        _snprintf_s(buf, size, _TRUNCATE, g_10027dcc, '?', prefix, name + 1);
    else
        _snprintf_s(buf, size, _TRUNCATE, g_100167d8, prefix, name);
    return buf;
}
