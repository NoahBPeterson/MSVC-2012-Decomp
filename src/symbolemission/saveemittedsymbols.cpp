// Lists in each segment's data buffer the emitted symbols that the function's entry and labels define.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagMOD;
struct tagFUNC;
struct initil {
    int kind;
    initil *next;
    char field_8[0x10];
    unsigned field_18;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10[4];
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    char field_40[10];
    union {
        tagSYMBOL *alias;           // 0x4a
        struct {
            unsigned short field_4a;
            unsigned char field_4c;
            unsigned char segFlags; // 0x4d
        };
    };
};
#pragma pack(pop)
struct tagSYMNODE { tagSYMNODE *next; tagSYMBOL *sym; };
struct DATABUF { char field_0[0x20]; tagSYMNODE *symbols; };
struct tagBLOCK { tagBLOCK *next; char field_4[0x18]; Tuple *first; };
struct tagFUNC { tagSYMBOL *sym; int field_4; tagBLOCK *entry; };
DATABUF *CoffGetDataBuffer(tagSYMBOL *, int);
void CoffAppendSymbolToDataBuf(DATABUF *, tagSYMBOL *);
char *getmem(unsigned, unsigned);
static __forceinline bool IsKind(unsigned char kind, int wanted)
{
    unsigned char copy = kind;
    __assume(copy <= 0x7f);
    return copy == wanted;
}
static __forceinline unsigned char IsSet(unsigned char flags, unsigned char mask)
{
    unsigned char found = flags & mask;
    if (found)
        found = 1;
    return found;
}
class SymbolEmission {
public:
    static void SaveEmittedSymbols(tagFUNC *func);
};
// @ 0x1011add0 forced 0,24,1,2,23,3,5,7,8,10,11,13,14,15,16,4,6,25,12,9/17,18,19,20,21,22; frame align pad; reg t296 eax
void SymbolEmission::SaveEmittedSymbols(tagFUNC *func)
{
    tagSYMBOL *lastSegment = 0;
    DATABUF *buf = 0;
    for (Tuple *t = func->entry->next->first; t; t = t->next) {
        tagSYMBOL *sym;
        switch (t->kind) {
        case 0x17:
            sym = *(tagSYMBOL **)t->field_28;
            break;
        case 0x1a:
            sym = (tagSYMBOL *)t->field_2c;
            break;
        default:
            continue;
        }
        tagSYMBOL *segment = sym->segment;
        if (lastSegment != segment)
            buf = CoffGetDataBuffer(segment, 0);
        lastSegment = segment;
        if (sym->storage == 3 && sym->alias)
            sym = sym->alias;
        if (IsSet(sym->field_36, 1)) {
            tagSYMNODE *node = (tagSYMNODE *)getmem(4, 8);
            node->sym = sym;
            if (buf->symbols)
                node->next = buf->symbols;
            buf->symbols = node;
        }
        if (IsKind(t->kind, 0x1a))
            for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
                tagSYMBOL *label = (tagSYMBOL *)leaf->field_2c;
                if (label->alias)
                    label = label->alias;
                if (label->field_36 & 1)
                    CoffAppendSymbolToDataBuf(buf, label);
            }
    }
}
