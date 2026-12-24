// build: ltcg
// HLSLEmitter: the classes that wrap the shader's buffers, and the interlocked operations.
#include <map>
#include <vector>
#include "pool.h"
enum BASE_TYPE_ID_TYPE { BT_INVALID };
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(unsigned value) : bits(value) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
extern TupleType g_103fa598;             // the default type of the shader's words
struct SymbolInfo {
    char field_0[0x20];
    unsigned flags;                      // 0x20
};
struct SymbolOwner {
    int field_0;
    SymbolInfo *info;
};
struct tagSYM {
    TupleType type;
    char field_4[8];
    SymbolOwner *owner;                  // 0xc
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    char field_14[0x1c];
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct ptrInfo {
    int isBuffer;
    int isWritten;
    unsigned slot;
    int field_c;
    int field_10;
    unsigned dimension;
    BASE_TYPE_ID_TYPE type;
    unsigned count;
    unsigned symbol;
};
struct INTRINSICINFO {
    char *name;
    int field_4[5];
};
extern INTRINSICINFO g_102e7684[];
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleVector;
template<> void TupleVector::push_back(Tuple *const &);
// The lookup in the map of buffers has the same code as the one in a map of longs, and the linker kept that name.
typedef std::map<unsigned, long, std::less<unsigned>, UTCPoolAllocator<8, std::pair<unsigned, long> > > BufferMap;
typedef std::_Tree<std::_Tmap_traits<unsigned, long, std::less<unsigned>, UTCPoolAllocator<8, std::pair<unsigned, long> >, false> > BufferTree;
template<> BufferTree::iterator BufferTree::find(const unsigned &);
struct callStubInfo {
    char field_0[0x20];
    int namedBuffers;                    // 0x20
    char field_24[0x14];
    int interlocked;                     // 0x38
    char field_3c[0x40];
    TupleVector *lines;                  // 0x7c
};
callStubInfo *sub_102342d0();
// Is the symbol's memory shared by a thread group? The body is here because the caller relies on edx, which it leaves alone.
__declspec(noinline) int sub_102348a0(tagSYM *sym)
{
    SymbolInfo *info = sym->owner->info;
    return info ? info->flags & 0x10000000 : 0;
}
struct tagFUNC;
class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        char field_0[0xc0];
        template<class T> void Append(T);
        void __cdecl Format(const char *, ...);
        void NewLine();
    };
    int field_4;
    tagFUNC *func;
    Tuple *current;
    BufferMap *infos;                    // 0x10
    callStubInfo *state;                 // 0x14
    TextBuffer text;                     // 0x18
    unsigned bufferCount;                // 0xd8
    void *blocks;
    char *resourceName;                  // 0xe0
    char field_e4[0xc];
    int usesClasses;                     // 0xf0
protected:
    virtual void Slot0();
    void GenDefaultPrimType();
    void GenPrimType(TupleType);
    void GenReinterpreter(TupleType);
    void GenVarUse(Tuple *, int, int, int);
    int GenAssignmentOperator(Tuple *);
    void GenOffset(Tuple *, unsigned);
    void GenMemResourceLoad(Tuple *, unsigned, int);
    void GenMemResourceStoreStart(Tuple *, unsigned, int);
    void GenMemResourceStoreComplete();
    __forceinline const ptrInfo &InfoOf(const unsigned &number)
    {
        // The original keeps the iterator in memory although nothing reads it again.
        BufferMap::_Nodeptr node = infos->find(number)._Ptr;
        BufferMap::_Nodeptr volatile found = node;
        return *(const ptrInfo *)&node->_Myval.second;
    }
    __forceinline void EndLine()
    {
        state->lines->push_back(current);
        text.NewLine();
    }
};
class HLSLEmitter : public DPCCodeEmitter {
    virtual void GenInterlockedOp(int, tagSYM *, Tuple *);
    void GenInterlockedMethodForClass(unsigned short, const ptrInfo &);
    void GenBufferInterfaceClasses();
};

void Use(void *);                        // takes an address, never called
static __forceinline int LeafMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline Tuple *IndexOrNone(int indexed, Tuple *address)
{
    if (!indexed)
        return 0;
    return address;
}

