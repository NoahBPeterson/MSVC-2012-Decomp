// Turns a managed entry point into an unmanaged one, moving its call graph node to the new entry symbol.
struct tagCILMETASCOPE {
    int field_0;
};
struct tagCALLGRAPHNODE {
    int field_0;
    struct tagSYMBOL *sym;          // 0x04
};
struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;          // 0x2f4
    char field_2f8[0xa0];
    unsigned char field_398;        // 0x398
};
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    const char *name;               // 0x04
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    union {
        unsigned bits;              // 0x3b
        struct {
            unsigned bits_0 : 2;
            unsigned bits_2 : 3;
            unsigned cls : 4;
            unsigned bits_9 : 23;
        };
    };
    unsigned char field_3f;
    char field_40[0xd];
    unsigned field_4d;              // 0x4d
    char field_51[3];
    tagSYMBOL **field_54;           // 0x54
    tagCALLGRAPHNODE *node;         // 0x58
    union {
        unsigned field_5c;
        struct {
            unsigned char field_5c_0;
            unsigned short field_5d;
        };
    };
    char field_60[2];
    unsigned char field_62;
    char field_63[0x2f];
    tagSYMBOL *field_92;            // 0x92
    tagSYMBOL *field_96;            // 0x96
    int field_9a;
    unsigned long token;            // 0x9e
};
#pragma pack(pop)
struct TLSSTATE { char field_0[0x848]; tagMOD *module; };
extern __declspec(thread) TLSSTATE tls_8;
static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}
void CiFixThunkName(tagSYMBOL *);
unsigned long ModHashName(const char *);
tagSYMBOL *ModFindL2Ssr(tagSYMBOL *, unsigned long, int);
void CgMoveCallees(tagCALLGRAPHNODE *, tagCALLGRAPHNODE *);
void CgRemoveNode(tagCALLGRAPHNODE *);
void ModRemoveFromEeList(tagSYMBOL *);
void SsrSegmap(tagSYMBOL *, int);
unsigned long SSMarkWasUsed(tagSYMBOL *);
void coff_symbol(tagSYMBOL *);
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
static __forceinline bool IsKind(unsigned char kind, int wanted) { return kind == wanted; }
static __forceinline bool IsStorage(tagSYMBOL *segment, int wanted)
{
    unsigned char kind = segment->field_62;
    __assume(kind <= 0x20);
    return kind == wanted;
}
// @ 0x101b1b10 forced 0,1,2,9,10,11,12,16/3,4,5,6,7,8,13,14,15; frame align pad; conv ?coff_symbol@@YIXPAUtagSYMBOL@@@Z dead=0
tagSYMBOL *CiChangeManagedEntryToUnmanaged(tagSYMBOL *sym, tagSYMBOL *entry, int emit)
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    if (!(state->module->field_398 & 1)) {
        sym->field_92 = entry;
        entry->flags = entry->flags & 0xfeffffff | 0x800000;
        unsigned bits = entry->bits;
        if (Bit(bits, 17)) {
            entry->field_96 = 0;
            entry->bits = bits & 0xfffdffff | 0x100000;
            entry->flags = sym->flags & 0xffdfffff;
            entry->field_5c = sym->field_5c;
            CiFixThunkName(entry);
            if (Ltcg.value && NoCodeGenPass.value) {
                unsigned long hash = ModHashName(entry->name);
                tagSYMBOL *other = ModFindL2Ssr(entry, hash, 0);
                if (other && other != entry && (other->flags & 0x20) && IsStorage(other->segment, 2)) {
                    entry->field_5c &= ~0x20;
                    CgMoveCallees(entry->node, other->node);
                    other->flags |= 0x2000;
                    entry = other;
                }
            }
        }
    }
    ModRemoveFromEeList(sym);
    if (sym->node && entry) {
        CgMoveCallees(entry->node, sym->node);
        CgRemoveNode(entry->node);
        tagCALLGRAPHNODE *node = sym->node;
        entry->node = node;
        node->sym = entry;
        sym->node = 0;
    }
    sym->bits = sym->bits & 0xffff7e9f | 0x80080;
    SsrSegmap(sym, 0);
    if (emit && (!(sym->field_36 & 2) || !sym->field_54[3])) {
        SSMarkWasUsed(sym);
        sym->field_36 &= ~2;
        coff_symbol(sym);
    }
    return sym;
}
