// Computes how deep the evaluation stack of a managed function gets.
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
    union { tagSYM *sym; struct { unsigned char size; unsigned char field_25; }; tagSYMBOL *global; };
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
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *last;
};
struct BlockRange {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    int field_0;
    int field_4;
    BlockRange *blocks;
    char field_c[0xbc];
    unsigned maxStack;
    char field_cc[0x18];
    unsigned flags;
};
int WvmGetMaxStackLevel(Tuple *, int, int);
// @ 0x100efd90 forced 0,1,2,3,14,21,15,20,16,17,22,4,10,5,6,9,11,12,13,7,8/18,19; conv ?WvmGetMaxStackLevel@@YIHPAVTuple@@HH@Z dead=1; frame align on
void WvmCalculateStackLevels(tagFUNC *func)
{
    for (Tuple *t = func->blocks->first->first; t; t = t->next)
        t->size = 0;
    func->maxStack = WvmGetMaxStackLevel(func->blocks->first->first, 0, 0);
    if (func->flags & 0x4a00000) {
        for (Tuple *t = func->blocks->first->first; t; t = t->next) {
            switch (t->opcode) {
            case 0x571:
            case 0x57e: {
                unsigned depth = (unsigned short)WvmGetMaxStackLevel(t->next, 0, 1);
                if (depth > func->maxStack)
                    func->maxStack = depth;
                break;
            }
            }
        }
        if ((func->flags & 0x800000) && func->maxStack < 4)
            func->maxStack = 4;
    }
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if (!t->size && ((t->flags & 1) || t->kind == 0x1a)) {
            unsigned depth = (unsigned short)WvmGetMaxStackLevel(t, 0, 0);
            if (depth > func->maxStack)
                func->maxStack = depth;
        }
    }
}
