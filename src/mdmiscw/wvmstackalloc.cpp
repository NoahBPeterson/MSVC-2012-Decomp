// build: /Zc:wchar_t-
// Counts the uses of the managed function's locals and gives each a number, the most used first.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; struct { unsigned char size; unsigned char field_25; }; tagSYMBOL *global; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *last;
};
struct BlockRange {
    tagBLOCK *first;
    tagBLOCK *last;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    struct tagMOD *mod;
    char field_c[0xc];
    int offset;
    int field_1c;
    unsigned flags;
    int field_24;
    unsigned key;
    char field_2c[9];
    unsigned char field_35;
    char field_36[0xa];
    unsigned char field_40;
    char field_41[0xc];
    unsigned field_4d;
    char field_51[4];
    struct tagCORSIG *signature;
    char field_59[0x49];
    unsigned long localSignature;
};
#pragma pack(pop)
struct tagCORSIG {
    unsigned length;
    unsigned char bytes[1];
};
struct tagMOD {
    char field_0[0x2f4];
    char scope[0xa0];
    unsigned flags;
};
struct tagSYM {
    unsigned type;
    tagSYMBOL *symbol;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *owner;
    char field_10[0x1c];
    unsigned index;
    int field_30;
    tagSYM *next;
    int field_38;
    int field_3c;
    unsigned uses;
    char field_44[0x20];
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}
enum tagMEMPOOL {};
struct tagSYMTAB;
struct tagWVMOVERLAY;
struct tagFUNC {
    int field_0;
    int field_4;
    BlockRange *blocks;
};
extern tagSYMTAB g_103e4e58;
__declspec(noreturn) void assert(const unsigned short *, int);
void WvmFreeLocals();
void WvmAllocParams(tagFUNC *);
tagSYMBOL *symtablook(tagSYMTAB *, unsigned long);
tagSYM *WvmStackPack(tagFUNC *, tagSYM *, tagWVMOVERLAY **);
void WvmAllocLocal(tagSYM *);
void WvmAllocUnrefLocals();
void WvmAllocOverlayedSyms(tagWVMOVERLAY *);
void WvmVarSigEnd();
void freemem(tagMEMPOOL);
static __forceinline bool IsKind(unsigned char kind, int wanted) { return kind == wanted; }
struct ThreadState {
    char pad_0[0x850];
    tagMOD * f_850;
    char pad_854[0x1243d - 0x854];
    unsigned char f_1243d[0x400];
    char pad_1283d[3];
    unsigned char * f_12840;
    unsigned f_12844;
    unsigned f_12848;
    unsigned f_1284c;
};
extern __declspec(thread) ThreadState tls_0;
static __forceinline tagSYM *OwnerOf(tagSYM *sym)
{
    __assume(sym != 0);
    return sym->owner;
}
// @ 0x100ef8a0 forced 0,1,2,3,4,5,7,8,9,6,19,20,21,25,26,27,28,29,30,31,32,10,11,12,16,17,18,33,34,35,13,22/14,15,24,23; reg t480 esi; headmerge L24#1 off; reg _at$1 edi
void WvmStackAlloc(tagFUNC *func)
{
    WvmFreeLocals();
    WvmAllocParams(func);
    tagSYM *locals = 0;
    unsigned char *buffer = tls_0.f_1243d;
    __assume(buffer != 0);
    tls_0.f_12840 = buffer;
    tls_0.f_12844 = 0x400;
    tls_0.f_12848 = 5;
    tls_0.f_1284c = 0;
    Tuple *last = func->blocks->last->last;
    Tuple *next;
    for (Tuple *t = func->blocks->first->first->next; t != last; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;
        Tuple *leaf = t->src;
        if (!leaf || !In(leaf->kind, 0xc))
            continue;
        tagSYM *sym = OwnerOf(leaf->sym);
        if (!IsKind(sym->kind, 4) && !IsKind(sym->kind, 3))
            continue;
        if (sym->field_9 & 0x20) {
            if (t->opcode != 0x697)
                sym->uses++;
            continue;
        }
        if (IsKind(sym->kind, 4)) {
            if (!sym->symbol)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x2e5);
            if (Bit(sym->symbol->field_40, 0) && (sym->symbol->flags & 0x800)) {
                tagSYMBOL *other = symtablook(&g_103e4e58, sym->symbol->key);
                if (other)
                    other->flags &= ~0x800;
            }
            if (sym->symbol->flags & 0x800)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x2fd);
            sym->symbol->flags |= 0x800;
        }
        sym->field_9 |= 0x20;
        sym->next = locals;
        locals = sym;
        sym->uses = 1;
    }
    tagSYM *sorted = 0;
    while (locals) {
        tagSYM *rest = locals->next;
        tagSYM **link = &sorted;
        for (tagSYM *at = *link; at && at->uses >= locals->uses; at = *link)
            link = &at->next;
        locals->next = *link;
        *link = locals;
        locals = rest;
    }
    {
        tagWVMOVERLAY *overlays;
        for (tagSYM *sym = WvmStackPack(func, sorted, &overlays); sym; sym = sym->next)
            WvmAllocLocal(sym);
        WvmAllocUnrefLocals();
        WvmAllocOverlayedSyms(overlays);
    }
    WvmVarSigEnd();
    freemem((tagMEMPOOL)8);
}
