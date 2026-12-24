// build: ltcg
// Writes the block that repeats a kernel's side effects: the stores of the
// symbols that have them, and one store of the running sum to the first
// writable buffer or texture.
struct tagSYM {
    char field_0[0x50];
    unsigned char flags;                // 0x50
};
struct tagBV;
struct tagSBVNEXTPOS {
    int field_0[3];
};
class Tuple;
enum BASE_TYPE_ID_TYPE { BT_UNKNOWN, BT_DOUBLE = 5 };
struct ptrInfo {
    int isBuffer;                       // 0
    int mode;                           // 4
    unsigned index;                     // 8
    int field_c;
    int readOnly;                       // 0x10
    unsigned rank;                      // 0x14
    BASE_TYPE_ID_TYPE type;             // 0x18
    unsigned width;                     // 0x1c
    int field_20;
};
template<int Pool, class T> class UTCPoolAllocator {
};
namespace std {
template<class T, class A> class vector {
public:
    void push_back(const T &);
};
template<class T> struct less {
};
template<class A, class B> struct pair {
    A first;
    B second;
};
struct TagNode {
    TagNode *left;
    TagNode *parent;
    TagNode *right;
    char color;
    char isNil;                                 // 0xd
    pair<const unsigned, ptrInfo> value;        // 0x10
};
template<class T> struct _Tree_simple_types {
};
template<class T> class _Tree_val {
};
template<class V> class _Tree_iterator {
public:
    TagNode *node;
    _Tree_iterator(TagNode *where) : node(where) {}
    _Tree_iterator(const _Tree_iterator &other) : node(other.node) {}
    pair<const unsigned, ptrInfo> *operator->() const { return &node->value; }
};
template<class K, class V, class L, class A, bool M> class _Tmap_traits {
};
template<class T> class _Tree {
public:
    typedef _Tree_iterator<_Tree_val<_Tree_simple_types<pair<const unsigned, ptrInfo> > > > iterator;
    TagNode *head;
    iterator find(const unsigned &);
};
// The lookup, here so that its callers are compiled knowing that it writes nothing.
template<class T> __declspec(noinline) typename _Tree<T>::iterator _Tree<T>::find(const unsigned &key)
{
    TagNode *where = head;
    for (TagNode *node = head->parent; !node->isNil; ) {
        if (node->value.first < key) {
            node = node->right;
        } else {
            where = node;
            node = node->left;
        }
    }
    return where == head || key < where->value.first ? iterator(head) : iterator(where);
}
}
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleVector;
typedef std::_Tree<std::_Tmap_traits<unsigned, ptrInfo, std::less<unsigned>,
                                     UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> >, false> > TagMap;
struct callStubInfo {
    char field_0[0x20];
    int useInterfaces;                  // 0x20
    char field_24[0x3c];
    tagBV *symbols;                     // 0x60
};
callStubInfo *sub_102342d0();
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSYM *SymKeyToSym(unsigned long);
struct PosState {
    char field_0[0x7c];
    TupleVector *lines;                 // 0x7c
};
class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        char field_0[0xc0];
        template<class T> void Append(T);
        void __cdecl Format(const char *, ...);
        void NewLine();
    };
    char field_0[0xc];
    Tuple *current;                     // 0xc
    TagMap *tags;                       // 0x10
    PosState *state;                    // 0x14
    TextBuffer text;                    // 0x18
    unsigned count;                     // 0xd8
protected:
    void GenSideEffects();
    void GenSideEffectsForSym(tagSYM *);
    __forceinline void EndLine()
    {
        state->lines->push_back(current);
        text.NewLine();
    }
};

// @ 0x10232850 forced frame align pad
void DPCCodeEmitter::GenSideEffects()
{
    text.Append<char *>("if (__side_effects_cond_var) {");
    EndLine();

    tagSBVNEXTPOS pos;
    for (unsigned long key = SbvNextEx(sub_102342d0()->symbols, &pos); key != (unsigned long)-1;
         key = SbvNextEx(0, &pos)) {
        tagSYM *sym = SymKeyToSym(key);
        if (sym->flags & 0x20)
            GenSideEffectsForSym(sym);
    }

    // The first tag that is written.
    ptrInfo info;
    unsigned index = 0;
    for (unsigned tag = 1; tag <= count; tag++) {
        ptrInfo candidate = tags->find(tag)->second;
        if (candidate.mode) {
            info = candidate;
            index = tag;
            break;
        }
    }

    if (info.isBuffer) {
        text.Append<char *>("STORE_TO_BUFFER");
        text.Append<char *>("(");
        if (sub_102342d0()->useInterfaces)
            text.Format("%s%d", "Buffer_", index - 1);
        else
            text.Format("%s%d", "_GV_buffer_rw_", info.index);
        text.Append<char *>(", 0, __tmp_sum);");
    } else {
        switch (info.rank) {
        case 1:
            text.Append<char *>("uint idx");
            text.Append<char *>("=");
            text.Append<char *>("0;");
            break;
        case 2:
            text.Append<char *>("uint2 idx");
            text.Append<char *>("=");
            text.Append<char *>("{0, 0};");
            break;
        default:
            text.Append<char *>("uint3 idx");
            text.Append<char *>("=");
            text.Append<char *>("{0, 0, 9};");
            break;
        }
        EndLine();
        text.Format("%s%d[idx]", "_GV_texture_rw_", info.index);
        text.Append<char *>("=");
        if (info.type == BT_DOUBLE)
            text.Append<char *>("asdouble(__tmp_sum, __tmp_sum);");
        else
            text.Append<char *>("__tmp_sum;");
    }
    EndLine();
    text.Append<char *>("}");
    EndLine();
}
