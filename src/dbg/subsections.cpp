// build: /Ob1 /EHs-c-
#include "buffer.h"
#include <new>

struct tagSYMBOL;
struct CV_Line_t {
    unsigned long offset;
    unsigned long flags;
};
namespace CPPCollectionClasses {
template<> void Array<CV_Line_t, 256, PoolAlloc0>::Append(const CV_Line_t &);
}
__declspec(noreturn) void assert(const unsigned short *, int);
extern const unsigned char g_100165a0[4]; // zero padding

namespace DebugInfoClasses {
using CPPCollectionClasses::Buffer;
using CPPCollectionClasses::Array;

template<int N>
class SymbolBuffer : public Buffer<N, PoolAlloc0> {
public:
    unsigned count;
    SymbolBuffer() : count(0) {}
    void AppendDWord(unsigned long);
};

struct DebugSSectionWriter {
    tagSYMBOL *section;
    SymbolBuffer<4096> bytes;
    Buffer<1024, PoolAlloc0> relocations;
    unsigned relocationCount;
    __forceinline DebugSSectionWriter(tagSYMBOL *);
};

class V7DebugSSectionWriter : public DebugSSectionWriter {
    unsigned lastSubsection;
    V7DebugSSectionWriter *next;
    unsigned long &LastSubsectionLength();
    void PadLastSubsection();
public:
    __forceinline V7DebugSSectionWriter(tagSYMBOL *sym) : DebugSSectionWriter(sym), lastSubsection(~0u) {}
    void db_signature();
};

// @ 0x100ffa30 exact
DebugSSectionWriter::DebugSSectionWriter(tagSYMBOL *sym)
    : section(sym), relocationCount(0)
{
}

// @ 0x100ffbb0 forced 0,3,5,4/1,2; frame align pad; reg t140 eax
void V7DebugSSectionWriter::db_signature()
{
    if (bytes.count)
        assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\dbgcpp.h", 145);
    if (lastSubsection != ~0u)
        assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\dbgcpp.h", 146);
    bytes.AppendDWord(4); // CV_SIGNATURE_C13
}

// @ 0x10119a10 forced frame align pad; reg _padding$1 edi; reg _buffer$1 esi
void V7DebugSSectionWriter::PadLastSubsection()
{
    unsigned padding = -bytes.count & 3;
    SymbolBuffer<4096> &buffer = bytes;
    buffer.Append(g_100165a0, padding, 0);
    buffer.count += padding;
}

struct SubsectionHeader {
    unsigned long kind;
    unsigned long length;
};

// @ 0x101a90f0 forced 0,2/1
unsigned long &V7DebugSSectionWriter::LastSubsectionLength()
{
    if (lastSubsection == ~0u)
        assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\dbg.cpp", 248);
    unsigned char *start = (unsigned char *)bytes.data + lastSubsection;
    return ((SubsectionHeader *)start)->length;
}

class DebugSLines {
    char field_0[0x544];
    unsigned length;
    Array<CV_Line_t, 256, PoolAlloc0> lines;
protected:
    void AddLineNumber(unsigned, unsigned long);
};

// @ 0x101a0570 forced frame align pad
void DebugSLines::AddLineNumber(unsigned line, unsigned long offset)
{
    CV_Line_t record;
    record.offset = offset;
    record.flags = (line & 0xffffff) | 0x80000000; // statement, no end-line delta
    lines.Append(record);
    length += sizeof(record);
}
}

template<int Pool, class T, class A>
T *Allocate(A &&a)
{
    void *p = getmem(Pool, sizeof(T));
    return p ? new (p) T(a) : 0;
}

// @ 0x100ffc40 forced 0,1,3,2
template DebugInfoClasses::V7DebugSSectionWriter *Allocate<0, DebugInfoClasses::V7DebugSSectionWriter, tagSYMBOL *&>(tagSYMBOL *&);
