// @ 0x1011d1c0 forced 0,1,2,3,4,5,6,7,39,40,47,10,11,12,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,33,34,35,36,37,38,42,48,49,50,13,14,31,32,8,9,44,45,46,41,43/51; conv ?RgnMdEmitSehXdata@@YIXPAUtagFUNC@@HPAPAPAUinitil@@H@Z dead=3; conv ??$MscMergeSort@UtagWRAPLST@@@@YIPAUtagWRAPLST@@PAU0@P6IH00@ZPAPAU0@@Z dead=2; frame align on; reg _region$1#2 ebx; speed off; counts entry=1000000 bi@145.0=0:0:0 bi@9.0=0:0:0 L48#1=1/9 L48#2=1/9 L48#3=1/9 L48#4=9/1 L10=9/1 L17=1/9 L19=9/1 L23=9/1 L26=1/9 L34=9/1 L38=1/9 L40=9/1 L64=1/9 L66=9/1 L50=1/0 L52=9/1 L54=9/1 fill
// UWEmitRecursiveUnwindInfo: collects the wrapped regions below a region, sorts them, allocates their unwind
// symbols and emits their unwind and pdata records.
struct tagSYM;
struct tagUWLIST;
struct tagWRAPRGN;
struct tagFUNCLOC;
struct tagFUNC;
struct tagMOD {
    char field_0[0x396];
    unsigned char flags;            // 0x396
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x36];
    unsigned char field_36 : 5;     // 0x36
    unsigned char emit : 1;
};
#pragma pack(pop)

struct tagSEGDSCR {
    tagFUNC *func;
    tagSYMBOL *symbol;
    tagFUNCLOC *base;
};

struct tagWRAPLST {
    tagWRAPLST *next;
    tagWRAPRGN *region;
};

struct tagWRAPRGN {
    tagSYMBOL *sym;                 // 0x00
    tagSYMBOL *unwindSym;           // 0x04
    tagSEGDSCR *segment;            // 0x08
    int id;                         // 0x0c
    tagWRAPRGN *parent;             // 0x10
    tagWRAPLST *children;           // 0x14
    tagSYMBOL *field_18;            // 0x18
    tagFUNCLOC *start;              // 0x1c
    tagFUNCLOC *end;                // 0x20
    long saved;                     // 0x24
    long mask;                      // 0x28
    unsigned char version : 3;      // 0x2c
    unsigned char handlerFlags : 5;
    unsigned char prologSize;       // 0x2d
    unsigned char slots;            // 0x2e
    unsigned char frame;            // 0x2f, register and offset
    int field_30;                   // 0x30
    tagUWLIST *codes;               // 0x34
    unsigned short *flatCodes;      // 0x38
    char field_3c[0x14];            // 0x3c
    int handlerSize;                // 0x50
    int hasFinally;                 // 0x54
    unsigned char flags;            // 0x58
};

struct tagFUNC {
    tagSYMBOL *sym;                 // 0x00
    char field_4[0x64];
    void *cookie;                   // 0x68
};

struct initil {
    char field_0[0x10];
    unsigned long symbol;           // 0x10
};

