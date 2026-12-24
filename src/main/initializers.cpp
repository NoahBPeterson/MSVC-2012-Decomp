// One-word global initialisers from main.obj. The functions carry their addresses.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};

struct HINSTANCE__;
extern volatile int g_103e7fd8;
extern AccessControlled<HINSTANCE__ *, ValidateNoWorkerWrite> UIHandle;     // the module with the messages

// @ 0x102840f0 exact
void sub_102840f0()
{
    g_103e7fd8 = 0;
}

// @ 0x10284100 exact
void sub_10284100()
{
    UIHandle.value = 0;
}
