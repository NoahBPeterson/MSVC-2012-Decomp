// build: /GS
// Writes the environment-block record: the UTF-8 values of five environment
// variables, each with its name, after a header word.
#include <malloc.h>
#include <string.h>

struct tagMOD;

namespace CPPCollectionClasses {
template<int N> class PooledMemoryAllocator {};
template<class A> struct GrowableBuffer {
    void *data;
    unsigned length;
    unsigned size;
    unsigned char ownsBuffer;
    __forceinline ~GrowableBuffer()
    {
        if (ownsBuffer && data)
            ((char *)data)[-8] = 0;
    }
};
template<int Bytes, class A> struct Buffer : GrowableBuffer<A> {
    unsigned char storage[Bytes];
    __forceinline ~Buffer() {}
};
template<class T, int N, class A> struct Array : Buffer<N * sizeof(T), A> {
    unsigned count;
    __forceinline ~Array() {}
    void Append(const T &item);
    void Append(const T items[], unsigned n);
};
}
typedef CPPCollectionClasses::PooledMemoryAllocator<0> PoolAlloc0;

namespace DebugInfoClasses {
template<int N> class SymbolBuffer : public CPPCollectionClasses::Array<unsigned char, N, PoolAlloc0> {
public:
    __forceinline ~SymbolBuffer() {}
    void AppendWord(unsigned short);
    void AppendDWord(unsigned long);
    __forceinline void AppendByte(unsigned char byte) { this->Append(byte); }
};
class DebugSSubsection {
public:
    int field_0;
    int kind;                                  // 4
    SymbolBuffer<1024> bytes;
    __forceinline ~DebugSSubsection() {}
};
}
namespace DebugInfoClasses {
class DebugSSymbols : public DebugSSubsection {
    int field_534, field_538;
public:
    DebugSSymbols();
    __forceinline ~DebugSSymbols() {}
    void db_envblock(tagMOD *);
};
}

class ValidateNoWorkerWrite;
template<class T, class P> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> Self_build;

extern const wchar_t g_10016590[], g_10016580[], g_10016570[], g_10016560[], g_10016550[];
extern const char g_1002792c[], g_10016538[], g_10027930[], g_10027934[], g_10027938[];

extern "C" __declspec(dllimport) int __cdecl _wdupenv_s(wchar_t **buffer, unsigned *count, const wchar_t *name);
extern "C" __declspec(dllimport) void __cdecl free(void *block);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(
    unsigned, unsigned long, const wchar_t *, int, char *, int, const char *, int *);

namespace DebugInfoClasses {
// @ 0x101b29d0 forced 0,1,3,5,7,9,11,12,13,14,15,27/2,4,6,8,10,16,17,18,19,20,21,22,23,24,25,26; frame align pad
void DebugSSymbols::db_envblock(tagMOD *mod)
{
    // For each variable: c the length of its name with the terminator, n that of its value, p the value.
    int c1 = 0, n1 = 0, c2 = 0, n2 = 0, c3 = 0, n3 = 0, c4 = 0, n4 = 0, n5 = 0, c5 = 0;
    n5 = 0;   // set again: the original clears c5 before n5 but adds n5 first
    char *p1 = 0, *p2 = 0, *p3 = 0, *p4 = 0, *p5 = 0;

    if (!Self_build.value) {
        wchar_t *w1 = 0, *w2 = 0, *w3 = 0, *w4 = 0, *w5 = 0;

        _wdupenv_s(&w1, 0, g_10016590);
        if (w1) {
            n1 = WideCharToMultiByte(0xfde9, 0, w1, -1, 0, 0, 0, 0);
            p1 = (char *)_alloca(n1);
            WideCharToMultiByte(0xfde9, 0, w1, -1, p1, n1, 0, 0);
            c1 = 4;
            free(w1);
        }
        _wdupenv_s(&w2, 0, g_10016580);
        if (w2) {
            n2 = WideCharToMultiByte(0xfde9, 0, w2, -1, 0, 0, 0, 0);
            p2 = (char *)_alloca(n2);
            WideCharToMultiByte(0xfde9, 0, w2, -1, p2, n2, 0, 0);
            c2 = 3;
            free(w2);
        }
        _wdupenv_s(&w3, 0, g_10016570);
        if (w3) {
            n3 = WideCharToMultiByte(0xfde9, 0, w3, -1, 0, 0, 0, 0);
            p3 = (char *)_alloca(n3);
            WideCharToMultiByte(0xfde9, 0, w3, -1, p3, n3, 0, 0);
            c3 = 4;
            free(w3);
        }
        _wdupenv_s(&w4, 0, g_10016560);
        if (w4) {
            n4 = WideCharToMultiByte(0xfde9, 0, w4, -1, 0, 0, 0, 0);
            p4 = (char *)_alloca(n4);
            WideCharToMultiByte(0xfde9, 0, w4, -1, p4, n4, 0, 0);
            c4 = 4;
            free(w4);
        }
        _wdupenv_s(&w5, 0, g_10016550);
        if (w5) {
            n5 = WideCharToMultiByte(0xfde9, 0, w5, -1, 0, 0, 0, 0);
            p5 = (char *)_alloca(n5);
            WideCharToMultiByte(0xfde9, 0, w5, -1, p5, n5, 0, 0);
            c5 = 4;
            free(w5);
        }
    }
    if (!p1 && !p2 && !p3 && !p4 && !p5)
        return;

    bytes.AppendWord((unsigned short)(c1 + n1 + c2 + n2 + c3 + n3 + c4 + n4 + c5 + n5 + 4));
    bytes.AppendWord(0x113d);
    bytes.AppendByte(0);
    if (p1) {
        bytes.Append((const unsigned char *)g_1002792c, c1);
        bytes.Append((const unsigned char *)p1, n1);
    }
    if (p2) {
        bytes.Append((const unsigned char *)g_10016538, c2);
        bytes.Append((const unsigned char *)p2, n2);
    }
    if (p3) {
        bytes.Append((const unsigned char *)g_10027930, c3);
        bytes.Append((const unsigned char *)p3, n3);
    }
    if (p4) {
        bytes.Append((const unsigned char *)g_10027934, c4);
        bytes.Append((const unsigned char *)p4, n4);
    }
    if (p5) {
        bytes.Append((const unsigned char *)g_10027938, c5);
        bytes.Append((const unsigned char *)p5, n5);
    }
    bytes.AppendByte(0);
}
}
