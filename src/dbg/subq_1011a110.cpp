// @ 0x1011a110 forced 0,2,3/1; frame align pad
// DebugSLines::InitLineNumbersForCon(tagSYMBOL *sym, int a, int b, unsigned long c) from dbg.obj:
// fills the CV_LineSection header (offCon with a relocation against the function, segCon, flags,
// cbCon) and starts an empty file block. See the 2005 reference (MSVC-2005-Decomp/c2/dbg.c:568).
// The subsection body sits at +4 (GenerateReloc is called on it), the header fields follow it.
struct tagSYMBOL;
struct CV_Line_t { unsigned long offset, flags; };
struct CV_Column_t { unsigned short start, end; };

namespace CPPCollectionClasses {
template<int N> class PooledMemoryAllocator {};
template<class A> struct GrowableBuffer {
    void *data;
    unsigned length;
    unsigned size;
    unsigned char ownsBuffer;
};
template<int Bytes, class A> struct Buffer : GrowableBuffer<A> {
    unsigned char storage[Bytes];
};
template<class T, int N, class A> struct Array : Buffer<N * sizeof(T), A> {
    unsigned count;
};
}
typedef CPPCollectionClasses::PooledMemoryAllocator<0> PoolAlloc0;

namespace DebugInfoClasses {
using CPPCollectionClasses::Array;

template<int N> class SymbolBuffer : public Array<unsigned char, N, PoolAlloc0> {
public:
    void AppendWord(unsigned short);
    void AppendDWord(unsigned long);
};

struct Relocation { int kind; unsigned offset; tagSYMBOL *symbol, *target; };

class DebugSSubsection {
public:
    int kind;
    SymbolBuffer<1024> bytes;
    Array<Relocation, 16, PoolAlloc0> relocations;
protected:
    void GenerateReloc(int, tagSYMBOL *, tagSYMBOL *);
};

struct DebugSLinesPrefix { void *field_0; };

class DebugSLines : public DebugSLinesPrefix, public DebugSSubsection {
public:
    unsigned long offCon;              // 0x530
    unsigned short segCon, flags;      // 0x534
    unsigned long cbCon;               // 0x538
protected:
    void ResetFileBlock(unsigned long);
    void InitLineNumbersForCon(tagSYMBOL *, int, int, unsigned long);
};
}

extern __declspec(thread) int tls_123f4;

void DebugInfoClasses::DebugSLines::InitLineNumbersForCon(tagSYMBOL *sym, int a, int b, unsigned long c)
{
    SymbolBuffer<1024> &buf = bytes;
    buf.length = 0;
    buf.count = 0;
    relocations.length = 0;
    relocations.count = 0;
    offCon = 0;
    segCon = 0;
    flags = 0;
    cbCon = b;
    GenerateReloc(0, sym, 0);
    if (tls_123f4)
        buf.AppendDWord(0xc);
    else {
        buf.AppendWord(0);
        buf.AppendWord(0);
    }
    buf.AppendWord(0);
    buf.AppendWord(0);
    buf.AppendWord(b);
    buf.AppendWord(*(unsigned short *)((char *)&b + 2));
    ResetFileBlock(0);
}
