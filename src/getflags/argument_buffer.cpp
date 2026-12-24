// build: ltcg /O2 /EHs-c-
// The initialiser of the argument buffer from getflags.obj. Neither the function nor the buffer has a public name, so
// both carry their addresses.
typedef unsigned short WChar;

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    AccessControlled();
    static __forceinline void *__cdecl operator new[](unsigned, void *at) { return at; }
    T value;
};

typedef AccessControlled<WChar *, ValidateNoWorkerWrite> Argument;
extern Argument g_103f98a0[50];         // room for the arguments and what the flags add (copyover)

// The original calls the array constructor iterator. c2 would inline it here; depth 0 keeps the call, and the
// __forceinline operator new[] is inlined all the same.
#pragma inline_depth(0)

// @ 0x10295380 exact
void sub_10295380()
{
    new (g_103f98a0) Argument[50];
}

// Another user of the iterator, with its own size and count: with a single caller the link leaves out the arguments
// that are always the same.
struct ArrayElementA {
    ArrayElementA();
    static __forceinline void *__cdecl operator new[](unsigned, void *at) { return at; }
    char pad[8];
};

void *MakeElements(void *at, unsigned n)
{
    return new (at) ArrayElementA[n];
}
