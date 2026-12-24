// Global initialisers from coff.obj. The functions carry their addresses.
struct tagSYMBOL;
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> DirectivesAreUTF8;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Drectve;

// @ 0x10255f10 exact
void sub_10255f10()
{
    DirectivesAreUTF8.value = 0;
}

// @ 0x10255f20 exact
void sub_10255f20()
{
    Drectve.value = 0;
}
