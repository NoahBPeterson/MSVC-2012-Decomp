// build: /Zc:wchar_t- /Oi
// SsrSegmap (p2symtab.obj): gives a variable or function that has no segment yet the default one of its class, and one
// that asks for a COMDAT a segment of its own.
extern "C" void *__cdecl memset(void *, int, unsigned);
extern "C" long __cdecl _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)

struct tagMOD;
struct tagFUNC;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;            // 0x00
    char *name;                 // 0x04
    tagMOD *module;             // 0x08
    tagSYMBOL *segment;         // 0x0c
    char field_10[0x10];
    unsigned flags;             // 0x20
    char field_24[0x10];
    unsigned char kind;         // 0x34
    char field_35;
    unsigned char flags_36;     // 0x36
    char field_37[4];
    union {
        char *className;        // 0x3b: of a segment
        struct {
            unsigned field_3b_0 : 5;
            unsigned storage : 4;
            unsigned field_3b_9 : 23;
        };
    };
    unsigned char field_3f_0 : 1;       // 0x3f
    unsigned char dataClass : 3;
    unsigned char field_3f_4 : 4;
    unsigned char field_40 : 4;
    unsigned char alignmentLog2 : 4;
    char field_41[2];
    unsigned long alignment;    // 0x43
    char field_47[4];
    unsigned char segmentClass; // 0x4b
    char segmentKind;           // 0x4c
    unsigned char flags_4d;     // 0x4d
    char field_4e[4];
    unsigned long attributes;   // 0x52
    char field_56[6];
    union {
        unsigned functionFlags; // 0x5c
        struct {
            char field_5c[2];
            tagSYMBOL *base;            // 0x5e: of a segment
            unsigned char association;  // 0x62
        };
    };
};
#pragma pack(pop)
struct tagSYMTAB { tagSYMBOL *buckets[0x400]; };
struct AssociatedSymbol {
    AssociatedSymbol *next;
    tagSYMBOL *symbol;
    tagSYMBOL *owner;
};
struct tagTUPLIST;

enum tagSSR_TYPE { SSR_VARIABLE = 1, SSR_FUNCTION = 4, SSR_SEGMENT = 9 };
enum tagMEMPOOL { POOL_SYMBOLS = 4 };
enum PutSymFlags { PUTSYM_DEFAULT = 0 };
enum DataClass { CLASS_NONE_1 = 1, CLASS_DATA = 2, CLASS_NONE_3 = 3, CLASS_CONST = 4, CLASS_BSS = 6 };
enum { COMDAT_SEGMENT = 7 };

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
template<class T> class InterlockedCounter { public: volatile T value; };
class rwlock;
extern rwlock *global_symtab_lock;
class InitEHDataSeg;
template<class T, rwlock *&Lock, class Init> class SingletonPtr {
public:
    volatile T value;
    operator T();
};
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitEHDataSeg> EHDataSeg;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Data, Const, Bss;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> Seg_align;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern InterlockedCounter<unsigned long> Key;
extern tagSYMTAB Symtab0;
extern AssociatedSymbol *g_103ea488;    // the symbols whose segment goes with another symbol's
extern AssociatedSymbol *g_103ea48c;    // and the free entries of that list
// The class names of the segments.
extern char g_10016728[], g_100163ac[], g_100166e0[], g_100163a4[], g_1002a790[], g_1002a788[], g_1002a780[],
    g_1001671c[], g_1002a7a0[], g_1002a798[], g_1002a7a8[], g_1002a7b0[], g_1002a7b8[];

extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) tagSYMBOL *tls_3e0;   // the free segment records
extern __declspec(thread) int tls_1073c;

__declspec(noreturn) void __cdecl fatal(int, ...);
int ssr_sizeof(tagSSR_TYPE);
char *getmem(unsigned, unsigned);
char *pstrdup(const char *, tagMEMPOOL);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
int SsrMapSectionAttributes(tagSYMBOL *, char **, unsigned long *);
tagSYMBOL *newcomdat(char *name, char *className, unsigned long key, int type, int association, tagSYMBOL *base, int);
tagSYMBOL *seginit(tagSYMBOL *);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
tagSYMBOL *get_assocseg(tagSYMBOL *, tagSYMBOL *, tagFUNC *);
void CgAddToOrderList(tagSYMBOL *);
int MdmDataAlignment(tagSYMBOL *);
void SsrSetAlignment(tagSYMBOL *);
template<class T> void MscListUnlink(T *, T **);

