// build: ltcg /GS /EHs-c-
// Makes the symbol of an outlined function, with what the compiler has to remember until it compiles it.
#include <malloc.h>
#include <string.h>
#include <stdio.h>
#pragma intrinsic(strlen)

struct tagMOD;
struct tagFUNC;
struct tagSYM;
struct tagSYMTAB;
struct tagBESYMTAB;
struct tagLINERANGE;
struct tagCALLGRAPHNODE;
struct tagSYMBOL;
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
template <class T> class InterlockedCounter { public: volatile T value; };
enum tagMEMPOOL { POOL_0, POOL_4 = 4 };
enum tagSSR_TYPE { SSR_FUNCTION = 0xe };
enum PutSymFlags { PUTSYM_DEFAULT };

struct tagCORSIG { int size; unsigned char data[1]; };
struct SymMetadata { char field_0[8]; tagCORSIG *corsig; };

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x89];
    unsigned char field_89_0 : 5, field_89_5 : 1, field_89_6 : 2;
    unsigned char field_8a_0 : 4, field_8a_4 : 1, field_8a_5 : 2, field_8a_7 : 1;
    unsigned char field_8b_0 : 1, field_8b_1 : 7;
};
#pragma pack(pop)

// The options a function was called with.
struct OutlineOptions { int field_0, field_4, field_8, field_c, field_10, field_14, field_18, field_1c, field_20; };
// What is kept of a function until it is compiled.
struct OutlinedProc {
    tagFUNC *func;
    tagBESYMTAB *symbolTable;
    OutlineOptions *options;            // +8
    tagSYMBOL *symbol;                  // +0xc: the function it came from
    int field_10;
    int field_14;
    void *field_18;
    __forceinline void SetField18(void *p) { field_18 = p; }
    tagLINERANGE *firstLine;            // +0x1c
    tagLINERANGE *lastLine;             // +0x20
    int field_24;
    int field_28;
    int field_2c;
    tagSYM *registers;                  // +0x30
    int field_34;
    int field_38;
    int field_3c;
    bool field_40;
    bool optLevel;                      // +0x41
    char field_42[2];
};

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;                         // +4
    tagMOD *module;
    tagSYMBOL *segment;                 // +0xc
    char field_10[0x10];
    unsigned flags;                     // +0x20
    char field_24[0x10];
    unsigned char field_34;             // +0x34
    unsigned char field_35;
    char field_36[5];
    unsigned storage : 5;               // +0x3b
    unsigned field_3b_5 : 4;
    unsigned field_3b_9 : 6;
    unsigned field_3b_15 : 1;
    unsigned field_3b_16 : 4;
    unsigned field_3b_20 : 1;
    unsigned field_3b_21 : 11;
    char field_3f[4];
    union {
        unsigned long alignment;        // +0x43, of a segment
        struct { char field_43; int field_44; };
    };
    char field_48[0xc];
    SymMetadata *metadata;              // +0x54
    tagCALLGRAPHNODE *node;             // +0x58
    unsigned attributes;                // +0x5c
    char field_60[0x28];
    long number;                        // +0x88
    char field_8c[0x26];
    OutlinedProc *outlined;             // +0xb2
};
// What the start of a segment's symbol holds for a function in a COMDAT. The original loads the last two for
// newcomdat, which does not read them; volatile keeps the loads.
struct tagSEGMENT {
    char field_0[0x4c];
    volatile signed char comdatType;    // +0x4c
    char field_4d[0x11];
    tagSYMBOL *volatile associate;      // +0x5e
    volatile char field_62;             // +0x62
};
#pragma pack(pop)

struct ThreadState {
    char field_0[0x6a8];
    int field_6a8;                      // +0x6a8
    char field_6ac[0xdbd8 - 0x6ac];
    int field_dbd8;
    int field_dbdc;
    char field_dbe0[0xc0];
    int field_dca0;                     // +0xdca0
    int field_dca4;
    int field_dca8;
    int field_dcac;                     // +0xdcac
    char field_dcb0[0x14];
    int field_dcc4;                     // +0xdcc4
    char field_dcc8[0x28];
    unsigned char optLevel;             // +0xdcf0
    char field_dcf1[0xf];
    int field_dd00;                     // +0xdd00
    char field_dd04[0x30];
    int field_dd34;                     // +0xdd34
    char field_dd38[0x113f4 - 0xdd38];
    tagSYM *registers;                  // +0x113f4
    char field_113f8[0x11538 - 0x113f8];
    tagLINERANGE *firstLine;            // +0x11538
    tagLINERANGE *lastLine;
    char field_11540[8];
    int field_11548;                    // +0x11548
    char field_1154c[0x20];
    int field_1156c;                    // +0x1156c
    char field_11570[0x123f4 - 0x11570];
    int managed;                        // +0x123f4
    int field_123f8, field_123fc, field_12400, field_12404, field_12408, field_1240c, field_12410, field_12414, field_12418;
};
// Defined here so that this file's own link puts it at 0 of the thread's block, as in the original.
__declspec(thread) ThreadState tls_0;

