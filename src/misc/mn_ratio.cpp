extern "C" __declspec(dllimport) __int64 __stdcall InterlockedCompareExchange64(volatile __int64 *, __int64, __int64);
template<class T> class InterlockedCounter {
    volatile T value;
public:
    __forceinline void Increment()
    {
        T old;
        do {
            old = value;
        } while (InterlockedCompareExchange64(&value, old + 1, old) != old);
    }
};
extern InterlockedCounter<__int64> totalNumberOfFunc, totalNumberOfMnFunc;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned flags;
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0xe2];
    unsigned char flags;
};
struct tagMOD {
    char field_0[0x398];
    unsigned flags;
};
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) int tls_123f4;

// @ 0x10093ce0 forced 0,1,3,4,5,6,9,10,11,2~,7,8~
void MscUpdateMnUnmRatio(tagFUNC *func)
{
    if (func->flags & 1)
        return;
    if ((tls_850->flags & 2) && (func->symbol->flags & 0x20000))
        return;
    totalNumberOfFunc.Increment();
    if (tls_123f4)
        totalNumberOfMnFunc.Increment();
}