// Reading through this, c2 compares a field in memory and loads it again for its use, as the original does.
template<class T> static __forceinline T Read(T &field)
{
    __assume(&field != 0);
    return field;
}
// Accessors with an assertion after the read: c2 then shifts a bit-field out before it tests it.
static __forceinline unsigned StorageOf(tagSYMBOL *sym)
{
    unsigned storage = sym->storage;
    __assume(sym != 0);
    return storage;
}
static __forceinline unsigned DataClassOf(tagSYMBOL *sym)
{
    unsigned dataClass = sym->dataClass;
    __assume(sym != 0);
    return dataClass;
}

// SsrSetAlignment, newkey and newcomdat, which the original has inlined here.
static __forceinline void SetAlignment(tagSYMBOL *sym)
{
    if (sym->kind != SSR_VARIABLE)
        return;
    if (Read(sym->segment) || StorageOf(sym) == 2 || StorageOf(sym) == 3) {
        unsigned long size = MdmDataAlignment(sym);
        unsigned log = 0;
        while (size >>= 1)
            ++log;
        sym->alignmentLog2 = (unsigned char)log;
    }
}
static __forceinline unsigned long Increment(volatile unsigned long *value)
{
    __assume(value != 0);
    return _InterlockedIncrement((volatile long *)value);
}
static __forceinline unsigned long NewKey()
{
    if (Key.value != 0) {
        unsigned long next = Increment(&Key.value);
        if (next)
            return next - 1;
    }
    fatal(0x37);
}
static __forceinline tagSYMBOL *NewFunctionSegment(char *name, unsigned long key, int type, int association,
                                                   tagSYMBOL *base)
{
    int size = ssr_sizeof(SSR_SEGMENT);
    tagSYMBOL *seg;
    if (Read(tls_3e0)) {
        seg = Read(tls_3e0);
        tls_3e0 = seg->next;
        memset(seg, 0, size);
    } else {
        seg = (tagSYMBOL *)getmem(4, size);
    }
    seg->kind = SSR_SEGMENT;
    seg->module = tls_850;
    seg->flags_36 |= 0x20;
    SSSetKey(seg, key);
    seg->name = name;
    seg->segmentKind = (char)type;
    seg->className = g_10016728;
    seg->segmentClass = COMDAT_SEGMENT;
    seg->association = (unsigned char)association;
    seg->base = base;
    if (association == 5)
        base->flags_4d |= 1;
    else if (association != 8)
        seg->attributes = base->attributes;
    unsigned long attributes;
    SsrMapSectionAttributes(seg, 0, &attributes);
    seg->attributes = attributes;
    return seg;
}

// The class of a variable that is defined here, or that is a common one, goes by its flags.
static __forceinline void AdjustDataClass(tagSYMBOL *sym, int kind)
{
    if (kind == SSR_VARIABLE && !Read(sym->segment)) {
        unsigned dataClass = sym->dataClass;
        switch (dataClass) {
        case CLASS_DATA:
        case CLASS_CONST:
            switch (StorageOf(sym)) {
            case 4:
                if (dataClass == CLASS_CONST)
                    break;
            case 1:
                if (sym->flags & 0x480)
                    sym->dataClass = CLASS_DATA;
                else
                    sym->dataClass = CLASS_BSS;
                break;
            }
            break;
        }
    }
}

static __forceinline void SetDefaultSegment(tagSYMBOL *sym, int kind)
{
    if (kind == SSR_VARIABLE && !Read(sym->segment)) {
        unsigned dataClass = DataClassOf(sym);
        switch (dataClass) {
        case CLASS_NONE_1:
        case CLASS_NONE_3:
            sym->segment = 0;
            break;
        case CLASS_DATA:
        case CLASS_CONST:
            switch (StorageOf(sym)) {
            case 1:
            case 4:
                if (dataClass == CLASS_CONST)
                    sym->segment = Const.value;
                else
                    sym->segment = Data.value;
                break;
            case 3:
                sym->flags &= ~0x60;
                sym->segment = Data.value;
                break;
            }
            break;
        case CLASS_BSS:
            sym->segment = Bss.value;
            break;
        default:
            sym->segment = EHDataSeg;
            break;
        }
    }
}

static __forceinline char *NameFor(tagSYMBOL *sym, int copyName)
{
    if (copyName)
        return pstrdup(sym->name, POOL_SYMBOLS);
    return sym->name;
}

