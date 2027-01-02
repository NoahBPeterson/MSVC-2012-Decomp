#include "context.h"
#pragma once
#include "fesymbol.h"
#include "func.h"
#include "module.h"
struct tagSYMBOL;
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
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
