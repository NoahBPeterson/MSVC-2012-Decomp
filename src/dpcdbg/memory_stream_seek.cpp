// The in-memory IStream of the debug information: moving the read position.
union _LARGE_INTEGER {
    struct { unsigned long LowPart; long HighPart; } u;
    __int64 QuadPart;
};
union _ULARGE_INTEGER {
    struct { unsigned long LowPart, HighPart; } u;
    unsigned __int64 QuadPart;
};

enum { STREAM_SEEK_SET = 0, STREAM_SEEK_CUR = 1, STREAM_SEEK_END = 2 };

struct CMemoryIStream {
    virtual long __stdcall Seek(_LARGE_INTEGER, unsigned long, _ULARGE_INTEGER *);

    unsigned size;                 // +4: bytes in the buffer
    char *data;                    // +8: the buffer
    unsigned position;             // +c: bytes read so far
};

// @ 0x10240340 open 92% other: the original stores position through one merged tail (address in eax) and adds move.LowPart in both arms; here each case stores through its own base
long __stdcall CMemoryIStream::Seek(_LARGE_INTEGER move, unsigned long origin, _ULARGE_INTEGER *newPosition)
{
    __int64 limit = 0;
    if (newPosition)
        newPosition->QuadPart = 0;
    unsigned pos;
    switch (origin) {
    case STREAM_SEEK_SET:
        if ((unsigned __int64)move.QuadPart > 0xffffffff)
            return 1;                                   // S_FALSE
        pos = move.u.LowPart;
        position = pos;
        break;
    case STREAM_SEEK_CUR:
    case STREAM_SEEK_END:
        pos = origin == STREAM_SEEK_CUR ? position : size;
        if (move.QuadPart < 0) {
            if (move.QuadPart == -0x7fffffffffffffffi64 - 1 || pos < (unsigned)-move.QuadPart)
                return 0x80070057;                      // E_INVALIDARG
        } else {
            limit = 0xffffffff - pos;
            if (limit < move.QuadPart)
                return 1;                               // S_FALSE
        }
        pos += move.u.LowPart;
        position = pos;
        break;
    default:
        return 0x80070057;                              // E_INVALIDARG
    }
    if (newPosition)
        newPosition->QuadPart = pos;
    return 0;
}
