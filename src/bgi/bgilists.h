#pragma once
// The lists of bgi.obj, with the constructors that their start-up functions run. Without the barrier c2 puts the zeros into the
// data when it compiles the file, and there is no start-up function (startup.h).
#include <string.h>
#include <intrin.h>
#pragma intrinsic(memset, _ReadWriteBarrier)

struct tagSYMLIST;
struct _tag_NSYMLIST {
    unsigned count;
    tagSYMLIST *head;
    tagSYMLIST *tail;
    unsigned pool;
    _tag_NSYMLIST()
    {
        _ReadWriteBarrier();
        memset(this, 0, sizeof *this);
    }
};
struct _tag_StringHashTable {
    unsigned size;                      // BGIInit makes it 0x4a3
    char *buckets;
    _tag_StringHashTable()
    {
        _ReadWriteBarrier();
        memset(this, 0, sizeof *this);
    }
};
