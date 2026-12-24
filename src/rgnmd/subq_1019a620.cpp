// Emits the .xdata initialiser records for the SEH handlers of a function's regions.
struct tagSYMBOL;
struct tagFUNCLOC;
class Tuple;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> UseOldHandlers;

class MTDependencyGraph {
public:
    char field_0[0x396];
    unsigned char flags;
};
extern __declspec(thread) MTDependencyGraph *tls_850;
extern __declspec(thread) int tls_123f4;

#pragma pack(push, 1)
struct initil {
    int field_0;            // 0x00
    initil *next;           // 0x04
    int kind;               // 0x08
    unsigned short size;    // 0x0c
    __int64 value;          // 0x0e
    char field_16[4];       // 0x16
    int count;              // 0x1a
};
#pragma pack(pop)

enum INIT_TYPE { INIT_0 = 0, INIT_1 = 1, handlerReference = 0x12 };

initil *__fastcall new_init(INIT_TYPE);
initil **__fastcall InitCreateSymbolicSubrec(initil **, tagSYMBOL *, long, char, INIT_TYPE);
initil **__fastcall UWEmitLocBeforeFL(initil **, tagFUNCLOC *);
initil **__fastcall UWEmitLocAfterFL(initil **, tagFUNCLOC *);
initil **__fastcall UWEmitLocBeforeTuple(initil **, Tuple *);
tagSYMBOL *__fastcall libentry(const char *, int, unsigned long);

struct tagFUNCLOC {
    char field_0[0x48];
    tagSYMBOL **field_48;   // 0x48
};

struct RegionData {
    char field_0[8];
    Tuple *field_8;         // 0x08
    char field_c[0x20];
    tagFUNCLOC *field_2c;   // 0x2c
    char field_30[0x18];
    tagSYMBOL **field_48;   // 0x48
};

struct tagREGION {
    int field_0, kind, field_8;
    void *children;
    tagREGION *parent;
    char field_14[0x10];
    int handlerKind;        // 0x24
    RegionData *field_28;   // 0x28
    tagFUNCLOC *location;   // 0x2c
    char field_30[0x28];
};

struct Boundary {
    tagFUNCLOC *first;      // 0x00
    tagFUNCLOC *last;       // 0x04
    tagREGION *region;      // 0x08
    Boundary *next;         // 0x0c
};

struct tagFUNC {
    char field_0[8];
    void *graph;
    char field_c[0x28];
    Boundary *boundaries;   // 0x34
    char field_38[0x30];
    int field_68;           // 0x68
};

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

// @ 0x1019a620 forced 0,1,2,3,5,15,6,8,9,11,12,14,16,13/4,7,10; frame align pad; reg k1 edx; reg t353 edx; reg t354 edx
void __fastcall RgnMdEmitSehXdata(tagFUNC *func, int a2, initil ***out, int a4)
{
    initil **where = *out;
    if (UseOldHandlers.value || !(tls_850->flags & 1) || !func->field_68 || tls_123f4) {
        tagSYMBOL *handler = libentry("__C_specific_handler", 0, 0);
        where = InitCreateSymbolicSubrec(where, handler, 0, 4, handlerReference);
    }
    APPEND_INT(where, a2);
    for (Boundary *b = func->boundaries; b; b = b->next) {
        tagREGION *region = b->region;
        where = UWEmitLocBeforeFL(where, b->first);
        where = UWEmitLocAfterFL(where, b->last);
        if (region->handlerKind == 0) {
            tagSYMBOL *handler = *region->field_28->field_48;
            where = InitCreateSymbolicSubrec(where, handler, 0, 4, handlerReference);
            APPEND_INT(where, 0);
        } else {
            tagFUNCLOC *location = region->location;
            RegionData *data = region->field_28;
            if (location) {
                where = InitCreateSymbolicSubrec(where, *location->field_48, 0, 4, handlerReference);
            } else {
                APPEND_INT(where, 1);
            }
            if (data->field_2c)
                where = UWEmitLocBeforeFL(where, data->field_2c);
            else
                where = UWEmitLocBeforeTuple(where, data->field_8);
        }
    }
    *out = where;
}
