// Pool allocations of DPC helper objects (specializations of Allocate).
char *__fastcall getmem(unsigned pool, unsigned size);
inline void *operator new(unsigned, void *p) { return p; }

template <int N, class T> T *__fastcall Allocate();
template <int N, class T, class U> T *__fastcall Allocate(U);

struct D3DCompilerHandle {
    char field_0[12];
    int field_c;
};

// @ 0x10226760 exact
template <>
D3DCompilerHandle *__fastcall Allocate<5, D3DCompilerHandle>()
{
    D3DCompilerHandle *p = (D3DCompilerHandle *)getmem(5, sizeof(D3DCompilerHandle));
    if (p) {
        *(volatile int *)((char *)p + 12) = 0;
        *(volatile int *)((char *)p + 12);
        return p;
    }
    return 0;
}

enum _D3D_INCLUDE_TYPE;
struct _GUID;

// Hands the shader compiler the headers that the DLL carries with it.
class IntrinsicsIncludeHandler {
    void *files;
    int count;
public:
    virtual long __stdcall Open(_D3D_INCLUDE_TYPE, const char *, const void *, const void **, unsigned *);
    virtual long __stdcall Close(const void *);
    virtual long __stdcall QueryInterface(_GUID &, void **);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

// @ 0x102267a0 exact
template <>
IntrinsicsIncludeHandler *__fastcall Allocate<8, IntrinsicsIncludeHandler>()
{
    IntrinsicsIncludeHandler *p = (IntrinsicsIncludeHandler *)getmem(8, sizeof(IntrinsicsIncludeHandler));
    if (p) {
        new (p) IntrinsicsIncludeHandler;
        return p;
    }
    return 0;
}

struct HLSLCodeSegLoc {
    int field_0[5];
};

// @ 0x102267c0 exact
template <>
HLSLCodeSegLoc *__fastcall Allocate<0, HLSLCodeSegLoc, HLSLCodeSegLoc &>(HLSLCodeSegLoc &src)
{
    HLSLCodeSegLoc *p = (HLSLCodeSegLoc *)getmem(0, sizeof(HLSLCodeSegLoc));
    if (p) {
        *p = src;
        return p;
    }
    return 0;
}

class Tuple;

class TupleToHLSLCodeSegLocMap {
    int field_0[5];
public:
    TupleToHLSLCodeSegLocMap(Tuple *);
};

// @ 0x10226900 exact
template <>
TupleToHLSLCodeSegLocMap *__fastcall Allocate<0, TupleToHLSLCodeSegLocMap, Tuple * &>(Tuple *&arg)
{
    TupleToHLSLCodeSegLocMap *p = (TupleToHLSLCodeSegLocMap *)getmem(0, sizeof(TupleToHLSLCodeSegLocMap));
    if (p)
        return new (p) TupleToHLSLCodeSegLocMap(arg);
    return 0;
}
