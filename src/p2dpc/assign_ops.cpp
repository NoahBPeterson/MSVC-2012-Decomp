#include "tuple.h"
#include "pool.h"
#include <vector>

struct tagSYM {
    char pad[0xc];
    tagSYM *base;
    char field_10[0x18];
    int offset;
    char field_2c[0x24];
    unsigned char flags;
};
extern TupleType g_103fa598;
enum BASE_TYPE_ID_TYPE { BASE_DEFAULT = 0 };
#include "intrinfo.h"
// As in dpcdbg/sym_lookups.cpp, leave the two out-of-line iterator operations
// as declarations. The constant buffer map stores (buffer id, element count).
namespace std {
template<class Value> struct _Tree_simple_types { typedef Value value_type; };
template<class Traits> class _Tree_val {
public:
    struct Node {
        Node *left, *parent, *right;
        unsigned flags;
        typename Traits::value_type value;
    };
};
template<class Tree, class Base> class _Tree_unchecked_const_iterator {
public:
    typename Tree::Node *node;
    _Tree_unchecked_const_iterator &operator++();
};
template<class Tree> class _Tree_const_iterator
    : public _Tree_unchecked_const_iterator<Tree, _Iterator_base0> {
public:
    bool operator!=(const _Tree_const_iterator &) const;
};
}
struct BufferMap {
    typedef std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned, unsigned> > > Tree;
    typedef std::_Tree_const_iterator<Tree> iterator;
    Tree::Node *head;
};
struct Output {
    char pad[0x10];
    unsigned x, y, z;
    char field_1c[0x60];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *lines;
    BufferMap *buffers;
};

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template<class T> void Append(T);
        void __cdecl Format(const char *, ...);
        void NewLine();
    };
protected:
    char pad[0xc];
    Tuple *current;
    unsigned field_10;
    Output *output;
    TextBuffer text;
    char field_19[0xec - 0x19];
    int tagged;

    __forceinline void FinishLine()
    {
        output->lines->push_back(current);
        text.NewLine();
    }
    void GenArrayUse(Tuple *, unsigned, int);
    void GenDoubleUse(Tuple *, int);
    void GenVarUse(Tuple *, int, int, int);
    void GenMemResourceLoad(Tuple *, unsigned, int);
    void GenMemResourceStoreStart(Tuple *, unsigned, int);
    void GenMemResourceStoreComplete();
    void GenReinterpreter(TupleType);
    static int UseDwordType(TupleType);
    void GenDefaultPrimType();
    void GenShortVectorType(BASE_TYPE_ID_TYPE, unsigned);
    void GenDoubleAssign(Tuple *, Tuple *);
    void GenMultibyteAssign(Tuple *, Tuple *, int);
    void GenReadMultibyte(Tuple *, Tuple *);
    void GenWriteDword(Tuple *, Tuple *, TupleType);
};
class HLSLEmitter : public DPCCodeEmitter {
    void GenTextureIndex(unsigned, Tuple *, Tuple *, Tuple *);
    void GenInterlockedMethodForInterface(unsigned short);
    void GenConstBufferAndThreadGroupDecl();
};

// @ 0x1022f760 forced frame align pad
void DPCCodeEmitter::GenDoubleAssign(Tuple *dst, Tuple *src)
{
    if (src->kind == 8) {
        text.Append("{ double tmp");
        text.Append("=");
        GenVarUse(src, 1, 0, 0);
        text.Append("; ");
        GenReinterpreter(g_103fa598);
        text.Append("(tmp, ");
        GenDoubleUse(dst, 1);
        text.Append(",");
        GenDoubleUse(dst, 0);
        text.Append("); }");
        FinishLine();
    } else {
        GenDoubleUse(dst, 1);
        text.Append("=");
        GenDoubleUse(src, 1);
        text.Append(";");
        FinishLine();
        GenDoubleUse(dst, 0);
        text.Append("=");
        GenDoubleUse(src, 0);
        text.Append(";");
    }
}

// @ 0x102315b0 forced 0,1,7,8,9,12,10,11,3,4,5,6,2; counts entry=1000 fill; speed off
void DPCCodeEmitter::GenMultibyteAssign(Tuple *dst, Tuple *src, int tag)
{
    unsigned size = (unsigned short)dst->type.bits & 0xfff;
    int out = dst->sym->offset / 4;
    int in = src->sym->offset / 4;
    if (tag) {
        for (unsigned i = 0; i < size / 4; ++i) {
            GenArrayUse(dst, out + i, 1);
            text.Append("=");
            if (src->sym->base->flags & 4)
                GenArrayUse(src, in + i, 1);
            else
                text.Append("0");
            text.Append(";");
            FinishLine();
        }
    } else {
        for (unsigned i = 0; i < size / 4; ++i) {
            GenArrayUse(dst, out + i, 0);
            text.Append("=");
            GenArrayUse(src, in + i, 0);
            text.Append(";");
            FinishLine();
        }
    }
}

