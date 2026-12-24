// Inserting one prefetch into a loop (lur.obj).
struct tagSYM;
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
    union { int field_2c; tagSYM *indirect; tagBLOCK *home; };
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
struct tagLOOP;
struct tagEDGE;
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    tagEDGE *preds;
    char field_c[0x10];
    Tuple *first;
    Tuple *last;
    char field_24[0xac];
    __int64 count;          // 0xd0: how often the profile saw it run
};
struct tagEDGE {
    int field_0;
    int field_4;
    tagBLOCK *block;
};
struct tagTUPLIST;
struct tagLOOPINFO {
    int field_0;
    char field_4[0x40];
    Tuple *primary;         // 0x44
    Tuple *variable;        // 0x48
    char field_4c[0x10];
    tagTUPLIST *modified;   // 0x5c
};
struct tagSEC;
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *child;
    int field_8;
    int field_c;
    tagBLOCK *entry;        // 0x10
    tagBLOCK *head;         // 0x14
    tagBLOCK *tail;         // 0x18
    char field_1c[0x24];
    tagLOOPINFO *info;      // 0x40
    tagSEC *secondary;      // 0x44
    int field_48;
    unsigned char flags;    // 0x4c
};
static __forceinline bool IsKind(unsigned char kind, int wanted)
{
    unsigned char copy = kind;
    __assume(copy <= 0x7f);
    return copy == wanted;
}
extern const unsigned long g_10001a40[];    // RegAttrib

struct PhaseState {
    char field_0[0x35c];
    unsigned short mode;                            // +0x35c
};
extern __declspec(thread) PhaseState *tls_850;
extern __declspec(thread) int tls_1073c;            // 2: a profile is in use

int LurIsInstrInLoop(tagLOOP *loop, Tuple *t);
int LurFindTuple(Tuple *t, Tuple **list, int count);
Tuple *LurInsertIndirPrefetch(tagLOOP *loop, Tuple *load, int, int);

static __forceinline int IsRegOrSym(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsMemory(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned short CurrentMode()
{
    unsigned short mode = tls_850->mode;
    __assume(mode < 0x100);
    return mode;
}
static __forceinline bool IsIntrinsic(Tuple *t, unsigned short number)
{
    return t->kind == 0x12 && number == t->intrinNum;
}
static __forceinline bool RunsAtLeast(tagBLOCK *block, __int64 times) { return block->count >= times; }

// Collects the instructions of the loop that the address of `t` is computed from, breadth first, and prefetches for
// the loads among them. Gives up at an instruction of another kind than the four in the switch, and when there are more
// than 16. The link knows that LurInsertIndirPrefetch reads neither of its last two arguments: what the original passes
// there is not visible.
// @ 0x1008a0f0 forced 0,36/1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35; conv ?LurInsertIndirPrefetch@@YIPAVTuple@@PAUtagLOOP@@PAV1@HH@Z dead=2,3; frame align pad; reg before ecx; cse L9#4 off; cse L9#5 off
void LurInsertOnePrefetch(Tuple *t, tagLOOP *loop, int distance)
{
    Tuple *list[16];
    list[0] = t;
    if (CurrentMode() != 1 || !distance)
        return;
    int count = 1;
    for (int i = 0; i < count; i++) {
        for (Tuple *leaf = list[i]->src; leaf; leaf = leaf->next) {
            if (!IsRegOrSym(leaf) && !IsMemory(leaf))
                continue;
            if (leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1 && (g_10001a40[leaf->reg->number] & 4))
                continue;
            Tuple *link = leaf->prev;               // the definition that reaches the leaf
            if (!link)
                continue;
            int kind = link->field_14 & 3;
            if (IsKind((unsigned char)kind, 1))
                continue;
            Tuple *def = link->prev;
            if (!def->dst)
                break;
            if (!LurIsInstrInLoop(loop, def) || LurFindTuple(def, list, count))
                continue;
            switch (def->opcode) {
            case 0x510:
            case 0x512:
            case 0x529:
                break;
            case 0x52c:
                if (!IsKind(def->src->next->kind, 7))
                    return;
                break;
            default:
                return;
            }
            if (count >= sizeof(list) / sizeof(list[0]))
                return;
            list[count++] = def;
        }
    }
    for (int i = 0; i < count; i++) {
        Tuple *load = list[i];
        if (load->opcode != 0x512)
            continue;
        Tuple *before = load->prev;
        if (IsIntrinsic(before, 0x20b))
            continue;                               // it has its prefetch
        if (tls_1073c == 2 && !RunsAtLeast(load->home, loop->head->count / 8))
            continue;
        LurInsertIndirPrefetch(loop, load, 0, 0);
    }
}
