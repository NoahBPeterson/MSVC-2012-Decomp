// A one-word global initialiser from pogolayout.obj: it clears the word it names. Neither the
// function nor the global has a public name, so both carry their addresses.
class ValidateNoWorkerWrite {};

// volatile: the original stores with a mov, where /O1 clears a plain field with an and.
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> g_103fa224;

// @ 0x10296030 exact
void sub_10296030()
{
    g_103fa224.value = 0;
}
