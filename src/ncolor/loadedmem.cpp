// A register candidate that is only a copy of one variable: when all its definitions load that variable or are stored to
// it, the loads go away and the uses may read the variable itself.
// build: ltcg

enum { KIND_REG = 1 };
struct tagSYM;
struct tagBLOCK;
enum tagMEMPOOL { DefaultPool = 0 };

class TupleType {
public:
    unsigned bits;
    static bool EquivType(const TupleType &, const TupleType &);
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[0x10];
    tagSYM *sym;
    char field_28[8];
    Tuple *src, *dst;
    static int CmpLeafs(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
};

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind, flags;
    char field_a[2];
    tagSYM *home;
    char field_10[0x28];
    int candidate, field_3c, field_40;
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    Tuple *insertAt, *definition;
    tagBLOCK *from, *to;
    unsigned position;
    int field_18;
    unsigned flags;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    char field_8[0xc];
    tagNCOLTUPNUMLIST *defs, *uses, *positions;
    char field_20[0x10];
    Tuple *loadSrc;
    tagNCOLLOAD *loads;
    char field_38[8];
    unsigned start, end, field_48, flags;
};
struct ThreadBlock {
    char field_0[0xf650];
    tagBLOCK **blocks;
    Tuple **tuples;
};
__declspec(thread) ThreadBlock tls_0;
extern const TupleType g_103fa314, g_103fa318, g_103fa31c;
int NColAttemptToReuseParamHome(tagNCOLLIFETIME *);
unsigned char MscAvoidGlobalRefetching(Tuple *);
int NColMemOprModifiedInLife(Tuple *, tagNCOLLIFETIME *, tagSYM *);
void NColRemoveFromTupList(tagNCOLTUPNUMLIST **, unsigned);
void NColTupRemove(Tuple *, unsigned, int);
char *getmem(unsigned, unsigned);

// The base type and the size, read in place: with a profile the member functions of the class would be called.
static __forceinline unsigned BaseTypeOf(const TupleType &type)
{
    return (type.bits >> 12) & 0x1f;
}

static __forceinline unsigned short SizeOf(const TupleType &type)
{
    return (unsigned short)type.bits & 0xfff;
}

// Tests that stand in several places. They are macros because the profile has numbers of its own for each place.
#define IS_MEMORY(op) ((op)->kind == 2 || (op)->kind == 6)
#define IS_MEMORY_6_FIRST(op) ((op)->kind == 6 || (op)->kind == 2)
// A copy from memory to a register.
#define IS_LOAD(t) (MscIsTupCopy(t, 0) && (t)->dst->kind == KIND_REG && IS_MEMORY((t)->src))
// A vector of at most 16 bytes.
#define IS_VECTOR_TYPE(type)                                                                                          \
    (TupleType::EquivType(type, g_103fa314) || TupleType::EquivType(type, g_103fa318) ||                              \
     TupleType::EquivType(type, g_103fa31c) ||                                                                        \
     (BaseTypeOf(type) == 12 && SizeOf(type) <= 16) ||                                                                \
     (BaseTypeOf(type) == 13 && SizeOf(type) <= 16) ||                                                                \
     (BaseTypeOf(type) == 14 && SizeOf(type) <= 16))
// The same with the base type tested in place.
#define IS_VECTOR_BITS(type)                                                                                          \
    (TupleType::EquivType(type, g_103fa314) || TupleType::EquivType(type, g_103fa318) ||                              \
     TupleType::EquivType(type, g_103fa31c) ||                                                                        \
     (((type).bits & 0x1f000) == 0xc000 && SizeOf(type) <= 16) ||                                                     \
     (((type).bits & 0x1f000) == 0xd000 && SizeOf(type) <= 16) ||                                                     \
     (((type).bits & 0x1f000) == 0xe000 && SizeOf(type) <= 16))

// The thread's block through a pointer: stores through other pointers may change it, so its fields are read again.
static __forceinline ThreadBlock *State()
{
    return &tls_0;
}

// The link sees that the copy test ignores its second argument.
__declspec(noinline) int MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!IS_VECTOR_TYPE(t->src->type) || !IS_VECTOR_TYPE(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return SizeOf(t->type) < 16;
    default:
        return 0;
    }
}

