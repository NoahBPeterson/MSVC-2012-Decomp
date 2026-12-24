// build: /Zc:wchar_t-
// Writes the declaration of a symbol that is kept as an array of the default
// primitive type, with its initial values.
struct tagSYM {
    char field_0[0x50];
    unsigned char flags;                // 0x50
};
namespace std {
template<class T> struct less {
};
template<class A, class B> struct pair {
    A first;
    B second;
};
struct TreeNode {
    TreeNode *left;
    char field_4[0xc];
    unsigned first;                     // 0x10
    unsigned long second;               // 0x14
};
template<class T> struct _Tree_simple_types {
};
template<class T> class _Tree_val {
};
template<class V> class _Tree_iterator {
public:
    TreeNode *node;
    _Tree_iterator(const _Tree_iterator &other) : node(other.node) {}
    TreeNode *operator->() const { return node; }
};
template<class K, class V, class L, class A, bool M> class _Tmap_traits {
};
template<class T> class _Tree {
public:
    typedef _Tree_iterator<_Tree_val<_Tree_simple_types<pair<const unsigned, long> > > > iterator;
    TreeNode *head;
    iterator find(const unsigned &);
};
}
template<int Pool, class T> class UTCPoolAllocator {
};
typedef std::_Tree<std::_Tmap_traits<unsigned, long, std::less<unsigned>,
                                     UTCPoolAllocator<8, std::pair<unsigned, long> >, false> > BufferMap;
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

// @ 0x1022f1b0 open 86% layout: the assert blocks sit after the first loop and that loop tests at its top; the two Format calls of the second loop clear the stack one by one; one more word of frame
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
        unsigned long &elements = sub_102342d0()->buffers->find(sub_102342d0()->buffer)->second;
        if (!(sub_102342d0()->first < elements))
            assert(P2DPC, 0x156a);
        if (!(sub_102342d0()->last < elements))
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
