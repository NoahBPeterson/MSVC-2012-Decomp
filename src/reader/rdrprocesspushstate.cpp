// Handles the push-state marker of an inlined call: notes whether the inlinee needs its exception state saved and clears the marker.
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
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
class BottomUpInformation { public: bool get_ipIsNoThrow(); };
struct tagFUNCINFO { char field_0[0x50]; BottomUpInformation bui; };
struct tagFUNC { tagSYMBOL *sym; char field_4[0xe0]; unsigned flags; };
struct InlineInfo { char field_0[8]; unsigned flags; int field_c; unsigned char state; };
#include "accessors.h"
CHECKED_READ(info)
struct ThreadState { char field_0[0xdccc]; tagFUNC *func; };
extern __declspec(thread) ThreadState tls_0;
static __forceinline bool NoThrow(tagSYMBOL *sym)
{
    return (sym->flags & 0x800) || sym->storage == 4 && (sym->bits & 0x8000) && Read_info(sym)->bui.get_ipIsNoThrow();
}
// @ 0x101a2c20 forced 0,1,2,3,25,26,4,5,8,9,10,11,12,14,23,24,15,16,17,18,19~,13,20,21,22/6,7
int RdrProcessPushState(Tuple *t, int *pushed, tagFUNC *func)
{
    if (pushed)
        *pushed = 0;
    if (!(t->flags & 1) || t->opcode != 0x579)
        return 0;
    InlineInfo *info = (InlineInfo *)t->field_3c;
    if (!(info->state & 1))
        return 0;
    if (info->flags & 0x10) {
        if (pushed)
            *pushed = 1;
    } else if (func->flags & 0x20) {
        if (NoThrow(func->sym) && !(func->flags & 0x800000)
            || tls_0.func && NoThrow(tls_0.func->sym) && !(tls_0.func->flags & 0x800000)) {
            if (pushed)
                *pushed = 1;
            ((InlineInfo *)t->field_3c)->flags |= 0x10;
        }
    }
    ((InlineInfo *)t->field_3c)->state &= ~1;
    return 1;
}