// The thread state; only the fields this function touches.
struct ThreadState {
    char field_0[0x850];
    tagMOD *mod;                    // 0x850
    char field_854[0x123f4 - 0x854];
    int field_123f4;                // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;

class ValidateNoWorkerWrite;
template <class V, class Policy> class AccessControlled { public: V value; };
extern AccessControlled<int, ValidateNoWorkerWrite> UseOldHandlers;

enum INIT_TYPE { INIT_12 = 0x12 };

char *__fastcall getmem(unsigned pool, unsigned size);
int __fastcall UWSortWrapItems(tagWRAPLST *, tagWRAPLST *);
template <class T> T *__fastcall MscMergeSort(T *list, int (__fastcall *compare)(T *, T *), T **last);
void __fastcall UWFlattenUnwindOps(tagWRAPRGN *);
int __fastcall UWIsSepSeg(tagSEGDSCR *);
void __fastcall UWAllocateUnwindSym(tagFUNC *, tagWRAPRGN *, int, tagWRAPRGN *);
void __fastcall UWEmitUnwindData(tagWRAPRGN *, tagWRAPRGN *, initil **, initil ***);
void __fastcall RgnMdEmitCppXdata(tagFUNC *, initil ***);
void __fastcall RgnMdEmitSehXdata(tagFUNC *, int, initil ***, int);
void __fastcall UWEmitGSHandlerChecks(tagWRAPRGN *, initil ***);
initil **__fastcall UWEmitLocBeforeFL(initil **, tagFUNCLOC *);
initil **__fastcall UWEmitLocAfterFL(initil **, tagFUNCLOC *);
initil **__fastcall InitCreateSymbolicSubrec(initil **, tagSYMBOL *, long, char, INIT_TYPE);
void __fastcall UWEmitPDataRecord(tagWRAPRGN *);
tagSYMBOL *__fastcall symlook(unsigned long, tagMOD *);
initil *__fastcall put_init(initil *, tagSYMBOL *);
int __fastcall to_be_emitted(tagSYMBOL *, int);

// The nearest region at or above this one that is emitted.
static __forceinline tagWRAPRGN *EmittedParent(tagWRAPRGN *region)
{
    while (region && (region->flags & 8))
        region = region->parent;
    return region;
}

void __fastcall UWEmitRecursiveUnwindInfo(tagWRAPRGN *rgn)
{
    unsigned char frame = 0;
    tagWRAPLST *children = rgn->children;
    tagWRAPLST *list = (tagWRAPLST *)getmem(0, sizeof(tagWRAPLST));
    list->next = children;
    getmem(0, sizeof(tagWRAPRGN));
    list->region = rgn;

    tagWRAPLST *tail = list;
    for (tagWRAPLST *p = rgn->children; p; p = p->next) {
        while (tail->next)
            tail = tail->next;
        tail->next = p->region->children;
    }
    list = MscMergeSort(list, UWSortWrapItems, (tagWRAPLST **)0);

    for (tagWRAPLST *p = list; p; p = p->next) {
        tagWRAPRGN *region = p->region;
        if (region->flags & 8)
            continue;
        UWFlattenUnwindOps(region);
        tagWRAPRGN *parent = EmittedParent(region->parent);
        if (!region->parent) {
            if (!UWIsSepSeg(region->segment))
                region->id = 0;
        } else if (parent) {
            region->handlerSize = 3;
            region->handlerFlags = 4;
        } else {
            region->handlerSize = 0;
            region->handlerFlags = 0;
        }
        UWAllocateUnwindSym(region->segment->func, region, region->id, parent);
        if (region->frame)
            frame = region->frame;
    }

    for (tagWRAPLST *p = list; p; p = p->next) {
        tagWRAPRGN *region = p->region;
        if (region->flags & 8)
            continue;
        region->frame = frame;
        tagWRAPRGN *parent = EmittedParent(region->parent);
        initil *init;
        initil **where;
        UWEmitUnwindData(region, parent, &init, &where);
        if (!parent && !UseOldHandlers.value && (tls_0.mod->flags & 1) && region->segment->func->cookie &&
            !tls_0.field_123f4) {
            UWEmitGSHandlerChecks(region, &where);
        } else if (region->flags & 2) {
            RgnMdEmitSehXdata(region->segment->func, region->hasFinally, &where, 0);
        } else if (region->flags & 4) {
            RgnMdEmitCppXdata(region->segment->func, &where);
        } else if (parent) {
            initil **next = UWEmitLocBeforeFL(where, parent->start);
            next = UWEmitLocAfterFL(next, parent->end);
            where = InitCreateSymbolicSubrec(next, parent->unwindSym, 0, 4, INIT_12);
        }
        initil *record = init;
        put_init(record, symlook(record->symbol, tls_0.mod));
        UWEmitPDataRecord(region);
    }

    for (tagWRAPLST *p = list; p; p = p->next) {
        tagWRAPRGN *region = p->region;
        if (region->flags & 8)
            continue;
        to_be_emitted(region->unwindSym, region->unwindSym->emit);
        to_be_emitted(region->sym, region->sym->emit);
    }
}
