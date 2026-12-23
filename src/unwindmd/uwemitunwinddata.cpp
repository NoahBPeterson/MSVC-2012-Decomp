// Makes the initialiser of a region's unwind data: a reference to its symbol, the header and the codes.
class Tuple;
struct tagSYMBOL;
struct tagFUNCLOC {
    Tuple *tuple;
    int field_4;
    int field_8;
    int segment;
    int field_10;
};
struct tagSEGDSCR {
    tagSYMBOL **primary;
    tagSYMBOL *symbol;
    tagFUNCLOC *base;
};
struct tagWRAPRGN;
struct tagWRAPLST {
    tagWRAPLST *next;
    tagWRAPRGN *region;
};
struct tagUWLIST {
    int slots;
    unsigned char offset;
    unsigned char operation : 4;
    unsigned char info : 4;
    unsigned short operand[2];
    unsigned short field_a;
    tagUWLIST *next;
};
struct tagWRAPRGN {
    tagSYMBOL *sym;
    tagSYMBOL *unwindSym;
    tagSEGDSCR *segment;            // 0x08
    int id;
    tagWRAPRGN *parent;             // 0x10
    tagWRAPLST *children;
    tagSYMBOL *field_18;
    tagFUNCLOC *start;              // 0x1c
    tagFUNCLOC *end;                // 0x20
    long saved;
    long mask;                      // 0x28
    unsigned char version : 3;      // 0x2c
    unsigned char handlerFlags : 5;
    unsigned char prologSize;
    unsigned char slots;
    unsigned char frameRegister : 4;
    unsigned char frameOffset : 4;
    int field_30;
    tagUWLIST *codes;               // 0x34
    unsigned short *flatCodes;
    Tuple *early[4];                // 0x3c, instructions whose codes come first
    unsigned char earlyCount;
    char field_4d[3];
    int handlerSize;                // 0x50
    int hasFinally;
    unsigned char flags;            // 0x58
};
struct tagFUNC {
    tagSYMBOL *sym;
    char field_4[0x28];
    struct tagFRAME *frame;         // 0x2c
    char field_30[0x1c];
    int field_4c;
    char field_50[0xc];
    unsigned char flags;            // 0x5c
    char field_5d[0xb];
    struct tagCOOKIE *cookie;       // 0x68
    char field_6c[8];
    struct tagSYM *frameRegister;   // 0x74
    int field_78;
    tagSYM *baseRegister;           // 0x7c
    char field_80[0x2c];
    long savedRegs;                 // 0xac
    char field_b0[0xc];
    tagWRAPLST *regions;            // 0xbc
    char field_c0[0x28];
    unsigned field_e8;
};
struct tagSYMTAB { int field_0; };
class ValidateNoWorkerWrite;
template <class V, class Policy> class AccessControlled { public: V value; };
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};
extern AccessControlled<int, ValidateNoWorkerWrite> UseOldHandlers;
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;
    int field_8;
    tagSYMBOL *segment;             // 0x0c
    char field_10[0x18];
    int field_28;
    char field_2c[0x2a];
    tagSYMBOL *field_56;
};
#pragma pack(pop)
struct tagMOD {
    char field_0[0x396];
    unsigned char field_396;
};
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) int tls_123f4;
enum INIT_TYPE { INIT_0 = 0, INIT_1 = 1, INIT_12 = 0x12 };
#pragma pack(push, 1)
struct initil {
    int field_0;
    initil *next;                   // 0x04
    int kind;
    unsigned short size;            // 0x0c
    __int64 value;                  // 0x0e
    char field_16[4];
    int count;                      // 0x1a
};
#pragma pack(pop)
initil *new_init(INIT_TYPE);
// Appends a four-byte integer to a list of initialisers.
#define APPEND_INT(where, number) \
    { \
        *where = new_init(INIT_1); \
        (*where)->count = 1; \
        (*where)->size = 4; \
        (*where)->kind = 2; \
        (*where)->value = number; \
        where = &(*where)->next; \
    }
static __forceinline bool HasCookieCheck(tagWRAPRGN *region, tagWRAPRGN *parent)
{
    return !parent && !UseOldHandlers.value && (tls_850->field_396 & 1) &&
           (*(tagFUNC **)region->segment)->cookie && !tls_123f4;
}
// @ 0x10115850 forced 0,1,2,3,6,7,8,9,10,11,12,13,16,4,5,14,15
void UWEmitUnwindData(tagWRAPRGN *region, tagWRAPRGN *parent, initil **data, initil ***end)
{
    unsigned char handlerFlags = 0;
    initil *init = new_init(INIT_0);
    *(int *)((char *)init + 0x10) = region->unwindSym->field_28;
    if (HasCookieCheck(region, parent)) {
        handlerFlags = region->handlerFlags;
        region->handlerFlags |= 3;
    }
    initil **where = &init->next;
    APPEND_INT(where, *(unsigned *)((char *)region + 0x2c));
    for (int i = 0; i < (region->slots + 1) / 2; i++)
        APPEND_INT(where, ((unsigned *)region->flatCodes)[i]);
    *end = where;
    *data = init;
    if (HasCookieCheck(region, parent)) {
        unsigned char &bits = *((unsigned char *)region + 0x2c);
        bits = (unsigned char)((bits & 7) | (unsigned char)(handlerFlags << 3));
}
}
