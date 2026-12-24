// One-word global initialisers from p2symtab.obj: each clears the word it names. The functions
// have no public names and carry their addresses, as do five of the globals, whose types are
// therefore a guess; the other four have theirs.
struct tagSYMKEYLIST;
class ValidateNoWorkerAccess {};
class ValidateNoWorkerWrite {};

// volatile: the original stores with a mov, where /O1 clears a plain field with an and.
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea428;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea434;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea43c;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea488;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea48c;
extern AccessControlled<int, ValidateNoWorkerWrite> QuestionHasCorsig;
extern AccessControlled<int, ValidateNoWorkerWrite> WideAsmIL;
extern AccessControlled<long, ValidateNoWorkerWrite> SsrTrailerOffset;
extern AccessControlled<tagSYMKEYLIST *, ValidateNoWorkerAccess> SymKeyFreeList;

// @ 0x10284bc0 exact
void sub_10284bc0()
{
    g_103ea43c.value = 0;
}

// @ 0x10284bd0 exact
void sub_10284bd0()
{
    QuestionHasCorsig.value = 0;
}

// @ 0x10284be0 exact
void sub_10284be0()
{
    g_103ea428.value = 0;
}

// @ 0x10284bf0 exact
void sub_10284bf0()
{
    g_103ea434.value = 0;
}

// @ 0x10284c00 exact
void sub_10284c00()
{
    SsrTrailerOffset.value = 0;
}

// @ 0x10284c10 exact
void sub_10284c10()
{
    g_103ea48c.value = 0;
}

// @ 0x10284c20 exact
void sub_10284c20()
{
    g_103ea488.value = 0;
}

// @ 0x10284c30 exact
void sub_10284c30()
{
    SymKeyFreeList.value = 0;
}

// @ 0x10284c40 exact
void sub_10284c40()
{
    WideAsmIL.value = 0;
}
