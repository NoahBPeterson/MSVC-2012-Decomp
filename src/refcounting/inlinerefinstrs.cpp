// Inlines the tuples of every reference instruction and drops the instructions' source trees, then rebuilds the flow graph when asked.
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
    Tuple *inlineList;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *InlineTupList(Tuple *);
    unsigned char get_isRefPtr();
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *end;
};
struct FlowGraph {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;
};
struct tagSYMLINK {
    int field_0;
    int field_4;
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    unsigned char field_9, field_a, field_b;
    tagSYMLINK *owner;
    int field_10;
    int lifetime;
    Tuple *def;
    char field_1c[0x15];
    unsigned char flags_31;
};
struct BottomUpInformation {
};
struct tagFUNCINFO {
    char field_0[0x50];
    BottomUpInformation bottomUp;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned char flags;
    char field_21[0x13];
    unsigned char storage;
    char field_35[6];
    unsigned bits;
    char field_3f[0x11];
    unsigned callconv : 7;
    unsigned field_50 : 25;
    char field_54[4];
    tagFUNCINFO *info;
};
#pragma pack(pop)
class RefCounting {
    static void RemoveEHFromRefInstr(tagFUNC *, Tuple *);
public:
    static void InlineRefInstrs(tagFUNC *, bool);
};
class RefCountingOpt : public RefCounting {
};
extern __declspec(thread) bool tls_108f0;
void FgBuildFlowGraph(tagFUNC *, int);
void FgDFOReorderLoopRecogEx(tagFUNC *, int, int);
void MscRemoveAcyclicScopeEntryKills(tagFUNC *);
void SduRemoveTree(Tuple *);
// @ 0x1008d4e0 forced 0,22,1,2,3,4,5,6,18,19,20,21,7,8,9,10,11,12,14,15,16,17,13; reg t273 ecx; conv ?FgBuildFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1
void RefCounting::InlineRefInstrs(tagFUNC *func, bool rebuild)
{
    if (!tls_108f0)
        return;
    Tuple *end = func->graph->last->end;
    Tuple *next;
    for (Tuple *t = func->graph->first->first->next; t != end; t = next) {
        next = t->next;
        int op = t->opcode;
        if (op == 0x521 || op == 0x520 || op == 0x522 || op == 0x523) {
            for (Tuple *x = t->inlineList; x; x = x->next)
                x->flags &= ~2;
            RemoveEHFromRefInstr(func, t);
            next = t->next;
            for (Tuple *s = t->src; s; s = s->next)
                if ((1 << s->kind & 6) && s->sym->def)
                    SduRemoveTree(s->sym->def);
            if (t->inlineList)
                Tuple::InlineTupList(t);
        }
    }
    tls_108f0 = false;
    if (rebuild) {
        FgBuildFlowGraph(func, 0);
        FgDFOReorderLoopRecogEx(func, 0, 0);
        MscRemoveAcyclicScopeEntryKills(func);
    }
}