// @ 0x10232570 forced 0,1,2,3,4,10,5,6,7,8,9; counts entry=1 fill; speed off
void DPCCodeEmitter::GenReadMultibyte(Tuple *dst, Tuple *offset)
{
    unsigned size = (unsigned short)dst->type.bits & 0xfff;
    int first = dst->sym->offset / 4;
    if (dst->sym->base->flags & 4) {
        for (unsigned i = 0; i < size / 4; ++i) {
            GenArrayUse(dst, first + i, 1);
            text.Append("=");
            if (tagged)
                GenMemResourceLoad(offset, i, 1);
            else
                text.Append("0");
            text.Append(";");
            FinishLine();
        }
    }
    for (unsigned i = 0; i < size / 4; ++i) {
        GenArrayUse(dst, first + i, 0);
        text.Append("=");
        GenMemResourceLoad(offset, i, 0);
        text.Append(";");
        FinishLine();
    }
}

// @ 0x10233a10 exact
void DPCCodeEmitter::GenWriteDword(Tuple *offset, Tuple *src, TupleType type)
{
    if (((1u << src->kind) & 6) && (src->sym->flags & 1) && tagged) {
        GenMemResourceStoreStart(offset, 0, 1);
        GenReinterpreter(g_103fa598);
        text.Append("(");
        GenVarUse(src, 1, 1, 0);
        text.Append(")");
        GenMemResourceStoreComplete();
        FinishLine();
    }
    GenMemResourceStoreStart(offset, 0, 0);
    if (UseDwordType(type))
        GenReinterpreter(type);
    else
        GenReinterpreter(g_103fa598);
    text.Append("(");
    GenVarUse(src, 1, 0, 0);
    text.Append(")");
    GenMemResourceStoreComplete();
    FinishLine();
}

// @ 0x10232e50 forced frame align pad; spill dim; prio t261 first; reg t261 ebx
void HLSLEmitter::GenTextureIndex(unsigned dim, Tuple *x, Tuple *y, Tuple *z)
{
    GenShortVectorType(BASE_DEFAULT, dim);
    text.Append(" _idx;");
    FinishLine();
    if (dim == 1)
        text.Append(" _idx");
    else
        text.Append(" _idx.x");
    text.Append("=");
    GenVarUse(x, 1, 0, 0);
    text.Append(";");
    FinishLine();
    if (dim > 1) {
        text.Append(" _idx.y");
        text.Append("=");
        GenVarUse(y, 1, 0, 0);
        text.Append(";");
        FinishLine();
    }
    if (dim > 2) {
        text.Append(" _idx.z");
        text.Append("=");
        GenVarUse(z, 1, 0, 0);
        text.Append(";");
        FinishLine();
    }
}

// @ 0x102305f0 exact
void HLSLEmitter::GenInterlockedMethodForInterface(unsigned short op)
{
    text.Append("void ");
    text.Append((char *)Intrin_attrs[op].name);
    text.Append("Op");
    text.Append("(");
    GenDefaultPrimType();
    text.Append("idx, ");
    if (op == 0x96f) {
        GenDefaultPrimType();
        text.Append("cmp_val, ");
    }
    if (op != 0xb7e && op != 0xb80)
        GenDefaultPrimType();
    else
        text.Append("int ");
    text.Append("val, out ");
    if (op != 0xb7e && op != 0xb80)
        GenDefaultPrimType();
    else
        text.Append("int ");
    text.Append("org_val);");
    FinishLine();
}

// @ 0x1022f010 forced 0,1,3,2; frame align on; counts entry=1000 bi@9.0=0:0:0 fill; speed off; reg node esi; reg t283 esi
void HLSLEmitter::GenConstBufferAndThreadGroupDecl()
{
    unsigned slot = 0;
    BufferMap::iterator it;
    it.node = output->buffers->head->left;
    for (;; ++it, ++slot) {
        BufferMap::Tree::Node *node = it.node;
        BufferMap::iterator end;
        end.node = output->buffers->head;
        if (!(it != end))
            break;
        unsigned id = node->value.first, size = node->value.second;
        text.Format("cbuffer %s%d : register(b%d)", "CB_", id, slot);
        text.Append("{");
        GenDefaultPrimType();
        text.Format("%s%d[%d];", "_const_buffer_", id, size);
        text.Append("}");
        FinishLine();
    }
    text.Format("[numthreads(%d, %d, %d)] ", output->x, output->y, output->z);
    FinishLine();
}
