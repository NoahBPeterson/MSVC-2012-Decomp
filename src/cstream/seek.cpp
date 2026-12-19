// Validates a seek request against the stream length and writes back the resulting position.
union _LARGE_INTEGER {
    struct {
        unsigned long LowPart;
        long HighPart;
    };
    __int64 QuadPart;
};

union _ULARGE_INTEGER {
    struct {
        unsigned long LowPart;
        unsigned long HighPart;
    };
    unsigned __int64 QuadPart;
};

class CStream {
public:
    virtual void QueryInterfaceStub();
    int pad_04;
    int pad_08;
    unsigned long length; // 0x0c

    virtual long __stdcall Seek(_LARGE_INTEGER move, unsigned long origin, _ULARGE_INTEGER *newPos);
};

// @ 0x101b37d0 forced 0,3,5,2,9,1,4/6,7,8
long __stdcall CStream::Seek(_LARGE_INTEGER move, unsigned long origin, _ULARGE_INTEGER *newPos)
{
    if (move.HighPart != 0 && move.HighPart != -1)
        return (long)0x80004005u;
    if (origin > 2)
        return (long)0x80030001u;
    if (move.LowPart != length)
        return (long)0x80004005u;
    if (newPos) {
        newPos->HighPart = 0;
        newPos->LowPart = move.LowPart;
    }
    return 0;
}