extern InterlockedCounter<long> ExtNumber;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> Seg_align;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern tagSYMTAB Symtab0;

extern "C" long _InterlockedIncrement(long volatile *);
#pragma intrinsic(_InterlockedIncrement)
extern "C" unsigned char _interlockedbittestandset(long volatile *, long);
#pragma intrinsic(_interlockedbittestandset)

char *getmem(unsigned pool, unsigned size);
char *pstrdup(const char *, tagMEMPOOL);
tagSYMBOL *newsym(tagSSR_TYPE, tagMEMPOOL);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
void SSMarkIsBottomUpSafe(tagSYMBOL *);
tagCALLGRAPHNODE *CgAddNode(tagSYMBOL *, int);
void LinCloneLineMap(tagLINERANGE **, tagLINERANGE **);
tagSYM *RegCreateRegTable();
tagSYMBOL *newcomdat(char *, char *, unsigned long, int, int, tagSYMBOL *, int);
tagSYMBOL *seginit(tagSYMBOL *);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);

// Its own body (p2symtab-accessors/symtab.cpp, 0x100f1930): the caller below relies on edx, which it leaves alone.
__declspec(noinline) int SSMarkIsInstantiate(tagSYMBOL *symbol)
{
    return !_interlockedbittestandset((long volatile *)&symbol->attributes, 5);
}

static __forceinline void SaveOptions(OutlineOptions *options)
{
    options->field_0 = tls_0.managed;
    options->field_4 = tls_0.field_123f8;
    options->field_8 = tls_0.field_123fc;
    options->field_c = tls_0.field_12404;
    options->field_10 = tls_0.field_12408;
    options->field_14 = tls_0.field_1240c;
    options->field_18 = tls_0.field_12414;
    options->field_1c = tls_0.field_12418;
    options->field_20 = tls_0.field_12410;
}

static __forceinline tagSYMBOL *MakeCodeComdat(char *name, char comdatType, tagSYMBOL *associate, char field_62)
{
    return seginit(newcomdat(name, "CODE", newkey(), comdatType, 1, associate, field_62));
}

// The assumptions here and in Lists are needed for the registers.
static __forceinline tagCALLGRAPHNODE *NodeOf(tagSYMBOL *symbol)
{
    tagCALLGRAPHNODE *node = symbol->node;
    __assume(symbol != 0);
    return node;
}

static __forceinline int *Lists()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return &state->field_6a8;
}

