// AddSubsection (dbg.obj): append a debug subsection to the V7 section writer, merging into the previous
// header when the type repeats. 2005 skeleton: MSVC-2005-Decomp/c2/dbg.c line 373 (10b1e140).
#include "buffer.h"
#include <intrin.h>

#pragma intrinsic(_ReadWriteBarrier)

struct tagSYMBOL;

__declspec(noreturn) void assert(const unsigned short *, int);

namespace CPPCollectionClasses {

template<class T, int N, class Alloc>
void Array<T, N, Alloc>::Append(const T items[], unsigned n)
{
    GrowableBuffer<Alloc>::Append(items, n * sizeof(T), 0);
    count += n;
}

}

namespace DebugInfoClasses {

using CPPCollectionClasses::Array;

// An array whose fields the section writer reads directly. The assertions make every use read the field again,
// as the original does.
template<class T, int N>
class OpenArray : public Array<T, N, PoolAlloc0> {
public:
    __forceinline unsigned Count() const { __assume(this != 0); return count; }
    __forceinline T *Items() const { __assume(this != 0); return (T *)data; }
};

template<int N>
class SymbolBuffer : public OpenArray<unsigned char, N> {
public:
    __forceinline void AppendWord(unsigned short word)
    {
        const unsigned char *bytes = (const unsigned char *)&word;
        Append(bytes[0]);
        Append(bytes[1]);
    }
    __forceinline void AppendDWord(unsigned long value)
    {
        const unsigned short *words = (const unsigned short *)&value;
        AppendWord(words[0]);
        AppendWord(words[1]);
    }
};

struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};

struct DebugSSectionWriter {
    tagSYMBOL *section;                             // 0
    SymbolBuffer<4096> bytes;                       // 4
    OpenArray<Relocation, 64> relocations;          // 0x1018
};

class DebugSSubsection {
public:
    unsigned type;                                  // 0
    __forceinline unsigned Type() const { __assume(this != 0); return type; }
    SymbolBuffer<1024> bytes;                       // 4
    OpenArray<Relocation, 16> relocations;          // 0x418
};

class V7DebugSSectionWriter : public DebugSSectionWriter {
    unsigned lastSubsection;                        // 0x142c
    V7DebugSSectionWriter *next;                    // 0x1430
    unsigned long &LastSubsectionLength();
    void PadLastSubsection();
    __forceinline unsigned LastSubsectionType() const
    {
        return lastSubsection == ~0u ? 0xf0 : *(unsigned *)(bytes.Items() + lastSubsection);
    }
public:
    unsigned long AddSubsection(DebugSSubsection &);
};

// @ 0x10119d60 forced 0,2,3,5,10,11,13,15,17,18,19,20,21,22,1,4,12,14,6,7,8,9/16; frame align on; spill t1095; reg t1094 esi; inline ?Append@?$Array@E$0BAAA@V?$PooledMemoryAllocator@$0A@@CPPCollectionClasses@@@CPPCollectionClasses@@QAEXQBEI@Z#1 no
unsigned long V7DebugSSectionWriter::AddSubsection(DebugSSubsection &sub)
{
    if (sub.bytes.Count() == 0)
        return 0;
    unsigned pos = bytes.Count();
    if (LastSubsectionType() == sub.Type() && sub.Type() != 0xf0 && sub.Type() != 0xf2 && sub.Type() != 0xf6) {
        LastSubsectionLength() += sub.bytes.Count();
        bytes.Append(sub.bytes.Items(), sub.bytes.Count());
    } else {
        unsigned last = LastSubsectionType();
        _ReadWriteBarrier();         // keeps the test of the constant that the other branch of the inline gives
        if (last != 0xf0)
            PadLastSubsection();
        lastSubsection = bytes.Count();
        pos = lastSubsection + 8;
        if (pos & 3)
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\dbg.cpp", 0x119);
        bytes.AppendDWord(sub.Type());
        bytes.AppendDWord(sub.bytes.Count());
        bytes.Append(sub.bytes.Items(), sub.bytes.Count());
    }
    const Relocation *items = sub.relocations.Items();
    unsigned n = sub.relocations.Count();
    for (unsigned i = 0; i < n; ++i) {
        Relocation r;
        r.kind = items[i].kind;
        r.offset = items[i].offset + pos;
        r.symbol = items[i].symbol;
        r.target = items[i].target;
        relocations.Append(r);
    }
    return pos;
}

}
