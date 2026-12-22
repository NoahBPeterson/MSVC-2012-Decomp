// Reads the global symbols of the current module, or of every module under link-time code generation.
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
struct tagILMAP { int field_0; };
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
struct tagFUNC;
struct tagMOD {
    tagMOD *next;
    void *symtab;
    char field_8[0x24c];
    tagFILEMAPLIST *files;
    tagOBJMAPLIST *objects;
    tagILMAP il;
    char field_260[0x128];
    unsigned char flags_388;
    char field_389[0xf];
    unsigned flags_398;
};
struct ThreadState {
    char field_8[0x848];
    tagMOD * module;
    void * symtab;
    char field_858[0x10d08];
    int field_11560;
};
extern __declspec(thread) ThreadState tls_8;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
tagILMAP *ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
void getsym(tagILMAP *, tagFUNC *);
void ilmap_close(tagILMAP *);
void CoffOpenMetaData();
template <class T> void MscListUnlink(T *, T **);
// @ 0x100fb670 forced 0,5,6,10~,4,12,7,8,9,11/1,2,3
void read_globsym()
{
    if (Ltcg.value) {
        for (tls_8.module = ModListHead.value; tls_8.module; tls_8.module = tls_8.module->next) {
            tls_8.symtab = tls_8.module->symtab;
            tls_8.field_11560 = 0;
            getsym(ModGetILMap(&tls_8.module->il, tls_8.module->files, tls_8.module->objects, 0), 0);
        }
        return;
    }
    tls_8.field_11560 = 0;
    unsigned flags = tls_8.module->flags_398;
    if (((flags & 2) || (flags & 8) && !(flags & 0x80000000)) && !(tls_8.module->flags_388 & 4))
        CoffOpenMetaData();
    getsym(ModGetILMap(&tls_8.module->il, tls_8.module->files, tls_8.module->objects, 0), 0);
    ilmap_close(ModGetILMap(&tls_8.module->il, tls_8.module->files, tls_8.module->objects, 0));
    if (!(tls_8.module->flags_388 & 3))
        MscListUnlink(tls_8.module, &ModListHead.value);
}
