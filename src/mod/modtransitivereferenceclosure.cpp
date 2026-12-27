// Marks everything reachable from the initializers and the module's symbols as referenced, then frees the initializer reference lists.
#pragma pack(push, 1)
struct tagMOD;
struct tagGLOBALREF;
struct tagSYMBOL {
    tagSYMBOL *nextL2;
    unsigned short *name;           // 0x4
    tagMOD *module;                 // 0x8
    int field_c;
    int field_10;
    unsigned long l1Key;            // 0x14
    int field_18;
    int type;                       // 0x1c
    union {
        unsigned flags;             // 0x20
        struct {
            unsigned : 5;
            unsigned initState : 2; // bits 5-6
            unsigned : 25;
        } bits;
    };
    int field_24;
    unsigned long key;              // 0x28
    int field_2c[2];
    unsigned char kind;             // 0x34: 1 managed, 4 native
    unsigned char field_35;
    unsigned char flags36;          // 0x36
    unsigned char field_37[4];
    union {
        unsigned typeInfo;          // 0x3b
        struct {
            unsigned : 5;
            unsigned category : 4;  // bits 5-8
            unsigned : 6;
            unsigned isExtEntry : 1; // bit 15
            unsigned isWeak : 1;    // bit 16
            unsigned : 15;
        } info;
    };
    unsigned char field_3f[0x15];
    tagGLOBALREF *globalRef;        // 0x54
    unsigned char field_58[4];
    unsigned char flags5c;          // 0x5c
    unsigned short refCount;        // 0x5d
};
#pragma pack(pop)
struct tagGLOBALREF { tagSYMBOL *definition; };
struct tagSSRMAP;
struct tagPCHFILELIST;
struct tagMOD {
    tagMOD *next;
    void *field_4;
    unsigned short *name;           // 0x8
    tagSSRMAP **ssrMap;             // 0xc
    char field_10[0x250 - 0x10];
    int field_250;
    int field_254, field_258;
    int field_25c, field_260, field_264;
    int field_268, field_26c, field_270;
    int field_274, field_278, field_27c;
    int field_280, field_284, field_288;
    int field_28c, field_290, field_294;
    int field_298, field_29c, field_2a0;
    int field_2a4, field_2a8, field_2ac;
    tagPCHFILELIST *pch;            // 0x2b0
    char field_2b4[0x388 - 0x2b4];
    unsigned flags388;              // 0x388
    char field_38c[0x398 - 0x38c];
    unsigned flags398;              // 0x398
    char field_39c[0x3b0 - 0x39c];
};
extern __declspec(thread) tagMOD *tls_850;
struct tagSYMKEYLIST {
    tagSYMKEYLIST *next;
    unsigned long key;
};
struct tagSYMLISTOFKEYS {
    tagSYMLISTOFKEYS *next;
    tagSYMKEYLIST *keys;
    tagSYMBOL *sym;
};
struct tagL2REPLACEDSYMTAB { tagSYMBOL *buckets[512]; };
extern tagL2REPLACEDSYMTAB L2ReplacedSymtab;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerAccess;
extern AccessControlled<tagSYMLISTOFKEYS *, ValidateNoWorkerAccess> InitRefList;
extern AccessControlled<tagSYMLISTOFKEYS *, ValidateNoWorkerAccess> InitRefFreeList;
extern AccessControlled<tagSYMKEYLIST *, ValidateNoWorkerAccess> SymKeyFreeList;
void ModMarkSymKeyListAsReferenced(tagSYMKEYLIST *);
tagSYMBOL *ModForeachSsr(tagMOD *);
void ModDoTransitiveReferenceClosure(tagSYMBOL *, int);
void ModMarkExtEntryReferenced(tagSYMBOL *, int);
void ModMarkWeakEntryReferenced(tagSYMBOL *, int);
template<class T> void MscListFreeList(T *, T **);
// @ 0x10117740 forced 0,4,1,3,2,5,7,6,8,9,19,10,11,18,20,21,22,23,24,12,13,14,15,16,17; conv ?ModDoTransitiveReferenceClosure@@YIXPAUtagSYMBOL@@H@Z dead=1; conv ?ModMarkExtEntryReferenced@@YIXPAUtagSYMBOL@@H@Z dead=1
void ModTransitiveReferenceClosure()
{
    for (tagSYMLISTOFKEYS *l = InitRefList.value; l; l = l->next)
        if (l->sym->bits.initState != 1)
            ModMarkSymKeyListAsReferenced(l->keys);
    ModForeachSsr(tls_850);
    tagSYMBOL *sym;
    while ((sym = ModForeachSsr(0)) != 0)
        ModDoTransitiveReferenceClosure(sym, 0);
    for (int i = 0; i < 512; i++)
        for (sym = L2ReplacedSymtab.buckets[i]; sym; sym = sym->nextL2)
            if (sym->module == tls_850 && sym->kind == 4) {
                if ((sym->typeInfo & 0x8000) && (sym->flags5c & 0x20))
                    ModMarkExtEntryReferenced(sym, 0);
                else if ((sym->typeInfo & 0x10000) && (sym->flags36 & 1))
                    ModMarkWeakEntryReferenced(sym, 1);
            }
    if (InitRefList.value) {
        for (tagSYMLISTOFKEYS *l = InitRefList.value; l; l = l->next)
            MscListFreeList(l->keys, &SymKeyFreeList.value);
        MscListFreeList((tagSYMKEYLIST *)InitRefList.value, (tagSYMKEYLIST **)&InitRefFreeList.value);
        InitRefList.value = 0;
    }
}
