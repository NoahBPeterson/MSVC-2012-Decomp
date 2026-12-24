// MscAssignWarning from misc.obj: warns (C4789) about an assignment past the end of a variable.
struct tagSYMBOL {
    int field_0;
    void *name;                     // 0x04
    char field_8[0x14];
    unsigned size;                  // 0x1c
    char field_20[0x1b];
#pragma pack(push, 1)
    unsigned flags3b;               // 0x3b
#pragma pack(pop)
};
class Tuple;
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;              // 0x04
    unsigned char storage;          // 0x08
    char field_9[3];
    tagSYM *base;                   // 0x0c
    char field_10[8];
    Tuple *definition;              // 0x18
    char field_1c[8];
    unsigned size;                  // 0x24
    int offset;                     // 0x28
};
class Tuple {
public:
    int field_0;
    Tuple *next;                    // 0x04
    char field_8[4];
    unsigned char kind;             // 0x0c
    char field_d[0x17];
    tagSYM *sym;                    // 0x24
    char field_28[4];
    tagSYM *baseSym;                // 0x2c
    Tuple *index;                   // 0x30
    Tuple *address;                 // 0x34
};
struct ModuleOptions {
    char field_0[0x20];
    unsigned char flags;            // 0x20
};
struct ThreadState {
    char field_0[0xdccc - 8];
    ModuleOptions **options;        // 0xdccc
    char field_dcd0[0x24];
    int globalOpt;                  // 0xdcf4
};
extern __declspec(thread) ThreadState tls_8;

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

int MscFoldConstantAddress(Tuple *address, bool *constant);
unsigned short *und_namew(tagSYMBOL *symbol, int flags);
void __cdecl warning(unsigned int level, int number, ...);
extern unsigned short g_100163bc[];         // the name of a variable without one

static __forceinline bool IsSym(Tuple *t) { return ((1 << t->kind) & 6) != 0; }
static __forceinline Tuple *Definition(Tuple *t)
{
    Tuple *definition = t->sym->definition;
    __assume(t != 0);
    return definition;
}

// @ 0x10144aa0 forced 0,18,19,32,15,1,2,3,4,5,6,7,29,8,9,10,11,12,13,14,36,20,21,22,23,24,33,34,35,16,17,25,26,27,28~,30,31~/37,38,39,40; counts entry=1000 fill L2#1=700/300 L2#2=290/10 L11#1=890/100 L11#2=5/95 L11#3=5/90 L11#4=5/85 L11#5=5/80 L11#6=5/75 L16=70/5 L20#1=850/70 L20#2=10/60 L26=900/30 L30#1=850/50 L30#2=10/40 L30#3=30/10 L37#1=800/90 L37#2=40/50 L37#3=10/40 L37#4=10/30 L37#5=15/15 L39=800/90 L42#1=0/800 L42#2=800/0 L43#1=0/0; speed off; frame align pad; reg sym$1 edi; reg available$1 esi; reg symbol$1 ebx; reg s23 ebx; reg t395 edi
void __fastcall MscAssignWarning(Tuple *t, __int64 size)
{
    if (tls_8.globalOpt && !FWvmSafe.value)
        return;
    tagSYM *sym;
    __int64 offset;
    if (t->kind == 6 &&
        t->baseSym &&
        !t->index &&
        t->address &&
        IsSym(t->address) &&
        Definition(t->address)) {
        Tuple *definition = Definition(t->address);
        sym = t->baseSym->base;
        bool constant = true;
        offset = MscFoldConstantAddress(definition, &constant);
        if (!constant)
            return;
    } else {
        if (!IsSym(t) &&
            t->kind != 3)
            return;
        sym = t->sym->base;
        offset = t->sym->offset - sym->offset;
    }
    tagSYMBOL *symbol = sym->symbol;
    if (!symbol)
        return;
    if (sym->storage == 5 &&
        ((*tls_8.options)->flags & 0x40) &&
        !t->next)
        return;
    unsigned available = symbol->size;
    if (sym->storage == 4 ||
        sym->storage == 5 ||
        sym->storage == 3 ||
        sym->storage == 6 ||
        sym->size > available)
        available = sym->size;
    if ((symbol->flags3b & 0x1e0) == 0x40)
        return;
    if (available < offset ||
        available - offset < size) {
        warning(1, 0x315, symbol->name ? und_namew(symbol, 0) : g_100163bc, available, (int)size, (int)offset);
    }
}
