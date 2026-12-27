#include "context.h"
#pragma once
struct tagSYMBOL;
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
struct tagMOD {
    tagMOD *next;
    unsigned id;
    char field_8[16];
    tagSYMLIST *emitHead, *emitTail, *dynamicInit, *initlist;
};
struct InitRef {
    char field_0[8];
    unsigned long key;
};
struct initil {
    unsigned field_0;
    InitRef *ref;
    char field_8[16];
    unsigned char flags;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;
    char *name;
    tagMOD *module;
    tagSYMBOL *segment;
    char field_10[16];
    unsigned flags;
    unsigned field_24;
    unsigned long key;
    char field_2c[8];
    unsigned char kind, field_35, flags_36;
    initil *initializer;
    unsigned flags_3b;
    char field_3f[12];
    volatile unsigned char field_4b;
    unsigned char field_4c;
    char field_4d[15];
    unsigned char flags_5c, field_5d;
    union {
        struct { tagSYMBOL *base; volatile unsigned char field_62; };
        struct { unsigned char field_5e; tagSYMBOL *associated; };
    };
    unsigned char field_63;
    unsigned emissionId;
    char field_68[24];
    tagSYMBOL *nextEntry;
    char field_84[9];
    unsigned char flags_8d;

    tagSYMBOL *segmentBase() const
    {
        // The original reads the trailing byte of the packed reference even
        // though only the pointer is used. Volatile keeps both byte loads.
        (void)field_62;
        return base;
    }
};
#pragma pack(pop)
struct tagFUNC;
struct tagWRAPRGN;
struct RegionList {
    RegionList *next;
    tagWRAPRGN *region;
};
struct Handler {
    unsigned field_0;
    int kind;
    char field_8[0x40];
    tagFUNC *func;
};
struct HandlerList {
    Handler *handler;
    HandlerList *next;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0x2c];
    HandlerList *handlers;
    char field_34[0x88];
    RegionList *regions;
};
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern AccessControlled<int, ValidateNoWorkerWrite> BGIEnabled, Ltcg;
extern AccessControlled<void (__fastcall *)(), ValidateNoWorkerWrite> obj_startcode, obj_stopcode;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> pob_outputsymbol;
char *getmem(unsigned, unsigned);
long datalloc(tagSYMBOL *);

class SymbolEmission {
    static void EmitAllSegments();
    static void EmitSymbolList(tagSYMLIST *);
    static tagSYMLIST *ProcessModuleLists();
    static tagSYMLIST *AllocInitSymbols(tagSYMLIST *);
    static int MoveInitSymToBSS(tagSYMBOL *);
    static void MarkInitializersForEmission();
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void EmitSymbols();
    static void AppendToModuleEmitList(tagSYMBOL *, tagMOD *);
    static void AssociateInitSymbol(tagSYMBOL *);
    static tagSYMBOL *FindInitializerSymbol(tagSYMBOL *, int);
    static void CreateEHTables(tagFUNC *);
};
