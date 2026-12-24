// build: /Zc:wchar_t-
#include <map>
#include "pool.h"

// Writes the declaration of a symbol that is kept as an array of the default
// primitive type, with its initial values.
struct tagSYM {
    char field_0[0x50];
    unsigned char flags;                // 0x50
};
typedef std::map<unsigned, long, std::less<unsigned>, UTCPoolAllocator<8, std::pair<unsigned, long> > > BufferMap;
// What is known of the kernel's call stub: the symbol that is read from a
// constant buffer, and the range of that buffer's elements it takes.
struct callStubInfo {
    char field_0[0x24];
    tagSYM *sym;                        // 0x24
    unsigned buffer;                    // 0x28
    unsigned first;                     // 0x2c
    unsigned last;                      // 0x30
    char field_34[0x4c];
    BufferMap *buffers;                 // 0x80: buffer number to element count
};
callStubInfo *sub_102342d0();
void Use(const void *);                 // takes an address, never called
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
extern __declspec(thread) int tls_dcf4;

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        char field_0[0xc0];
        template<class T> void Append(T);
        void __cdecl Format(const char *, ...);
    };
    char field_0[0x18];
    TextBuffer text;                    // 0x18
protected:
    static unsigned __fastcall GetSymHLSLArraySize(tagSYM *);
    void GenDefaultPrimType();
    void GenSymName(tagSYM *, int);
    void GenDeclForSymUsingArray(tagSYM *, int);
};

#define P2DPC L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp"

// @ 0x1022f1b0 forced 0,1,2,3,4,5,6,7,8,11,13,15,21,22,16,17,18,19,20,14,10,12,9,23,24,25,26,27,28,29,30,31,32,33; frame align pad+callee
void DPCCodeEmitter::GenDeclForSymUsingArray(tagSYM *sym, int alternate)
{
    unsigned size = GetSymHLSLArraySize(sym);
    int asInitializer;
    if (tls_dcf4 && !(sym->flags & 8))
        asInitializer = 0;
    else
        asInitializer = 1;

    GenDefaultPrimType();
    if (asInitializer) {
        GenSymName(sym, alternate);
        text.Format("[%d]", size);
        text.Append<char *>("=");
        text.Append<char *>("{");
    }

    if (sym == sub_102342d0()->sym && !alternate) {
        // The elements come from the constant buffer.
        BufferMap::const_iterator elements = sub_102342d0()->buffers->find(sub_102342d0()->buffer);
        if (0)
            Use(&elements);             // its address is taken: the original keeps it in memory
        if (!(sub_102342d0()->first < elements->second))
            assert(P2DPC, 0x156a);
        if (!(sub_102342d0()->last < elements->second))
            assert(P2DPC, 0x156b);
        if (sub_102342d0()->last - sub_102342d0()->first + 1 != size)
            assert(P2DPC, 0x156c);
        for (unsigned i = sub_102342d0()->first; i <= sub_102342d0()->last; i++) {
            if (!asInitializer) {
                GenSymName(sym, alternate);
                text.Format("_%d = ", i - sub_102342d0()->first);
            }
            text.Format("%s%d[%d]", "_const_buffer_", sub_102342d0()->buffer, i);
            if (i != sub_102342d0()->last)
                text.Append<char *>(", ");
        }
    } else {
        for (unsigned i = 0; i < size; i++) {
            if (asInitializer) {
                text.Append<char *>("0");
            } else {
                GenSymName(sym, alternate);
                text.Format("_%d", i);
                text.Format("=%d", 0);
            }
            if (i != size - 1)
                text.Append<char *>(", ");
        }
    }

    if (asInitializer)
        text.Append<char *>(" }");
    text.Append<char *>(";");
}
