// build: /GS
// Opens the IL map of a module, from either the binary header or the file.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    T value;
};

struct tagMOD {
    tagMOD *next;
    void *context;
    char field_8[0x380];
    unsigned char ilFlags;
    char field_389[15];
    unsigned char targetFlags;
};
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> Basename;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) char tls_8[];

// Reached through the address of the thread's state, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
static __forceinline tagMOD *&State_850()
{
    char *state = tls_8;
    __assume(state != 0);
    return *(tagMOD **)(state + 0x848);
}

struct tagILMAP {
    void *mapping;
    void *data;
};

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(
    unsigned, unsigned long, const char *, int, unsigned short *, int);
void __fastcall ilmap_open(unsigned short *, unsigned short *, tagILMAP *);
void __fastcall BinHeaderGetIl(tagILMAP *, char *);

// @ 0x100fba20 forced 0,2,3/1; frame align pad
void __fastcall IlOpen(tagILMAP *map, char *filename)
{
    if (State_850()->ilFlags & 1) {
        BinHeaderGetIl(map, filename);
    } else {
        unsigned short buf[4];
        MultiByteToWideChar(0, 0, filename, -1, buf, 4);
        ilmap_open(Basename.value, buf, map);
    }
}
