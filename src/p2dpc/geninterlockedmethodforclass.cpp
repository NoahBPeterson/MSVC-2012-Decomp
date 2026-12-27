// Writes the method that does an interlocked operation on a buffer in the generated shader class.
class Tuple;
template<int Pool, class T> class UTCPoolAllocator {};
namespace std {
template<class T, class A> class vector {
public:
    void push_back(T const &);
};
}
struct ptrInfo {
    int field_0[2];
    int number;
};
#include "intrinfo.h"
struct SHADERSTATE {
    char field_0[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *lines;
};
class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template<class T> void Append(T);
        void __cdecl Format(const char *, ...);
        void NewLine();
        char field_0[0xc0];
    };
    virtual void Dummy();
    int field_4[2];
    Tuple *position;
    int field_10;
    SHADERSTATE *state;
    TextBuffer text;
protected:
    void GenDefaultPrimType();
};
class HLSLEmitter : public DPCCodeEmitter {
    void GenInterlockedMethodForClass(unsigned short, const ptrInfo &);
};
// @ 0x10230460 exact
void HLSLEmitter::GenInterlockedMethodForClass(unsigned short intrinsic, const ptrInfo &buffer)
{
    text.Append<char *>("void ");
    text.Append<char *>((char *)Intrin_attrs[intrinsic].name);
    text.Append<char *>("Op");
    text.Append<char *>("(");
    GenDefaultPrimType();
    text.Append<char *>("idx, ");
    if (intrinsic == 0x96f) {
        GenDefaultPrimType();
        text.Append<char *>("cmp_val, ");
    }
    int isSigned;
    if (intrinsic == 0xb7e || intrinsic == 0xb80) {
        isSigned = 1;
        text.Append<char *>("int ");
    } else {
        isSigned = 0;
        GenDefaultPrimType();
    }
    text.Append<char *>("val, out ");
    if (isSigned)
        text.Append<char *>("int ");
    else
        GenDefaultPrimType();
    text.Append<char *>("org_val) {");
    text.Append<char *>(intrinsic == 0x96f ? "INTERLOCKED_OP_ON_D3D_BUFFER_3_ARGS" : "INTERLOCKED_OP_ON_D3D_BUFFER_2_ARGS");
    text.Append<char *>("(");
    text.Append<char *>((char *)Intrin_attrs[intrinsic].name);
    text.Append<char *>(",");
    text.Format("%s%d, ", "_GV_buffer_rw_", buffer.number);
    text.Append<char *>("idx, ");
    if (intrinsic == 0x96f)
        text.Append<char *>("cmp_val, ");
    text.Append<char *>("val, org_val); }");
    state->lines->push_back(position);
    text.NewLine();
}
