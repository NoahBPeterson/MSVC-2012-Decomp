// build: /Zc:wchar_t-
__declspec(noreturn) void __fastcall assert(const unsigned short *msg, int line);

class TupleType { public: unsigned value; };
struct DPCCodeEmitter {
    char pad[0x18];
    class TextBuffer {
    public:
        template <class T> void __thiscall Append(T v);
    } buf;
protected:
    void __thiscall GenReinterpreter(TupleType);
};

// @ 0x102326d0 forced 0,1,2,3,4,5,6,7,8,19,20,9,10,11,12,13,14,15,16,17,18
void __thiscall DPCCodeEmitter::GenReinterpreter(TupleType t)
{
    unsigned v = t.value;
    switch (v) {
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp", 0x14a3);
    case 0x1001: case 0x1004: case 0x1008: case 0x9000:
        buf.Append<char *>("asint"); break;
    case 0x5008:
        buf.Append<char *>("asdouble"); break;
    case 0x5004:
        buf.Append<char *>("asfloat"); break;
    case 0x2001: case 0x2004: case 0x2008: case 0x3004: case 0x3008: case 0x6001: case 0x6004:
        buf.Append<char *>("asuint"); break;
    }
}
