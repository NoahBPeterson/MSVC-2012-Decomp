// Moving the conversions of an address calculation out of a loop (lur.obj).
struct SsaRegister {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08: 1 a machine register
    unsigned char field_9[0x20 - 9];
    unsigned number;                // 0x20: its attribute in RegAttrib
};

struct tagSYM {
    unsigned char field_0[0xb];
    unsigned char field_b;          // 0x0b
};

struct tagLOOP {
    unsigned char field_0[8];
    tagLOOP *parent;                // 0x08
};

struct tagBLOCK {
    unsigned char field_0[0xac];
    tagLOOP *loop;                  // 0xac
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d[3];
    unsigned type;                  // 0x10
    unsigned field_14;
    Tuple *udLink;                  // 0x18
    unsigned char field_1c[8];
    tagSYM *sym;                    // 0x24
    SsaRegister *reg;               // 0x28
    tagBLOCK *block;                // 0x2c
    Tuple *src;                     // 0x30
};

extern const unsigned long RegAttrib[];
void LurTryHoistConvert(tagLOOP *loop, Tuple *t);

static __forceinline int IsInLoop(tagLOOP *loop, Tuple *t)
{
    if (t->kind == 0x17)
        return 0;
    for (tagLOOP *l = t->block->loop; l; l = l->parent)
        if (l == loop)
            return 1;
    return 0;
}

// An address, or a symbol whose value is one.
static __forceinline int IsAddress(Tuple *t)
{
    return ((1 << t->kind) & 0x18) || (t->kind == 2 && (t->sym->field_b & 0x20));
}

// A leaf that has a definition: not a machine register that has none.
static __forceinline Tuple *DefinitionOf(Tuple *t)
{
    if (!((1 << t->kind) & 0x66))
        return 0;
    if (t->kind == 1 && t->reg && t->reg->kind == 1 && (RegAttrib[t->reg->number] & 4))
        return 0;
    return t->udLink;
}

// @ 0x1004a010 forced 0,1,2,5,3,7,8,9,10,14,15,18,19,20,21,22,23,24,25,27,28,29,30,6,40,4,11,12,13,37,39,31,35,36,16,17,32,33,38~/26,34; frame align pad
void LurHoistAddr(tagLOOP *loop, Tuple *t, int isIndex)
{
    if (!IsInLoop(loop, t))
        return;
    int firstIsIndex = isIndex;
    int secondIsIndex = isIndex;
    switch (t->opcode) {
    case 0x510:
    case 0x516:
        break;
    case 0x514:
        if ((t->src->type & 0x1f000) == 0x1000 || isIndex)
            LurTryHoistConvert(loop, t);
        return;
    case 0x52c:
        if (IsAddress(t->src->next))
            firstIsIndex = 1;
        // fall through
    case 0x52d:
        if (IsAddress(t->src))
            secondIsIndex = 1;
        break;
    case 0x52e:
        firstIsIndex = 1;
        secondIsIndex = 1;
        break;
    default:
        return;
    }
    Tuple *def = DefinitionOf(t->src);
    if (def)
        LurHoistAddr(loop, def->udLink, firstIsIndex);
    Tuple *second = t->src->next;
    if (second) {
        def = DefinitionOf(second);
        if (def)
            LurHoistAddr(loop, def->udLink, secondIsIndex);
    }
}
