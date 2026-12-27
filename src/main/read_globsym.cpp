// Reads the global symbols of the current module, or of every module under link-time code generation.
#include "context.h"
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
        for (tlsContext.module = ModListHead.value; tlsContext.module; tlsContext.module = tlsContext.module->next) {
            tlsContext.moduleName = tlsContext.module->symtab;
            tlsContext.tls_11560 = 0;
            getsym(ModGetILMap(&tlsContext.module->il, tlsContext.module->files, tlsContext.module->objects, 0), 0);
        }
        return;
    }
    tlsContext.tls_11560 = 0;
    unsigned flags = tlsContext.module->flags_398;
    if (((flags & 2) || (flags & 8) && !(flags & 0x80000000)) && !(tlsContext.module->flags_388 & 4))
        CoffOpenMetaData();
    getsym(ModGetILMap(&tlsContext.module->il, tlsContext.module->files, tlsContext.module->objects, 0), 0);
    ilmap_close(ModGetILMap(&tlsContext.module->il, tlsContext.module->files, tlsContext.module->objects, 0));
    if (!(tlsContext.module->flags_388 & 3))
        MscListUnlink(tlsContext.module, &ModListHead.value);
}
