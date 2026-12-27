// build: ltcg /Ob1
// Appends the initializer records for a constant operand and gives the link where the next one goes.
#include "context.h"
struct tagMOD;
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    union { tagBLOCK *block; unsigned leafFlags; };
    union { int line; unsigned short lineOffset; };
    union { tagSYM *sym; unsigned char size; };
    union {
        struct {
            union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
            union { int field_2c; tagSYM *indirect; };
        };
        unsigned __int64 value;
    };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};

static __forceinline tagMOD *CurrentModule()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->module;
}
enum INIT_TYPE { INIT_0, INIT_1, INIT_2 };
#pragma pack(push, 1)
struct initil {
    INIT_TYPE type;
    initil *next;
    union { int kind; unsigned long key; };
    unsigned short size;
    union { unsigned __int64 value; double real; char *bytes; };
    int field_16;
    int count;
};
struct tagSYMBOL {
    char field_0[8];
    tagMOD *mod;
    char field_c[0x14];
    unsigned flags;
    int field_24;
    unsigned long key;
    char field_2c[0xb];
    initil *init;
};
#pragma pack(pop)
extern "C" void *__cdecl memset(void *, int, unsigned);
initil *new_init(INIT_TYPE);
initil **InitCreateSymbolicSubrec(initil **, tagSYMBOL *, long, char, INIT_TYPE);
int iltype(TupleType);
char *getmem(unsigned pool, unsigned size);
tagSYMBOL *symlook(unsigned long, tagMOD *);
template<class T> class InterlockedCounter {
public:
    operator T() const { return value; }
    volatile T value;
};
extern InterlockedCounter<unsigned long> L2Key;
struct s_realt {
    double value;
    short precision;
};
extern "C" int __cdecl _FMcheck(double *, short, int);
extern "C" int __cdecl _FMrt_r4(const s_realt *src, float *out)
{
    double value = src->value;
    *out = (float)(volatile double &)value;
    return _FMcheck(&value, 4, 1);
}
static __forceinline int _FMrt_r8(const s_realt *src, double *out)
{
    double value = src->value;
    *out = (volatile double &)value;
    return 0;
}
// @ 0x100f2430 forced 0,1,3,7,8,11,24,2,23,9,10,4,5,6/12,13,14,15,16,17,18,19,20,21,22; frame align pad
initil **MscDoInitIl(initil **link, tagSYM *, Tuple *value, int size, int count)
{
    if (!(size * count))
        return link;
    unsigned char kind = value->kind;
    if (kind == 7) {
        *link = new_init(INIT_1);
        (*link)->count = count;
        (*link)->size = size;
        (*link)->kind = iltype(value->type);
        (*link)->value = value->value;
        link = &(*link)->next;
    } else if (kind == 8) {
        if ((unsigned short)(value->type.bits & 0xfff) == 4) {
            *link = new_init(INIT_1);
            (*link)->count = count;
            (*link)->size = size;
            (*link)->kind = iltype(value->type);
            _FMrt_r4((const s_realt *)&value->sym, (float *)&(*link)->value);
            link = &(*link)->next;
        } else {
            *link = new_init(INIT_1);
            (*link)->count = count;
            (*link)->size = size;
            (*link)->kind = iltype(value->type);
            initil *record = *link;
            _FMrt_r8((const s_realt *)&value->sym, &record->real);
            link = &record->next;
        }
    } else if (kind == 4) {
        link = InitCreateSymbolicSubrec(link, (tagSYMBOL *)value->sym, 0, size, INIT_2);
    } else if (kind == 3) {
        link = InitCreateSymbolicSubrec(link, (tagSYMBOL *)value->sym->owner->field_4, value->sym->field_28, size, INIT_2);
    } else {
        tagSYMBOL *sym = (tagSYMBOL *)value->sym->field_4;
        if (sym->flags & 0x480) {
            for (initil *from = sym->init->next; from; from = from->next) {
                *link = new_init(from->type);
                **link = *from;
                tagMOD *mod = sym->mod;
                if (CurrentModule() != mod && ((*link)->type == 2 || (*link)->type == 0x14) &&
                    (*link)->key < L2Key)
                    (*link)->key = symlook((*link)->key, sym->mod)->key;
                (*link)->next = 0;
                link = &(*link)->next;
            }
        } else {
            *link = new_init(INIT_1);
            (*link)->count = count;
            (*link)->size = size;
            (*link)->bytes = getmem(5, size);
            memset((*link)->bytes, 0, size);
            (*link)->kind = 6;
            link = &(*link)->next;
        }
    }
    return link;
}