// @ 0x1022e420 forced frame align pad
void HLSLEmitter::GenBufferInterfaceClasses()
{
    unsigned j = 0;
    for (unsigned i = 0; i < bufferCount; ) {
        unsigned number = i + 1;
        BufferMap::const_iterator it = infos->find(number);
        if (0)
            Use(&it);                   // its address is taken: the original keeps it in memory
        ptrInfo info = *(const ptrInfo *)&it->second;
        if (info.isBuffer) {
            text.Append<char *>("class ");
            text.Format(" %s%d%s : %s", "BufferClass_", i, "_RO", "ROBufferInterface");
            text.Append<char *>("{");
            EndLine();
            GenDefaultPrimType();
            text.Append<char *>("Load");
            text.Append<char *>("(");
            GenDefaultPrimType();
            text.Append<char *>("idx) { ");
            text.Format("return %s(%s%d, idx); }", "LOAD_FROM_D3D_BUFFER",
                info.isWritten ? "_GV_buffer_rw_" : "_GV_buffer_ro_", info.slot);
            EndLine();
            text.Append<char *>("};");
            EndLine();
            if (info.isWritten) {
                text.Append<char *>("class ");
                text.Format(" %s%d%s : %s", "BufferClass_", i, "_RW", "RWBufferInterface");
                text.Append<char *>("{");
                EndLine();
                EndLine();
                GenDefaultPrimType();
                text.Append<char *>("Load");
                text.Append<char *>("(");
                GenDefaultPrimType();
                text.Append<char *>("idx) { ");
                text.Format("return %s(%s%d, idx); }", "LOAD_FROM_D3D_BUFFER", "_GV_buffer_rw_", info.slot);
                EndLine();
                text.Append<char *>("void ");
                text.Append<char *>("Store");
                text.Append<char *>("(");
                GenDefaultPrimType();
                text.Append<char *>("idx, ");
                GenDefaultPrimType();
                text.Append<char *>("val) { ");
                text.Format("%s(%s%d, idx, val);", "STORE_TO_D3D_BUFFER", "_GV_buffer_rw_", info.slot);
                text.Append<char *>("}");
                EndLine();
                if (sub_102342d0()->interlocked) {
                    GenInterlockedMethodForClass(0x96d, info);
                    GenInterlockedMethodForClass(0x96e, info);
                    GenInterlockedMethodForClass(0x96f, info);
                    GenInterlockedMethodForClass(0x970, info);
                    GenInterlockedMethodForClass(0x971, info);
                    GenInterlockedMethodForClass(0x972, info);
                    GenInterlockedMethodForClass(0xb7e, info);
                    GenInterlockedMethodForClass(0xb7f, info);
                    GenInterlockedMethodForClass(0xb80, info);
                    GenInterlockedMethodForClass(0xb81, info);
                }
                text.Append<char *>("}");
                text.Append<char *>(";");
                EndLine();
            }
        }
        i = number;
    }
    while (j < bufferCount) {
        unsigned number = j + 1;
        BufferMap::const_iterator it = infos->find(number);
        if (0)
            Use(&it);                   // its address is taken: the original keeps it in memory
        ptrInfo info = *(const ptrInfo *)&it->second;
        if (info.isBuffer) {
            text.Format("%s %s%d;", info.isWritten ? "RWBufferInterface" : "ROBufferInterface", "Buffer_", j);
            EndLine();
        }
        j = number;
    }
}