// @ 0x101de750 forced conv ?CgAddNode@@YIPAUtagCALLGRAPHNODE@@PAUtagSYMBOL@@H@Z dead=1; conv ?newcomdat@@YIPAUtagSYMBOL@@PAD0KHHPAU1@H@Z dead=5,6; frame align pad; corder _made$1 < _size$1; reg s599 ecx; reg _own$1 eax; reg t1129 cl; reg t1130 ecx
tagSYMBOL *OtlMakeOutlineEntry(tagSYMBOL *symbol, char *suffix, int kind, int index)
{
    char *name = symbol->name;
    unsigned size = strlen(name) + strlen(suffix) + 0x10;
    char *made = (char *)_alloca(size);
    char *at;
    if (*name == '?' && (at = strchr(name, '@')) != 0) {
        // A decorated name: the suffix goes behind the function's own name.
        int length = at - name;
        strncpy_s(made, size, name, length);
        sprintf_s(made + length, size - length, "$%s$%d%s", suffix, index, name + length);
    } else
        sprintf_s(made, size, "%s$%s$%d%s", name, suffix, index, "");

    tagSYMBOL *entry = newsym(SSR_FUNCTION, POOL_4);
    entry->field_3b_15 = 1;
    entry->field_34 = 4;
    SSSetKey(entry, newkey());
    entry->name = pstrdup(made, POOL_4);
    entry->field_44 = 0;
    entry->storage = 7;
    entry->field_3b_5 = 3;
    SSMarkIsInstantiate(entry);
    entry->flags = 0;
    entry->number = _InterlockedIncrement(&ExtNumber.value);
    if (kind)
        entry->flags |= 0x2000;
    entry->field_35 = symbol->field_35;
    unsigned bit = symbol->field_3b_20;
    __assume(bit <= 1);
    entry->field_3b_20 = bit;
    if (tls_0.managed) {
        tagCORSIG *sig = (tagCORSIG *)getmem(0, 5);
        sig->data[0] = 1;
        sig->size = 1;
        entry->metadata->corsig = sig;
    }
    entry->flags |= symbol->flags & 0x9fa10220;
    entry->attributes |= symbol->attributes & 0x2014808;
    if (NodeOf(symbol)) {
        CgAddNode(entry, 0);
        if (CGnodes.value && !tls_0.field_dd00) {
            tagCALLGRAPHNODE *to = NodeOf(entry);
            tagCALLGRAPHNODE *from = NodeOf(symbol);
            to->field_8a_7 = from->field_8a_7;
            to->field_8b_0 = from->field_8b_0;
            to->field_89_5 = from->field_89_5;
            to->field_8a_4 = from->field_8a_4;
        }
    }

    entry->outlined = (OutlinedProc *)getmem(4, sizeof(OutlinedProc));
    entry->outlined->field_34 = tls_0.field_1156c;
    entry->outlined->symbol = symbol;
    entry->outlined->SetField18(Lists());
    if (entry->node)
        SSMarkIsBottomUpSafe(entry);
    {
        tagLINERANGE *firstLine = 0;
        tagLINERANGE *lastLine = 0;
        LinCloneLineMap(&firstLine, &lastLine);
        entry->outlined->firstLine = firstLine;
        entry->outlined->lastLine = lastLine;
    }
    entry->outlined->field_24 = tls_0.field_11548;
    entry->outlined->field_28 = tls_0.field_dcac;
    entry->outlined->field_2c = tls_0.field_dcc4;
    entry->outlined->field_38 = tls_0.field_dca0;
    entry->outlined->field_3c = tls_0.field_dca4;
    OutlinedProc *proc = entry->outlined;
    proc->registers = RegCreateRegTable();
    entry->outlined->options = (OutlineOptions *)getmem(0, sizeof(OutlineOptions));
    SaveOptions(entry->outlined->options);
    entry->outlined->options->field_1c = 0;

    if (!symbol->outlined) {
        symbol->outlined = (OutlinedProc *)getmem(4, sizeof(OutlinedProc));
        symbol->outlined->field_40 = tls_0.field_dd34 != 0;
        symbol->outlined->optLevel = tls_0.optLevel != 0;
        symbol->outlined->firstLine = tls_0.firstLine;
        symbol->outlined->lastLine = tls_0.lastLine;
        symbol->outlined->field_2c = tls_0.field_dcc4;
        symbol->outlined->field_24 = tls_0.field_11548;
        symbol->outlined->field_28 = tls_0.field_dcac;
        symbol->outlined->SetField18(Lists());
        symbol->outlined->field_38 = tls_0.field_dca0;
        symbol->outlined->field_3c = tls_0.field_dca4;
        symbol->outlined->registers = tls_0.registers;
        symbol->outlined->field_10 = tls_0.field_dbd8;
        symbol->outlined->field_14 = tls_0.field_dbdc;
        symbol->outlined->options = (OutlineOptions *)getmem(0, sizeof(OutlineOptions));
        SaveOptions(symbol->outlined->options);
    }

    tagSYMBOL *own = symbol->segment;
    if (!(symbol->flags & 0x20))
        entry->segment = own;
    else {
        // The function is in a COMDAT, so the outlined one gets its own.
        tagSEGMENT *segment = (tagSEGMENT *)own;
        tagSYMBOL *comdat = MakeCodeComdat(entry->name, segment->comdatType, segment->associate, segment->field_62);
        comdat->alignment = Seg_align.value;
        putsym(&Symtab0, comdat, PUTSYM_DEFAULT);
        entry->segment = comdat;
    }
    return entry;
}