// @ 0x10123a30 open 85% regalloc: the source is whole and has the frame of the original; ours keeps a zero in a register and copyName in the stack where the original has copyName in ebx, and the original leaves two arguments of newcomdat unset
void SsrSegmap(tagSYMBOL *sym, int copyName)
{
    int kind = sym->kind;
    AdjustDataClass(sym, kind);
    SetDefaultSegment(sym, kind);
    if (sym->flags & 0x20) {
        tagSYMBOL *base = sym->segment;
        if (base->segmentClass != COMDAT_SEGMENT && !(sym->flags & 0x20000000)) {
            tagSYMBOL *seg;
            if (sym->kind == SSR_FUNCTION) {
                int association = sym->functionFlags & 0x880 ? 2 : 1;
                int type = base->segmentKind;
                unsigned long alignment = type == 0x1b ? 0x10 : Seg_align.value;
                char *name = NameFor(sym, copyName);
                tagSYMBOL *parent = sym->segment;
                seg = NewFunctionSegment(name, NewKey(), type, association, parent);
                seg->alignment = alignment;
                if (Read(Ltcg.value) && tls_1073c != 2)
                    CgAddToOrderList(sym);
            } else {
                unsigned long alignment = 1;
                unsigned long key = newkey();
                int association = sym->flags & 0x20000 ? 6 : sym->flags & 0x40000 ? 7 : 2;
                switch (base->segmentKind) {
                case 0:
                    seg = newcomdat(NameFor(sym, copyName), g_10016728, key, 0, association, base, 0);
                    alignment = Seg_align.value;
                    break;
                case 1:
                    seg = newcomdat(NameFor(sym, copyName), g_100163ac, key, 1, association, base, 0);
                    break;
                case 3:
                    seg = newcomdat(NameFor(sym, copyName), g_100166e0, key, 3, association, base, 0);
                    break;
                case 4:
                    seg = newcomdat(NameFor(sym, copyName), g_100163a4, key, 4, association, base, 0);
                    break;
                case 5:
                    seg = newcomdat(NameFor(sym, copyName), g_1002a790, key, 5, association, base, 0);
                    break;
                case 6:
                    seg = newcomdat(NameFor(sym, copyName), g_1002a788, key, 6, association, base, 0);
                    break;
                case 7:
                    seg = newcomdat(NameFor(sym, copyName), g_1002a780, key, 7, association, base, 0);
                    break;
                case 0xb:
                    seg = newcomdat(NameFor(sym, copyName), g_1001671c, key, 0xb, association, base, 0);
                    break;
                case 0x16:
                    seg = newcomdat(NameFor(sym, copyName), g_1002a7a0, key, 4, association, base, 0);
                    alignment = 1;
                    break;
                case 0x17:
                    seg = newcomdat(NameFor(sym, copyName), g_1002a798, key, 4, association, base, 0);
                    break;
                case 0x18:
                    seg = newcomdat(NameFor(sym, copyName), g_1002a7a8, key, 0x18, association, base, 0);
                    break;
                case 0x19:
                    seg = newcomdat(NameFor(sym, copyName), g_1002a7b0, key, 0x19, association, base, 0);
                    break;
                case 0x1d:
                    if (sym->flags & 0x400000) {
                        AssociatedSymbol *item = g_103ea488;
                        while (item->symbol != sym)
                            item = item->next;
                        seg = get_assocseg(item->owner, sym, 0);
                        MscListUnlink((tagTUPLIST *)item, (tagTUPLIST **)&g_103ea488);
                        item->next = g_103ea48c;
                        g_103ea48c = item;
                        sym->segment = seg;
                        SsrSetAlignment(sym);
                        return;
                    }
                    seg = newcomdat(NameFor(sym, copyName), base->className, key, base->segmentKind, association, base,
                                    0);
                    break;
                case 0x1f:
                    seg = newcomdat(NameFor(sym, copyName), g_1002a7b8, key, 0x1f, association, base, 0);
                    break;
                default:
                    __assume(0);
                }
                seg->module = sym->module;
                seg->alignment = alignment;
            }
            if (seg->segmentKind == 0 || seg->segmentKind == 0x1b || seg->segmentKind == 0x20 ||
                seg->segmentKind == 0x1f)
                seg = seginit(seg);
            sym->segment = putsym(&Symtab0, seg, PUTSYM_DEFAULT);
        }
    }
    SetAlignment(sym);
}
