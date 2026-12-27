// Sorts the unsafe locals, and fills them with a pattern on entry and checks it on exit.
#include "context.h"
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
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
struct tagBLOCK;
struct tagFUNCBODY { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC { char field_0[8]; tagFUNCBODY *body; };
struct SYMBOLNODE { SYMBOLNODE *next; tagSYMBOL *symbol; };
struct _tag_NSYMLIST {
    unsigned count;
    SYMBOLNODE *first;
    SYMBOLNODE *last;
    int field_c;
    void Clear() { count = 0; first = 0; last = 0; field_c = 0; }
};
tagSYM *SSGetBESym(tagSYMBOL *symbol);
void InsertSymbol(_tag_NSYMLIST *list, tagSYMBOL *symbol);
void InsertSymbolTail(_tag_NSYMLIST *list, tagSYMBOL *symbol);
_tag_NSYMLIST *CloneList(_tag_NSYMLIST *list);
_tag_NSYMLIST *ReverseList(_tag_NSYMLIST *list);
void MergeLists(_tag_NSYMLIST *list, _tag_NSYMLIST *other);
void CreateGuardSymbols(tagFUNC *func, _tag_NSYMLIST *list);
long TotalBytesForUnsafeLocals(_tag_NSYMLIST *list);
void ColorOnEntry(tagFUNC *func, _tag_NSYMLIST *big, _tag_NSYMLIST *small, _tag_NSYMLIST *params);
int MscCheckNoReturnBlock(tagBLOCK *block);
void UncolorOnExit(tagFUNC *func, _tag_NSYMLIST *list, _tag_NSYMLIST *params, unsigned __int64 total, unsigned __int64 size, int flag);
void UncolorAllocaOnExit(tagFUNC *func, Tuple *a, Tuple *b, int flag);
// @ 0x101c6680 forced conv ?UncolorOnExit@@YIXPAUtagFUNC@@PAU_tag_NSYMLIST@@1_K2H@Z dead=2; frame align on
void ColorUnsafeLocals(tagFUNC *func, unsigned __int64 size, Tuple *a, Tuple *b, int flag)
{
    _tag_NSYMLIST big, small, params;
    big.Clear();
    small.Clear();
    params.Clear();
    for (SYMBOLNODE *node = (*(_tag_NSYMLIST *)tlsContext.unsafeLocals).first; node; node = node->next) {
        tagSYM *sym = SSGetBESym(node->symbol);
        if (!sym)
            continue;
        if (sym->kind == 5)
            InsertSymbol(&params, node->symbol);
        else {
            sym->field_a |= 4;
            if ((unsigned)sym->field_24 > 0x1c0)
                InsertSymbol(&big, node->symbol);
            else if (1 << (node->symbol->field_40 >> 4) > 0x10)
                InsertSymbol(&small, node->symbol);
            else
                InsertSymbolTail(&small, node->symbol);
        }
    }
    (*(_tag_NSYMLIST *)tlsContext.unsafeLocals) = *CloneList(&big);
    MergeLists(&(*(_tag_NSYMLIST *)tlsContext.unsafeLocals), ReverseList(&small));
    if ((*(_tag_NSYMLIST *)tlsContext.unsafeLocals).count > 0 || size > 0) {
        tlsContext.hasGuards = 1;
        CreateGuardSymbols(func, &(*(_tag_NSYMLIST *)tlsContext.unsafeLocals));
    }
    unsigned __int64 total = TotalBytesForUnsafeLocals(&(*(_tag_NSYMLIST *)tlsContext.unsafeLocals));
    ColorOnEntry(func, &big, &small, &params);
    if (tlsContext.optimizing && !FWvmSafe.value && MscCheckNoReturnBlock(func->body->last))
        return;
    UncolorOnExit(func, &(*(_tag_NSYMLIST *)tlsContext.unsafeLocals), 0, total, size, flag);
    UncolorAllocaOnExit(func, a, b, flag);
}
