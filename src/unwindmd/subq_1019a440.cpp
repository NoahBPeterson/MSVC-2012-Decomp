// Emits the initialiser records of a region's GS handler checks: the handler
// symbol, the handler-specific data and the saved frame/cookie values.

struct tagSYMBOL;
struct tagFUNCLOC;
struct tagUWLIST;
struct tagWRAPLST;
struct tagWRAPRGN;
struct tagFUNC;
struct initil;
enum INIT_TYPE {};

struct tagSEGDSCR {
    tagSYMBOL **primary;
    tagSYMBOL *symbol;
    tagFUNCLOC *base;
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
    unsigned char frameRegister : 4;
    unsigned char frameOffset : 4;
    int field_30;                   // 0x30
    tagUWLIST *codes;               // 0x34
    unsigned short *flatCodes;      // 0x38
    char field_3c[0x18];            // 0x3c
    int field_54;                   // 0x54
    unsigned char flags;            // 0x58
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08
    char field_9[0x17];
    unsigned number;                // 0x20
};

struct tagCOOKIE {
    char field_0[0x18];
    int field_18;                   // 0x18
};

struct tagFRAME {
    char field_0[0x38];
    int field_38;                   // 0x38
};

struct tagFUNC {
    tagSYMBOL *sym;                 // 0x00
    char field_4[0x28];
    tagFRAME *frame;                // 0x2c
    char field_30[0x1c];
    int field_4c;                   // 0x4c
    char field_50[0xc];
    unsigned char flags;            // 0x5c
    char field_5d[0xb];
    tagCOOKIE *cookie;              // 0x68
    char field_6c[8];
    tagSYM *frameRegister;          // 0x74
    int field_78;
    tagSYM *baseRegister;           // 0x7c
    char field_80[0x2c];
    long savedRegs;                 // 0xac
    char field_b0[0xc];
    tagWRAPLST *regions;            // 0xbc
    char field_c0[0x28];
    unsigned field_e8;              // 0xe8
};

extern char g_1001b468[];
extern char g_1001b480[];
extern char g_1001b494[];
// The thread's state pointer lives 8 bytes into the TLS block.
extern __declspec(thread) char tls_8[];

tagSYMBOL *__fastcall libentry(const char *, int, unsigned long);
initil *__fastcall new_init(INIT_TYPE);
initil **__fastcall InitCreateSymbolicSubrec(initil **, tagSYMBOL *, long, char, INIT_TYPE);
void __fastcall RgnMdEmitCppXdata(tagFUNC *, initil ***);
void __fastcall RgnMdEmitSehXdata(tagFUNC *, int, initil ***, int);

#pragma pack(push, 1)
struct initil {
    int field_0;                    // 0x00
    initil *next;                   // 0x04
    int kind;                       // 0x08
    unsigned short size;            // 0x0c
    __int64 value;                  // 0x0e
    char field_16[4];               // 0x16
    int count;                      // 0x1a
};
#pragma pack(pop)

#define APPEND_INT(where, number) \
    { \
        *where = new_init((INIT_TYPE)1); \
        (*where)->count = 1; \
        (*where)->size = 4; \
        (*where)->kind = 2; \
        (*where)->value = number; \
        where = &(*where)->next; \
    }

// Reads the register again each time it is called (volatile: the last compare in
// the original does not reuse the register that the first two loaded).
static __forceinline tagSYM *BaseRegister(tagFUNC *func)
{
    __assume(func != 0);
    return *(tagSYM *volatile *)&func->baseRegister;
}

// @ 0x1019a440 forced 0,2,5,6,11,13,14,3,4,7,8,10,1/9,12; conv ?RgnMdEmitSehXdata@@YIXPAUtagFUNC@@HPAPAPAUinitil@@H@Z dead=3; order 10 13 < 10
void __fastcall UWEmitGSHandlerChecks(tagWRAPRGN *region, initil ***out)
{
    // The two share a stack slot; the address of the first goes to the emitters.
    union {
        initil **list;
        int number;
    };
    initil **where;

    list = *out;
    tagFUNC *func = (tagFUNC *)region->segment->primary;
    unsigned char flags = region->flags;

    if (flags & 2) {
        tagSYMBOL *handler = libentry(g_1001b468, 0, 0);
        list = InitCreateSymbolicSubrec(list, handler, 0, 4, (INIT_TYPE)0x12);
        RgnMdEmitSehXdata(func, region->field_54, &list, 0);
        where = list;
    } else if (flags & 4) {
        tagSYMBOL *handler = libentry(g_1001b480, 0, 0);
        list = InitCreateSymbolicSubrec(list, handler, 0, 4, (INIT_TYPE)0x12);
        RgnMdEmitCppXdata(func, &list);
        where = list;
    } else {
        tagSYMBOL *handler = libentry(g_1001b494, 0, 0);
        where = InitCreateSymbolicSubrec(list, handler, 0, 4, (INIT_TYPE)0x12);
    }

    int value = func->cookie->field_18;
    if (func->baseRegister->number != 5 && func->baseRegister == func->frameRegister) {
        if (func->field_e8 & 0x4000000) {
            char *state = tls_8;
            __assume(state != 0);
            tagSYM *table = *(tagSYM **)(state + 0x113ec);
            if (BaseRegister(func) != (tagSYM *)((char *)table + 0x258))
                value += func->frame->field_38;
        } else {
            value += func->frame->field_38;
        }
    }
    value |= region->handlerFlags & 3;

    if (func->flags & 1) {
        number = value;
        APPEND_INT(where, number | 4);
        APPEND_INT(where, func->frame->field_38 + func->field_4c);
        APPEND_INT(where, func->field_4c);
    } else {
        number = value;
        *where = new_init((INIT_TYPE)1);
        (*where)->count = 1;
        int item = number;              // read before the other fields are set
        (*where)->size = 4;
        (*where)->kind = 2;
        (*where)->value = item;
        where = &(*where)->next;
    }
    *out = where;
}
