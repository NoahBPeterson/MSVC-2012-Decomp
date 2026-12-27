// build: /EHs-c-
#include <stdio.h>
#include "context.h"

// @ 0x1014ece0 exact
char *MscConvertConstantValueToName(unsigned char *data, int size, int *length)
{
    *length = size * 2;
    for (int i = 0; i < size; ++i)
        sprintf_s(tlsContext.nameBuffer + 2 * i, sizeof(tlsContext.nameBuffer) - 2 * i, "%.2x", data[size - 1 - i]);
    return tlsContext.nameBuffer;
}
