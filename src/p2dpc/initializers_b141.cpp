// Global initialisers of p2dpc.obj. Neither these functions nor most of their globals have public names, so
// both carry their addresses.
namespace Concurrency {
class __declspec(dllimport) reader_writer_lock {
public:
    reader_writer_lock();
private:
    char field_0[0x24];
};
}
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline void Set(const TupleType &other) { bits = other.bits; }
};
class ValidateNoWorkerWrite;
template<class T, class Validate> class AccessControlled {
public:
    volatile T value;
};

extern Concurrency::reader_writer_lock g_103fa564;
extern TupleType g_103fa558, g_103fa55c, g_103fa594, g_103fa598;
extern AccessControlled<int, ValidateNoWorkerWrite> DumpAmpShaderInfo;
void sub_101a60e0(void (*fn)());        // _OurAtExit, dll.obj
void sub_10297880();                    // destroys the lock

// @ 0x10296ab0 exact
void sub_10296ab0()
{
    g_103fa564.Concurrency::reader_writer_lock::reader_writer_lock();
    sub_101a60e0(sub_10297880);
}

// @ 0x10296ad0 exact
void sub_10296ad0()
{
    g_103fa594.Set(g_103fa558);
}

// @ 0x10296ae0 exact
void sub_10296ae0()
{
    DumpAmpShaderInfo.value = 0;
}

// @ 0x10296af0 exact
void sub_10296af0()
{
    g_103fa598.Set(g_103fa594);
}

// @ 0x10296b00 exact
void sub_10296b00()
{
    g_103fa55c.Set(g_103fa558);
}
