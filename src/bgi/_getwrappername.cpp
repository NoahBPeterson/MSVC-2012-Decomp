// Makes the name of the wrapper of a function by adding a prefix, after the leading question mark of a decorated name.
#include <stdio.h>
#include <string.h>
#pragma intrinsic(strlen)
char *getmem(unsigned, unsigned);
// @ 0x101c9960 exact
const char *_GetWrapperName(char *name, const char *prefix)
{
    unsigned size = strlen(prefix) + 1 + strlen(name);
    char *buf = getmem(0, size);
    if (*name == '?')
        _snprintf_s(buf, size, _TRUNCATE, "%c%s%s", '?', prefix, name + 1);
    else
        _snprintf_s(buf, size, _TRUNCATE, "%s%s", prefix, name);
    return buf;
}