// @ 0x10066cc0 forced 0,1,2,3,4,5,6,7,12,13,15,16,17,18,19,20,21,22,8,9,10,11,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,14,65,66,67,68,69,70,71,72,73,77,78,74,79,80,75,76,86,87,88,81,84,85,82,83,101,102,89,90,91,92,93,94,99,100,95,96,97,98; speed off; shrinkwrap off; recalc k1399 on; prio _memoryIsVector$1 first; cse L27#4 off; cse L27#8 off; cse L27#2 off; cse L27#6 off; reg _memoryIsVector$1 ebx; reg _store$1#1 ebx; reg _first$1#1 ecx; cse L19#11 off; prio t955 first; reg t965 ecx; reg t953 ecx; prio t949 last; reg _def$1#2 ecx; counts entry=157784000 fill L2#1=149000/157635000 L2#2=108578000/49057000 L8#1=1/108578000 L8#2=1/108578000 L8#3=108278000/300000 L12#1=16423000/91855000 L19#1=19615000/25297000 L19#2=8097000/17200000 L19#3=5305000/11895000 L19#6=9835000/1511000 L12#3=57412000/34443000 L12#5=84000/63366000 L24#1=1/73201000 L24#2=11011000/62190000 L27#1=1/11011000 L27#2=1/11011000 L27#3=1/11011000 L27#4=10879000/132000 L27#5=132000/1 L27#6=10879000/100 L27#7=99/1 L27#8=10879000/100 L27#9=99/1 L28#1=1/11011000 L28#2=1/11011000 L28#3=1/11011000 L28#4=10879000/132000 L28#5=132000/1 L28#6=10879000/100 L28#7=99/1 L28#8=10879000/100 L28#9=99/1 L29#1=11011000/1 L12#4=28405000/6038000 L35#1=11010000/1000 L38#1=5628000/5382000 L38#2=3593000/1789000 L38#3=1672000/117000 L38#4=1/117000 L38#5=117000/1 L38#6=429000/4836000 @267=1 @268=10581000 L41#1=790000/11746000 L41#2=1/11746000 L41#5=1/6534000 L41#6=328000/6206000 L46#1=230000/6330000 L47#1=5617000/713000 L54#1=32000/5585000 L54#2=5533000/52000 L54#3=28000/24000 L54#4=38000/5519000 L54#5=1/5519000 L54#6=5519000/1 @265=9770000 @266=1955000 L58#1=8350000/1849000 @355=1 @356=8350000 L71#1=344000/8926000 L71#2=1/8926000 L71#5=1/4974000 L71#6=154000/4820000 L72#1=4566000/254000 L77#1=294000/4526000 L79#1=4805000/15000 @353=8350000 @354=920000
void NColCheckCanUseLoadedMemOpr(tagNCOLLIFETIME *life)
{
    if (!life->uses || NColAttemptToReuseParamHome(life))
        return;

    tagSYM *sym = life->sym;
    Tuple *first = tls_0.tuples[life->defs->position];
    Tuple *dst = first->dst;
    if (!dst || dst->kind != KIND_REG || dst->sym != sym)
        return;

    Tuple *memory;
    if (MscIsTupCopy(first, 0) && dst->kind == KIND_REG && IS_MEMORY_6_FIRST(first->src) && !dst->next) {
        memory = first->src;
    } else {
        Tuple *store = first->next;
        while (store->opcode == 0x577)
            store = store->next;
        if (!(MscIsTupCopy(store, 0) && store->src->kind == KIND_REG && IS_MEMORY_6_FIRST(store->dst)) ||
            store->src->kind != KIND_REG || store->src->sym != sym)
            return;
        memory = store->dst;
    }
    const TupleType &type = memory->type;
    if ((((unsigned short)dst->type.bits ^ (unsigned short)type.bits) & 0xfff) || memory->kind != 2)
        return;
    const TupleType &memoryType = memory->sym->type;
    int memoryIsVector = IS_VECTOR_BITS(memoryType);
    int isVector = IS_VECTOR_TYPE(sym->type);
    if (memoryIsVector != isVector)
        return;
    if (memory == first->src && MscAvoidGlobalRefetching(memory))
        return;

    tagSYM *home = memory->sym->home;
    if (home->candidate)
        return;
    if (home->field_40 != 1 || (home->kind != 5 && home->kind != 4 &&
        home->kind != 6 && home->kind != 3) || (home->flags & 2)) {
        for (tagNCOLTUPNUMLIST *p = life->defs; p; p = p->next) {
            Tuple *def = tls_0.tuples[p->position];
            if (IS_LOAD(def) && !def->dst->next && !Tuple::CmpLeafs(def->src, memory))
                continue;
            Tuple *store = def;
            do
                store = store->next;
            while (store->opcode == 0x577);
            if (!MscIsTupCopy(store, 0))
                return;
            // The original reads the kind into a register of its own here. A second use of the variable does that; the
            // hint is true, all operand kinds are below 32.
            unsigned char kind = store->src->kind;
            __assume(kind < 32);
            if (kind != KIND_REG || !IS_MEMORY(store->dst) || Tuple::CmpLeafs(store->dst, memory) ||
                store->src->kind != KIND_REG || store->src->sym != sym)
                return;
        }
    }
    if (NColMemOprModifiedInLife(memory, life, life->sym))
        return;

    Tuple *saved = Tuple::Copy(memory, DefaultPool);
    life->loadSrc = saved;
    home->field_40 = 2;

    // Detach the loads, retaining the other definitions and recording each removed position.
    tagNCOLTUPNUMLIST *prev = 0;
    for (tagNCOLTUPNUMLIST *p = life->defs; p; ) {
        tagNCOLTUPNUMLIST *next = p->next;
        unsigned pos = p->position;
        Tuple *def = tls_0.tuples[pos];
        if (IS_LOAD(def) && !def->dst->next && !Tuple::CmpLeafs(def->src, saved)) {
            if (prev)
                prev->next = next;
            else
                life->defs = next;
            NColRemoveFromTupList(&life->positions, pos);
            if (life->start == pos)
                life->start = life->positions->position;
            if (life->end == pos) {
                tagNCOLTUPNUMLIST *tail = life->positions;
                while (tail->next)
                    tail = tail->next;
                life->end = tail->position;
            }
            NColTupRemove(def, pos, 0);
            tagNCOLLOAD *load = (tagNCOLLOAD *)getmem(8, sizeof(tagNCOLLOAD));
            load->position = pos;
            load->from = State()->blocks[pos];
            load->to = State()->blocks[pos];
            load->next = life->loads;
            life->loads = load;
            life->flags |= 8;
        } else {
            prev = p;
        }
        p = next;
    }
}
