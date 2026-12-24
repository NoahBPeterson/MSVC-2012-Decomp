// Functions of mod.obj, wpabu.obj and reader.obj (batch 148).
#include "tuple.h"

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };

struct tagSSRMAP;
struct tagCALLGRAPHNODE;

// The module record.
struct tagMOD {
    tagMOD *next;                 // 0x000
    unsigned short *name;         // 0x004: the module's file name
    int field_8;                  // 0x008
    tagSSRMAP **ssrMap;           // 0x00c
    char field_10[8];             // 0x010
    int field_18;                 // 0x018
    int field_1c;                 // 0x01c
    char field_20[0x230];         // 0x020
    int field_250;                // 0x250
    int field_254;                // 0x254
    int field_258;                // 0x258
    int field_25c;                // 0x25c
    int field_260;                // 0x260
    int field_264;                // 0x264
    int field_268;                // 0x268
    int field_26c;                // 0x26c
    int field_270;                // 0x270
    int field_274;                // 0x274
    int field_278;                // 0x278
    int field_27c;                // 0x27c
    int field_280;                // 0x280
    int field_284;                // 0x284
    int field_288;                // 0x288
    int field_28c;                // 0x28c
    int field_290;                // 0x290
    int field_294;                // 0x294
    int field_298;                // 0x298
    int field_29c;                // 0x29c
    int field_2a0;                // 0x2a0
    int field_2a4;                // 0x2a4
    int field_2a8;                // 0x2a8
    int field_2ac;                // 0x2ac
    int field_2b0;                // 0x2b0
    char field_2b4[0xd4];         // 0x2b4
    unsigned int flags;           // 0x388
    char field_38c[0x24];         // 0x38c
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;               // 0x08
    char field_c[0x14];
    unsigned int flags;           // 0x20
    char field_24[0x10];
    unsigned char kind;           // 0x34
    char field_35[6];
    unsigned int typeInfo;        // 0x3b
    char field_3f[0x19];
    char *entry;                  // 0x58
    unsigned int flags_5c;        // 0x5c
    char field_60[0x4e];
    unsigned int flags_ae;        // 0xae
};
#pragma pack(pop)

struct tagFUNC {
    tagSYMBOL *symbol;            // 0x00
    char field_4[0xe0];
    unsigned int flags_e4;        // 0xe4
};

// The compiler's thread block, as far as these functions read it.
struct TlsBlock {
    char pad_0[0xe4];
    unsigned int field_e4;        // 0xe4
    char pad_e8[0x850 - 0xe8];
    tagMOD *field_850;            // 0x850
    void *field_854;              // 0x854
    char pad_858[0xdccc - 0x858];
    tagFUNC *field_dccc;          // 0xdccc
};

// What a push-state tuple points at (Tuple::field_3c).
struct tagPUSHSTATE {
    char field_0[8];
    unsigned int flags_8;         // 0x08
    char field_c[4];
    unsigned char flags_10;       // 0x10
};

class BottomUpInformation {
public:
    bool get_ipIsNoThrow();       // ?get_ipIsNoThrow@BottomUpInformation@@QAE_NXZ
};
struct tagBUINFO {
    char pad_0[0x50];
    BottomUpInformation info;     // 0x50
};

extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern tagMOD MainMod;
extern tagMOD *g_1030403c;
extern int g_103fa9d4;

extern "C" unsigned long __readfsdword(unsigned long);
extern "C" void _ReadWriteBarrier();
extern "C" unsigned long _tls_index;      // __tls_index: slot index into the thread-local array
#pragma intrinsic(__readfsdword)
#pragma intrinsic(_ReadWriteBarrier)

char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall startproc(tagSYMBOL *);
tagFUNC *__fastcall dop2_GetInitialTuples();
void __fastcall CgExamineFunc(tagFUNC *, tagCALLGRAPHNODE *);
void __fastcall WpaBottomUpProcessFunc(tagFUNC *);
void __fastcall endproc();
void __fastcall PogoFunctionInit(tagSYMBOL *);
void __fastcall PogoCgPrePass(int);
extern "C" __declspec(dllimport) void __stdcall PogoDbCloseFunction();

// @ 0x100f7f00 forced 0,2,3,5,6,8,1,7/4
tagMOD *__fastcall ModNew(unsigned short *name, int fresh)
{
    if (!(g_103fa9d4 & 1)) {
        g_103fa9d4 |= 1;
        g_1030403c = 0;
    }
    tagMOD *mod = (tagMOD *)getmem(4, sizeof(tagMOD));
    if (fresh) {
        mod->ssrMap = (tagSSRMAP **)getmem(4, 0x1000);
        mod->flags |= 0x10;
    } else
        *mod = MainMod;
    mod->field_250 = -1;
    mod->flags &= ~0x40;
    mod->name = name;
    mod->next = 0;
    mod->field_254 = 0;
    mod->field_258 = 0;
    mod->field_25c = 0;
    mod->field_260 = 0;
    mod->field_268 = 0;
    mod->field_26c = 0;
    mod->field_274 = 0;
    mod->field_278 = 0;
    mod->field_280 = 0;
    mod->field_284 = 0;
    mod->field_28c = 0;
    mod->field_290 = 0;
    mod->field_298 = 0;
    mod->field_29c = 0;
    mod->field_2a4 = 0;
    mod->field_2a8 = 0;
    mod->field_2b0 = 0;
    if (ModListHead.value)
        g_1030403c->next = mod;
    else
        ModListHead.value = mod;
    g_1030403c = mod;
    return mod;
}

// @ 0x10136540 forced 0,3,4,6,7,9,10,12,13,14,17,18,5,11,15,16/1,2,8; shrinkwrap off
void __fastcall WpaBottomUpCore(tagSYMBOL *sym, tagSYMBOL *sym2)
{
    int pogo = PogoMasterFlag.value && !(sym->flags_ae & 0x800);
    if ((sym->flags_5c & 0x20) || pogo) {
        int index = _tls_index;
        _ReadWriteBarrier();
        void **tls_array = (void **)__readfsdword(0x2c);
        TlsBlock *tls = (TlsBlock *)tls_array[index];
        tagMOD *mod = sym->module;
        tls->field_850 = mod;
        int f18 = mod->field_18;
        int f1c = mod->field_1c;
        if (!(mod->flags & 4)) {
            tls->field_854 = mod->name;
            startproc(sym);
            if (PogoMasterFlag.value)
                PogoFunctionInit(sym);
            tagFUNC *func = dop2_GetInitialTuples();
            if (func) {
                if (PogoMasterFlag.value)
                    PogoCgPrePass(pogo);
                else
                    CgExamineFunc(func, (tagCALLGRAPHNODE *)func->symbol->entry);
                WpaBottomUpProcessFunc(func);
            }
            if (PogoMasterFlag.value == 2 && pogo)
                PogoDbCloseFunction();
            tls->field_850->field_18 = 0;
            tls->field_850->field_1c = 0;
            endproc();
            tls->field_850 = mod;
            tls->field_850->field_18 = f18;
            tls->field_850->field_1c = f1c;
        }
    }
}