// @ 0x102306f0 forced frame align on; reg value ecx
void HLSLEmitter::GenInterlockedOp(int indexed, tagSYM *sym, Tuple *t)
{
    Tuple *address = t->src;
    Tuple *value = address->next;
    Tuple *compare = value->next;
    if (compare)
        compare = LeafMask(compare) ? compare : 0;
    Tuple *dst = t->dst;
    if (dst)
        dst = LeafMask(dst) ? dst : 0;
    unsigned short op = t->intrinNum;
    int isSigned;
    if (op == 0xb7e) {
        isSigned = 1;
    } else {
        isSigned = 0;
        if (op == 0xb80)
            isSigned = 1;
    }
    if (sym && !sub_102348a0(sym)) {
        // Memory that only this thread sees: plain loads and stores.
        if (dst) {
            GenVarUse(dst, 0, 0, 0);
            int close = GenAssignmentOperator(dst);
            if (isSigned)
                text.Append<char *>("(int)");
            GenMemResourceLoad(IndexOrNone(indexed, address), 0, 0);
            if (close)
                text.Append<char *>(")");
            text.Append<char *>(";");
        }
        if (op == 0x96f) {
            text.Append<char *>("if (");
            GenVarUse(compare, 1, 0, 0);
            text.Append<char *>("==");
            GenMemResourceLoad(IndexOrNone(indexed, address), 0, 0);
            text.Append<char *>(") {");
        }
        GenMemResourceStoreStart(IndexOrNone(indexed, address), 0, 0);
        if (isSigned) {
            if (sym->type.bits == 0x1004)
                GenReinterpreter(0x1004);
            else
                GenReinterpreter(g_103fa598);
            text.Append<char *>("(");
            text.Append<char *>("(int)");
        }
        GenVarUse(value, 1, 0, 0);
        switch (op) {
        case 0x96d:
            text.Append<char *>("+");
            break;
        case 0x96e:
            text.Append<char *>("&");
            break;
        case 0x971:
            text.Append<char *>("|");
            break;
        case 0x972:
            text.Append<char *>("^");
            break;
        case 0xb80:
        case 0xb81:
            text.Append<char *>("<");
            break;
        case 0xb7e:
        case 0xb7f:
            text.Append<char *>(">");
            break;
        }
        if (op != 0x970 && op != 0x96f) {
            if (isSigned)
                text.Append<char *>("(int)");
            GenMemResourceLoad(IndexOrNone(indexed, address), 0, 0);
        }
        if (op == 0xb7e || op == 0xb7f || op == 0xb80 || op == 0xb81) {
            text.Append<char *>("?");
            GenVarUse(value, 1, 0, 0);
            text.Append<char *>(":");
            GenMemResourceLoad(IndexOrNone(indexed, address), 0, 0);
            if (isSigned)
                text.Append<char *>(")");
        }
        GenMemResourceStoreComplete();
        if (op == 0x96f)
            text.Append<char *>("}");
    } else {
        int needsDummy = 0;
        if (!dst)
            needsDummy = 1;
        text.Append<char *>("{");
        if (dst) {
            GenPrimType(dst->type);
            text.Append<char *>(" retVal;");
        } else if (needsDummy) {
            if (isSigned)
                text.Append<char *>("int ");
            else
                GenDefaultPrimType();
            text.Append<char *>("dummy;");
        }
        if (indexed) {
            if (usesClasses)
                text.Append<char *>(op == 0x96f ? "INTERLOCKED_OP_ON_BUFFER_3_ARGS" : "INTERLOCKED_OP_ON_BUFFER_2_ARGS");
            else
                text.Append<char *>(op == 0x96f ? "INTERLOCKED_OP_3_ARGS_WITH_FREE_FUNC" : "INTERLOCKED_OP_2_ARGS_WITH_FREE_FUNC");
            text.Append<char *>("(");
            text.Append<char *>(g_102e7684[op].name);
            if (usesClasses && state->namedBuffers)
                text.Append<char *>("Op");
            text.Append<char *>(", ");
            if (isSigned && !usesClasses)
                text.Append<char *>("(int)");
            text.Append<char *>(resourceName);
            text.Append<char *>(", ");
            GenOffset(address, 0);
        } else {
            text.Append<char *>(g_102e7684[op].name);
            text.Append<char *>("(");
            if (isSigned)
                text.Append<char *>("(int)");
            text.Append<char *>(resourceName);
        }
        text.Append<char *>(",");
        if (op == 0x96f) {
            GenVarUse(compare, 1, 0, 0);
            text.Append<char *>(",");
        }
        if (isSigned)
            text.Append<char *>("(int)");
        GenVarUse(value, 1, 0, 0);
        if (dst)
            text.Append<char *>(", retVal");
        else if (needsDummy)
            text.Append<char *>(", dummy");
        text.Append<char *>(");");
        if (dst) {
            GenVarUse(dst, 0, 0, 0);
            int close = GenAssignmentOperator(dst);
            text.Append<char *>("retVal");
            if (close)
                text.Append<char *>(")");
            text.Append<char *>(";");
        }
        text.Append<char *>("}");
    }
}
