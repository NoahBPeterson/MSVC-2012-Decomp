// Marks a symbol as referenced and queues it for emission, following a managed reference to its definition.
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
int to_be_emitted(tagSYMBOL *, int);
int SSMarkIsInstantiate(tagSYMBOL *);
void ModMarkExtEntryReferenced(tagSYMBOL *, int);
void ModMarkWeakEntryReferenced(tagSYMBOL *, int);
struct tagSYMKEYLIST;
struct tagSYMLISTOFKEYS {
    tagSYMLISTOFKEYS *next;
    tagSYMKEYLIST *keys;
    tagSYMBOL *sym;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerAccess;
extern AccessControlled<tagSYMLISTOFKEYS *, ValidateNoWorkerAccess> InitRefList;
void ModMarkSymKeyListAsReferenced(tagSYMKEYLIST *);
// @ 0x10116340 forced 0,1,4,13,14,15,17,18,32,33,19,20,21,22,23,26,27,24,25,28,29,30,5,7,8,2,3,31,6/9,10,11,12,16; frame align on; reg t293 edi
int ModMarkSymAsReferenced(tagSYMBOL *sym, int)
{
    unsigned char kind = sym->kind;
    if (kind == 4) {
        int result = 0;
        unsigned info = sym->typeInfo;
        if ((info & 0x10000) && !(sym->flags36 & 1)) {
            ModMarkWeakEntryReferenced(sym, 1);
            result = 1;
        } else if ((info & 0x1e0) == 0x80) {
            tagSYMBOL *def = sym->globalRef ? sym->globalRef->definition : 0;
            to_be_emitted(sym, sym->flags36 >> 5 & 1);
            result = 1;
            if (def && (def->typeInfo & 0x8000) && !(def->typeInfo & 0x20000) && (sym->typeInfo & 0x80000))
                sym = def;
        }
        if ((sym->typeInfo & 0x8000) && !(sym->flags5c & 0x20)) {
            to_be_emitted(sym, sym->flags36 >> 5 & 1);
            if (!(sym->typeInfo & 0x400) || (sym->typeInfo & 0x800))
                SSMarkIsInstantiate(sym);
            ModMarkExtEntryReferenced(sym, 0);
            return 1;
        }
        return result;
    }
    if (kind == 1) {
        if ((sym->flags & 0x20) && !(sym->flags & 0x40)) {
            sym->flags |= 0x40;
            if (sym->flags & 0x80)
                for (tagSYMLISTOFKEYS *l = InitRefList.value; l; l = l->next)
                    if (l->sym == sym) {
                        ModMarkSymKeyListAsReferenced(l->keys);
                        break;
                    }
        } else {
            if ((sym->typeInfo & 0x1e0) != 0x40)
                return 0;
            to_be_emitted(sym, sym->flags36 >> 5 & 1);
        }
    }
    return 1;
}
