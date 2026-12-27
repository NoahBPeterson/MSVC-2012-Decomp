// DPC/HLSL emitter methods.
#include <sstream>
#include "pool.h"

typedef std::basic_stringstream<char, std::char_traits<char>, UTCPoolAllocator<7, char> > PoolStringStream;

// The real TextBuffer lays out its stream at +0 and count fields at +0xb0.  This view
// lets NewLine name those members without changing the (shared) TextBuffer layout.
struct TextBufferView {
    PoolStringStream streamObj;
    int field_b0, field_b4, field_b8, field_bc;
};

struct tagLOOP {
    tagLOOP *field_0;
    tagLOOP *field_4;
};

class Tuple;
struct ptrInfo;

// The emitter's write path is dispatched virtually; the slot at +0x14 performs the write.
struct WriteVtbl {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void GenWrite(int tmp, unsigned a, ptrInfo const &p, Tuple *t);
};

enum BASE_TYPE_ID_TYPE { BT_VOID = 0 };

class DPCCodeEmitter {
public:
    __declspec(noinline) void LoopFastOptCheck(tagLOOP *loop);
    void LoopFastOptCheckNests(tagLOOP *loop);
    class TextBuffer {
    public:
        template <class T> void Append(T s);
        void NewLine();
    };
protected:
    virtual void dummy();
    char field_4[0x14];
    TextBuffer buffer;
    void GenDefaultPrimType();
    void GenMemResourceStoreComplete();
    void GenVar(Tuple *t, int a, int b, int c, int d);
    void GenVarDecl(Tuple *t, int n);
    template <int T> void GenMemoryOp(unsigned a, ptrInfo const &p, Tuple *t, unsigned b, unsigned c, BASE_TYPE_ID_TYPE d, unsigned e);
    int GenMemResourceNameToTmp(unsigned a, ptrInfo const &p);
    template <int T> void GenReadWrite(int tmp, unsigned a, ptrInfo const &p, Tuple *t);
};

class HLSLEmitter {
    virtual void dummy();
    char field_0[0x14];
    DPCCodeEmitter::TextBuffer buffer;
    virtual void GenGroupVarStorageClass();
};


// @ 0x10235350 exact
void DPCCodeEmitter::TextBuffer::NewLine()
{
    TextBufferView *v = (TextBufferView *)this;
    std::ostream *out = this ? &v->streamObj : 0;
    *out << "\n";
    ++v->field_b0;
    v->field_b8 = 1;
}

// @ 0x10234c60 exact
void DPCCodeEmitter::LoopFastOptCheckNests(tagLOOP *loop)
{
    for (; loop; loop = loop->field_0) {
        LoopFastOptCheckNests(loop->field_4);
        LoopFastOptCheck(loop);
    }
}

// @ 0x102303d0 exact
void HLSLEmitter::GenGroupVarStorageClass()
{
    buffer.Append("groupshared ");
}

// @ 0x10226bb0 exact
template <> void DPCCodeEmitter::GenMemoryOp<1>(unsigned a, ptrInfo const &p, Tuple *t, unsigned b, unsigned c, BASE_TYPE_ID_TYPE d, unsigned e)
{
    int tmp = GenMemResourceNameToTmp(a, p);
    GenReadWrite<0>(tmp, a, p, t);
}

// @ 0x102270f0 exact
template <> void DPCCodeEmitter::GenMemoryOp<3>(unsigned a, ptrInfo const &p, Tuple *t, unsigned b, unsigned c, BASE_TYPE_ID_TYPE d, unsigned e)
{
    int tmp = GenMemResourceNameToTmp(a, p);
    WriteVtbl *self = (WriteVtbl *)this;
    self->GenWrite(tmp, a, p, t);
}

// (also written as 0x1022f710 in src/p2dpc/defaulttype.cpp, exact there; that one counts)
void DPCCodeEmitter::GenDefaultPrimType()
{
    buffer.Append("uint");
    buffer.Append(" ");
}

// @ 0x102314f0 exact
void DPCCodeEmitter::GenMemResourceStoreComplete()
{
    buffer.Append(")");
    buffer.Append(";");
}
