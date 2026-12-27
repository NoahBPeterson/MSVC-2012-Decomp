struct tagMOD;
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    char field_c[0x28];
    unsigned char kind;
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
template <class T> T *MscListNew(int pool, T **freeList);


template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> g_103e81b4;
class ValidateNoWorkerWrite;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e81ac;
class ValidateNoWorkerWrite;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e81a8;

// Remembers a function or variable of the module being read.
// @ 0x100f45d0 forced 0,1,3,4,2~
void ModAddToSsrList(tagSYMBOL *sym)
{
    if (sym->module == g_103e81b4.value && (sym->kind == 4 || sym->kind == 1)) {
        tagSYMLIST *entry = MscListNew(0x11, &g_103e81ac.value);
        entry->sym = sym;
        entry->next = g_103e81a8.value;
        g_103e81a8.value = entry;
    }
}
