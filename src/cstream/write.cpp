#include "cstream.h"

// IStream::Write through the stream's own function. E_FAIL when that fails.
// @ 0x101b23c0 forced 0,2,3,1
long __stdcall CStream::Write(const void *data, unsigned long size, unsigned long *count)
{
    if (!write((unsigned char *)data, size))
        return 0x80004005;
    *count = length;
    return 0;
}
