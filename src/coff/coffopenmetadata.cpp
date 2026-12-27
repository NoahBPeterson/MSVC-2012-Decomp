// build: /Zc:wchar_t-
// Opens the IL map of the module and the metadata scope it holds.
#include "context.h"
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
struct tagCILMETASCOPE { int field_0; };
struct tagILMAP {
    int field_0;
    char *data;
    unsigned size;
};
struct tagMOD {
    char field_0[0x254];
    tagFILEMAPLIST *files;
    tagOBJMAPLIST *objs;
    char field_25c[0x3c];
    tagILMAP ilmap;
    char field_2a4[0x50];
    tagCILMETASCOPE scope;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> Basename;
tagILMAP *ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
void ilmap_open(unsigned short *, unsigned short *, tagILMAP *);
void ilmap_close(tagILMAP *);
void IMetaInit();
void IMetaOpenScope(tagCILMETASCOPE *, char *, unsigned);
// The IL map of the current module.
static __forceinline tagILMAP *ILMap()
{
    return ModGetILMap(&tlsContext.module->ilmap, tlsContext.module->files, tlsContext.module->objs, 5);
}
// Opens the metadata scope of the module on the data of its IL map.
static __forceinline void OpenScope(tagFILEMAPLIST *files, tagOBJMAPLIST *objs)
{
    IMetaOpenScope(&tlsContext.module->scope, ModGetILMap(&tlsContext.module->ilmap, files, objs, 5)->data,
                   ModGetILMap(&tlsContext.module->ilmap, files, objs, 5)->size);
}
// @ 0x1013de10 forced frame align on
void CoffOpenMetaData()
{
    if (!Ltcg.value) {
        unsigned short *base = Basename.value;
        ilmap_open(base, L"md", ILMap());
    }
    IMetaInit();
    OpenScope(tlsContext.module->files, tlsContext.module->objs);
    if (!Ltcg.value)
        ilmap_close(ILMap());
}
