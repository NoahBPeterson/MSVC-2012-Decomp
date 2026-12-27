struct tagFILEMAPLIST {
    char field_0[0x14];
    void *view;
};
struct tagOBJMAPLIST {
    tagOBJMAPLIST *next, *prev;
    int field_8;
    void *sections[8], *views[8];
    unsigned sizes[8], offsets[8], mappedSizes[8];
    int owners[8];
    tagFILEMAPLIST *file;
};
struct tagMOD {
    char field_0[0x254];
    tagFILEMAPLIST *file;
    tagOBJMAPLIST *object;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagOBJMAPLIST *, ValidateNoWorkerWrite> g_103e7f98;
extern AccessControlled<tagOBJMAPLIST *, ValidateNoWorkerWrite> g_103e7f94;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> g_103e7f9c;
char *getmem(unsigned, unsigned);
unsigned roundUp(unsigned) throw();
extern "C" __declspec(dllimport) int __stdcall UnmapViewOfFile(const void *);

// @ 0x100fda40 forced 0,1,2,3,5,4
tagOBJMAPLIST *LtcgNewObj(tagMOD *module)
{
    tagOBJMAPLIST *obj = (tagOBJMAPLIST *)getmem(4, sizeof(tagOBJMAPLIST));
    for (int i = 0; i < 8; ++i) {
        obj->sections[i] = obj->views[i] = 0;
        obj->owners[i] = -1;
    }
    obj->next = g_103e7f94.value;
    obj->prev = 0;
    g_103e7f94.value = obj;
    if (obj->next)
        obj->next->prev = obj;
    else
        g_103e7f98.value = obj;
    module->object = obj;
    obj->file = module->file;
    return obj;
}

// @ 0x100f2240 forced 0,1,9,2/3,4,5,6,7,8
int LtcgUnmapAnObj(tagOBJMAPLIST *obj, int force)
{
    int unmapped = 0;
    if (!obj->file->view || force) {
        for (int i = 0; i < 8; ++i) {
            if (obj->owners[i] == i) {
                UnmapViewOfFile(obj->views[i]);
                g_103e7f9c.value -= roundUp(obj->mappedSizes[i]);
                unmapped = 1;
            }
            if (obj->owners[i] != -1)
                obj->owners[i] = -1;
        }
    }
    return unmapped;
}

extern unsigned g_10304034;
extern unsigned g_103fa9c4;
void *CoffGetSym(unsigned *, unsigned *);

// @ 0x100f7540 forced 0,2,3,4,8,1,5,6/7
void *LtcgGetNextCOFFSym(int explicitIndex, unsigned long *index)
{
    if (!(g_103fa9c4 & 1)) {
        g_103fa9c4 |= 1;
        g_10304034 = 0;
    }
    if (explicitIndex) {
        if (!index) {
            g_10304034 = 0;
            return 0;
        }
        unsigned next = *index + 1;
        return CoffGetSym(&next, (unsigned *)index);
    }
    return CoffGetSym(&g_10304034, (unsigned *)index);
}
