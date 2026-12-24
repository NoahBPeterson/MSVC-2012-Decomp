// Marking the tree of tuples that feed a tuple as visited.

struct tagSYMBOL {
    char field_0[0x10];
    int field_10;
};
struct tagSYM {
    char field_0[8];
    unsigned char storage;                  // +8
    unsigned char flags_9;
    unsigned char flags_a;
    char field_b;
    tagSYMBOL *symbol;                      // +0xc
    char field_10[0x10];
    unsigned regNumber;                     // +0x20, an index into RegAttrib
    char field_24[0x20];
    unsigned char flags_44;                 // +0x44
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                            // +4
    unsigned long opcode;                   // +8
    unsigned char kind;                     // +0xc
    unsigned char flags;
    unsigned char field_e, condition;
    unsigned type;                          // +0x10
    int defNumber;                          // +0x14, two flag bits and an index into the table of values
    Tuple *ud_link;
    unsigned operandFlags;                  // +0x1c
    int field_20;
    union { tagSYM *sym; unsigned char visited; };      // +0x24
    tagSYM *reg;                            // +0x28
    int field_2c;
    Tuple *src;                             // +0x30
    Tuple *dst;                             // +0x34
};

struct tagVALTABLEENTRY {
    int field_0;
    int count;                              // +4
    Tuple *tuple;                           // +8
};
struct tagTUPLIST {
    tagTUPLIST *next;
    Tuple *tuple;
};
struct tagSYMLIST;

extern const unsigned long RegAttrib[];
class ValidateNoWorkerWrite;
template<class T, class Validate> class AccessControlled {
public:
    operator T() const { return value; }
private:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern __declspec(thread) tagVALTABLEENTRY *tls_ed0c;       // by definition number
extern __declspec(thread) tagSYMLIST *tls_ed2c;             // free list nodes

void __fastcall LgoMarkTreeRecurseSrc(Tuple *, Tuple *, tagTUPLIST **);
int __fastcall VtIsUseCountZero(tagVALTABLEENTRY *, unsigned);
int __fastcall LgoCanDeleteTup(Tuple *);
template<class T> T *__fastcall MscListNew(int, T **);


static __forceinline int RegMaskOf(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int MemMaskOf(unsigned char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned char StorageOf(tagSYM *s) { return *(unsigned char volatile *)&s->storage; }
static __forceinline unsigned char KindOf(Tuple *t) { return *(unsigned char volatile *)&t->kind; }
static __forceinline tagSYM *SymOf(Tuple *t) { return *(tagSYM *volatile *)&t->sym; }

// The operands whose values the pass follows: registers and the variables nobody else sees.
static __forceinline bool IsTracked(Tuple *leaf)
{
    __assume(leaf != 0);
    unsigned char kind = leaf->kind;
    if (NoCodeGenPass) {
        if (kind == 1)
            return true;
        if (kind == 2 && (leaf->sym->flags_44 & 4))
            return true;
        return false;
    }
    if (kind == 1)
        return true;
    if (kind == 2 && SymOf(leaf)->symbol->field_10 == 0) {
        tagSYM *sym = SymOf(leaf);
        if ((StorageOf(sym) == 3 || StorageOf(sym) == 4 || StorageOf(sym) == 5 || StorageOf(sym) == 6)
                && (!(sym->flags_9 & 2) || !(sym->flags_a & 0x80)))
            return true;
    }
    return false;
}
static __forceinline unsigned char Visited(Tuple *t) { unsigned char v = t->visited; __assume(t != 0); return v; }

// A register or memory operand, but not one of the registers that RegAttrib sets apart.
static __forceinline bool IsCandidate(Tuple *leaf)
{
    if (!RegMaskOf(leaf->kind) && !MemMaskOf(leaf->kind))
        return false;
    if (leaf->kind == 1 && leaf->reg && leaf->reg->storage == 1 && (RegAttrib[leaf->reg->regNumber] & 4))
        return false;
    return true;
}

static __forceinline bool IsCandidateDef(Tuple *leaf)
{
    if (!RegMaskOf(KindOf(leaf)) && !MemMaskOf(KindOf(leaf)))
        return false;
    if (KindOf(leaf) == 1 && leaf->reg && leaf->reg->storage == 1 && (RegAttrib[leaf->reg->regNumber] & 4))
        return false;
    return true;
}

// @ 0x101a7e70 forced 0,1,38,2,4,5,6,7,8,9,37,39,10,11,12~,24,36,3,13,14,16,17,18,19,20,25,34,35/15,21,22,23,26,27,28,29,30,31,32,33; conv ?LgoMarkTreeRecurseSrc@@YIXPAVTuple@@0PAPAUtagTUPLIST@@@Z dead=0,2; frame align on; cse L6#4 off; cse L6#5 off
void __fastcall LgoMarkTreeVisited(Tuple *t, tagTUPLIST **list)
{
    if (Visited(t))
        return;
    t->visited = 1;
    for (Tuple *src = t->src; src; src = src->next) {
        if (!IsCandidate(src))
            continue;
        if (src->defNumber & 3)
            continue;
        if (!src->ud_link)
            continue;
        LgoMarkTreeRecurseSrc(t, src, list);
        if (!list)
            continue;
        if (MemMaskOf(src->kind))
            continue;
        unsigned index = (unsigned)src->defNumber >> 2;
        if (!VtIsUseCountZero(tls_ed0c, index))
            continue;
        Tuple *def = src->ud_link;
        if ((def->defNumber & 3) != 2)
            continue;
        if (!IsCandidateDef(def))
            continue;
        if (!IsTracked(def))
            continue;
        Tuple *tuple = tls_ed0c[index].tuple;
        if (!LgoCanDeleteTup(tuple))
            continue;
        tagTUPLIST *node = (tagTUPLIST *)MscListNew<tagSYMLIST>(8, &tls_ed2c);
        node->tuple = tuple;
        node->next = *list;
        *list = node;
    }
}
