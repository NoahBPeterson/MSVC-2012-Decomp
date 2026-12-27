#include "context.h"
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagILMAP { char *cursor, *base; char field_8[0x124]; };
struct tagMOD {
    char field_0[0x254];
    struct tagFILEMAPLIST *files;
    struct tagOBJMAPLIST *objects;
    tagILMAP map;
    unsigned flags;
};
struct tagSYMBOL;
struct tagFUNC;
enum tagMEMPOOL { ModulePool = 8 };
template<int Pool, class T> T *Allocate();
namespace TypeSystem {
    class Builder;
    extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
    void ReadConfiguration(unsigned short *const);
}
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> TypeOptCfgFileName;
extern AccessControlled<int, ValidateNoWorkerWrite> FcvtcilLoadingPch;
extern AccessControlled<unsigned char, ValidateNoWorkerWrite> ModuleGeneratesCode;
extern AccessControlled<long, ValidateNoWorkerWrite> SsrTrailerOffset;
tagILMAP *ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
void LtcgCleanupPreviousModule();
void getsym(tagILMAP *, tagFUNC *);
tagSYMBOL *readsym(tagILMAP *, int, int, int);
void ModTransitiveReferenceClosure();
void freemem(tagMEMPOOL);

// @ 0x100f8000 forced 0,2,4,5,6,1/3
void LtcgReadGlobals(tagMOD *module)
{
    if (!TypeSystem::builder.value) {
        TypeSystem::builder.value = Allocate<4, TypeSystem::Builder>();
        TypeSystem::ReadConfiguration(TypeOptCfgFileName.value);
    }
    tlsContext.module = module;
    tagILMAP *map = ModGetILMap(&module->map, module->files, module->objects, 0);
    if (FcvtcilLoadingPch.value) {
        map->cursor = map->base + SsrTrailerOffset.value;
        readsym(map, 0, 1, 0);
    } else {
        LtcgCleanupPreviousModule();
        ModuleGeneratesCode.value = 0;
        if (!(tlsContext.module->flags & 4)) {
            getsym(map, 0);
            ModTransitiveReferenceClosure();
        }
    }
    freemem(ModulePool);
}

class CLinkData { public: void *AllocBuffer(int); };
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7f8c;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7f74;
extern AccessControlled<char *, ValidateNoWorkerWrite> g_103e7f88;
extern AccessControlled<int, ValidateNoWorkerWrite> DirectivesAreUTF8;
void obj_add_comments();
tagSYMBOL *LtcgGetNextSym(tagMOD *);
void coff_export_comment(tagSYMBOL *);
void obj_ltcg_comments(int);
void LtcgWriteMbyte(const char *, int);

// @ 0x10117570 exact
void LtcgGetDirectives(void *data, void *module)
{
    tlsContext.module = (tagMOD *)module;
    obj_add_comments();
    LtcgGetNextSym((tagMOD *)module);
    while (tagSYMBOL *sym = LtcgGetNextSym(0))
        coff_export_comment(sym);
    g_103e7f74.value = 0;
    g_103e7f8c.value = 0;
    obj_ltcg_comments(0);
    DirectivesAreUTF8.value = 0;
    g_103e7f88.value = (char *)((CLinkData *)data)->AllocBuffer(g_103e7f74.value + 1);
    g_103e7f74.value = 0;
    g_103e7f8c.value = 1;
    obj_ltcg_comments(1);
    LtcgWriteMbyte("", 1);
}
