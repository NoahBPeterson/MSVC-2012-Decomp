// Functions of mod.obj, wpabu.obj and reader.obj (batch 148).
#include "bottomup.h"
#include "fesymbol.h"
#include "module.h"
#include "func.h"
#include "tuple.h"
#include "staticvalue.h"

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };

struct tagSSRMAP;
struct tagCALLGRAPHNODE;

#pragma pack(push, 1)
#pragma pack(pop)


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

struct tagBUINFO {
    char pad_0[0x50];
    BottomUpInformation info;     // 0x50
};

extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern tagMOD MainMod;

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
    static StaticValue<tagMOD *> g_1030403c;                  // the last one of the list
    tagMOD *mod = (tagMOD *)getmem(4, sizeof(tagMOD));
    if (fresh) {
        mod->ssrMap = (tagSSRMAP **)getmem(4, 0x1000);
        mod->flags388 |= 0x10;
    } else
        *mod = MainMod;
    mod->fileId = -1;
    mod->flags388 &= ~0x40;
    mod->sourceName = name;
    mod->next = 0;
    mod->files = 0;
    mod->objects = 0;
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
    mod->hasPch = 0;
    if (ModListHead.value)
        g_1030403c.value->next = mod;
    else
        ModListHead.value = mod;
    g_1030403c.value = mod;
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
        int f18 = (int)mod->emitted;
        int f1c = (int)mod->emitTail;
        if (!(mod->flags388 & 4)) {
            tls->field_854 = mod->sourceName;
            startproc(sym);
            if (PogoMasterFlag.value)
                PogoFunctionInit(sym);
            tagFUNC *func = dop2_GetInitialTuples();
            if (func) {
                if (PogoMasterFlag.value)
                    PogoCgPrePass(pogo);
                else
                    CgExamineFunc(func, (tagCALLGRAPHNODE *)func->symbol->entry_char);
                WpaBottomUpProcessFunc(func);
            }
            if (PogoMasterFlag.value == 2 && pogo)
                PogoDbCloseFunction();
            tls->field_850->emitted = 0;
            tls->field_850->emitTail = 0;
            endproc();
            tls->field_850 = mod;
            tls->field_850->emitted = (tagSYMLIST *)f18;
            tls->field_850->emitTail = (tagSYMLIST *)f1c;
        }
    }
}
