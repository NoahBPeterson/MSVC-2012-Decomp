// build: /O2
// The rest of bgi.obj's global initialisers (the first half is in initializers_b90.cpp):
// the alignments of the two initializer segments, the module's AccessControlled
// globals, the hash table and the symbol list that BGIInit sets up. Neither the
// functions nor their globals have public names, so they carry their addresses.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
struct tagSYMBOL;
struct tagSYMLIST;
struct _tag_NSYMLIST {
    unsigned count;
    tagSYMLIST *head;
    tagSYMLIST *tail;
    unsigned pool;
};
struct StringHash {
    unsigned size;                                     // BGIInit makes it 0x4a3
    char *buckets;                                     // +0x04
};

extern int g_103e798c, g_103e7990;                     // alignment of the segments g_103e7974 and g_103e7978
extern AccessControlled<long, ValidateNoWorkerWrite> g_103e7988;               // how many initializer functions there are
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e797c, g_103e7980;
extern StringHash g_103e7994;
extern _tag_NSYMLIST g_103e7954;

// @ 0x10256fb0 exact
void sub_10256fb0()
{
    g_103e7990 = 8;
}

// @ 0x10256fc0 exact
void sub_10256fc0()
{
    g_103e7988.value = 0;
}

// @ 0x10256fd0 exact
void sub_10256fd0()
{
    g_103e798c = 0x10;
}

// @ 0x10256fe0 exact
void sub_10256fe0()
{
    g_103e7980.value = 0;
}

// @ 0x10256ff0 exact
void sub_10256ff0()
{
    g_103e7994 = StringHash();
}

// @ 0x10257000 exact
void sub_10257000()
{
    g_103e7954 = _tag_NSYMLIST();
}

// @ 0x10257020 exact
void sub_10257020()
{
    g_103e797c.value = 0;
}
