// build: ltcg
// CoffInit: store the emitter's settings and create the COFF tables (coffemit.obj).
// Adapted from the 2005 source (MSVC-2005-Decomp/c2/coffemit.c:54).
struct tagMOD {
    tagMOD *next;              // 0
    char *name;                // 4
    char field_8[0x380];
    unsigned long field_388;   // 0x388
    char field_38c[8];
    union {
        unsigned long field_394;   // 0x394
        struct {
            unsigned long : 16;
            unsigned long field_394_16 : 1;
        };
    };
    unsigned long field_398;   // 0x398
};

struct COFF_INIT {
    unsigned short version;    // 0
    unsigned short machine;    // 2
    unsigned long field_4;     // 4
    unsigned long field_8;     // 8
    unsigned long field_c;     // 0xc
    unsigned long field_10;    // 0x10
    unsigned long field_14;    // 0x14
    unsigned long field_18;    // 0x18
    unsigned long featValue;   // 0x1c
    unsigned char field_20;    // 0x20
};



template <class T, class Policy> class AccessControlled {
public:
    T value;
    operator T() const { return value; }
};
class ValidateNoWorkerWrite;
extern unsigned long g_103e6fa8, g_103e6fb4, g_103e6fb8, g_103e6fbc;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> g_103e6fa4;

class ValidateNoWorkerWrite;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e6fd8;
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> g_103e6fc4;
class ValidateNoWorkerWrite;
extern AccessControlled<long, ValidateNoWorkerWrite> g_103e6fc0;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e6fb0;
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> g_103e6fac;
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned char, ValidateNoWorkerWrite> g_103e6fa2;
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned short, ValidateNoWorkerWrite> g_103e6fa0;
extern AccessControlled<int, ValidateNoWorkerWrite> CilToObjPass, Ltcg, Fcvtcil;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern int g_103e7760;

struct TlsState {
    char field_0[0x854];
    char *moduleName;          // 0x854
    char field_858[0x58e4 - 0x858];
    int field_58e4;            // 0x58e4
    int field_58e8;            // 0x58e8
    int field_58ec;            // 0x58ec
};
__declspec(thread) TlsState tls_0;

// The body of src/ltcg/module.cpp: the link sees from it which registers the call below leaves alone.
__declspec(noinline) unsigned long LtcgGetCilObjHeaderSize()
{
    int flags = g_103e7760;
    int version = (flags & 2) || ((flags & 8) && flags >= 0) ? 2 : 1;
    switch (version) {
    case 1: return 0x20;
    default: return 0x2c;
    }
}
struct tagSYMBOL;
unsigned long __fastcall CoffEmitSymbol(char *name, long section, unsigned char storage, unsigned long value,
    unsigned short type, tagSYMBOL *sym);

struct tagCOFF_PHYSSECT;
struct tagCOFF_SYM;

template <int N, class T> class BTree;
extern BTree<10, tagCOFF_PHYSSECT> *g_103e6fcc, *g_103e6fdc;
extern AccessControlled<BTree<10, tagCOFF_PHYSSECT> *, ValidateNoWorkerWrite> g_103e6fe0;
extern AccessControlled<BTree<10, tagCOFF_SYM> *, ValidateNoWorkerWrite> g_103e6fe4;

template <int N, class T, class A, class B, class C>
T *__fastcall Allocate(A &&a, B &&b, C &&c);
template <int N, class T, class A, class B>
T *__fastcall Allocate(A &&a, B &&b);

// @ 0x101002a0 forced 0,2,4,5,7,8,9,10,11,13,15,16,18,20,24,21,23,22,26,25,27,28,30,32,33,34,35,36,37,38,40,42,43,3,6,1,14,19,39,41/12,17,29,31; shrinkwrap off; order 6 1 < 2 < 3; order 8 1 < 2 < 3; order 11 1 < 2 < 3; order 13 1 < 2 < 3; order 15 1 < 2 < 3
int __fastcall CoffInit(COFF_INIT *ci)
{
    if (ci->version != 1)
        return 0;
    g_103e6fa0.value = ci->machine;
    g_103e6fa4.value = ci->field_8;
    g_103e6fa8 = ci->field_c;
    g_103e6fac.value = ci->field_4;
    g_103e6fb4 = ci->field_10;
    g_103e6fb8 = ci->field_14;
    g_103e6fbc = ci->field_18;
    g_103e6fa2.value = ci->field_20;
    if (CilToObjPass)
        g_103e6fc0.value = LtcgGetCilObjHeaderSize();
    else
        g_103e6fc0.value = 0;
    g_103e6fcc = Allocate<10, BTree<10, tagCOFF_PHYSSECT> >(7, 9, 1);
    g_103e6fdc = Allocate<10, BTree<10, tagCOFF_PHYSSECT> >(7, 8, 1);
    g_103e6fe0.value = Allocate<10, BTree<10, tagCOFF_PHYSSECT> >(7, 8, 1);
    g_103e6fe4.value = Allocate<10, BTree<10, tagCOFF_SYM> >(6, Ltcg && !Fcvtcil ? 0xe : 0xa);
    g_103e6fc4.value = 0;
    g_103e6fd8.value = 0;
    tls_0.field_58e8 = 0;
    tls_0.field_58e4 = 0;
    g_103e6fb0.value = 1;
    tls_0.field_58ec = 0;

    if (ci->featValue != 0)
        CoffEmitSymbol("@comp.id", -1, 3, ci->featValue, 0, 0);

    unsigned long feat = 0;
    tagMOD *mod;
    for (mod = ModListHead; mod; mod = mod->next) {
        tls_0.moduleName = mod->name;
        if (!(mod->field_398 & 1))
            break;
    }
    if (!mod)
        feat |= 2;
    for (mod = ModListHead; mod; mod = mod->next) {
        tls_0.moduleName = mod->name;
        if (mod->field_388 & 8)
            break;
    }
    if (!mod)
        feat |= 4;
    for (mod = ModListHead; mod; mod = mod->next) {
        tls_0.moduleName = mod->name;
        if ((mod->field_398 & 8) && !(mod->field_398 & 0x80000000)) {
            feat |= 8;
            break;
        }
    }
    feat |= 0x80000090;
    for (mod = ModListHead; mod; mod = mod->next) {
        tls_0.moduleName = mod->name;
        if (!(mod->field_398 & 0x4000))
            break;
    }
    if (!mod)
        feat |= 0x40000000;
    for (mod = ModListHead; mod; mod = mod->next) {
        tls_0.moduleName = mod->name;
        if (!(mod->field_394_16))
            break;
    }
    if (!mod)
        feat |= 0x100;
    for (mod = ModListHead; mod; mod = mod->next) {
        tls_0.moduleName = mod->name;
        if (!(mod->field_394 & 0x20000))
            break;
    }
    if (!mod)
        feat |= 0x200;
    CoffEmitSymbol("@feat.00", -1, 3, feat, 0, 0);
    return 1;
}
