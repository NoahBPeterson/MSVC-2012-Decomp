class Tuple;

struct DPCCodeEmitter {
    struct TextBuffer {
        template <class T> void __thiscall Append(T v);
    };
    char pad[0x18];
    TextBuffer buf;
protected:
    void __thiscall GenVarUse(Tuple *, int, int, int);
    void __thiscall GenDoubleUse(Tuple *, int);
    void __thiscall GenDoubleAssignRhs(Tuple *);
};

// @ 0x1022f890 forced frame align pad
void __thiscall DPCCodeEmitter::GenDoubleAssignRhs(Tuple *t)
{
    if (*(unsigned char *)((char *)t + 0xc) == 8) {
        GenVarUse(t, 1, 0, 0);
        buf.Append<char *>(";");
        return;
    }
    buf.Append<char *>("asdouble(");
    GenDoubleUse(t, 1);
    buf.Append<char *>(",");
    GenDoubleUse(t, 0);
    buf.Append<char *>(");");
}
