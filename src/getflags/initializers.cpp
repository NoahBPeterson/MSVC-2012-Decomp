// build: /O2
// The global initialisers from getflags.obj: the state of the flag reader. Neither the functions nor the globals have
// public names, so both carry their addresses. Compiled for speed: /O1 would store the zeros with a
// shorter "and", the original has a plain mov (and argument_buffer.cpp's "mov edx, 4" is code for speed too).
typedef unsigned short WChar;

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};

extern AccessControlled<WChar *, ValidateNoWorkerWrite> g_103f9894;     // the argument that is being read
extern AccessControlled<WChar *, ValidateNoWorkerWrite> g_103f9898;     // the place in it

// @ 0x10295370 exact
void sub_10295370()
{
    g_103f9894.value = 0;
}

// @ 0x102953a0 exact
void sub_102953a0()
{
    g_103f9898.value = 0;
}
