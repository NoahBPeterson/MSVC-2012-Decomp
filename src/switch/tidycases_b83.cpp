// build: ltcg
// Dropping cases of a switch that need no test of their own: they go where the default goes, or continue the range of
// the case before them.
struct tagSYM {
    int field_0;
    int field_4;
};

class Tuple {
public:
    void *vtable;              // 0x00
    Tuple *next;               // 0x04
    unsigned opcode;           // 0x08
    unsigned char kind;        // 0x0c
    unsigned char flags;       // 0x0d
    unsigned char field_e;     // 0x0e
    unsigned char condition;   // 0x0f
    int field_10;              // 0x10
    int field_14;              // 0x14
    Tuple *prev;               // 0x18
    int field_1c;              // 0x1c
    int field_20;              // 0x20
    Tuple *label;              // 0x24
    union {                    // 0x28
        __int64 value;
        struct { tagSYM *sym; Tuple *field_2c; };
    };
    Tuple *src;                // 0x30
    Tuple *dst;                // 0x34
    int field_38;              // 0x38
    Tuple *field_3c;           // 0x3c

    static Tuple *FindNextInstr(Tuple *t);
    static void Remove(Tuple *t, int how);
};

// A case node of a switch's case list: the values low to high go to the label t.
struct casenode_st {
    casenode_st *next;         // 0x00
    casenode_st *prev;         // 0x04
    __int64 low;               // 0x08
    __int64 high;              // 0x10
    Tuple *t;                  // 0x18
};

struct ThreadState {
    char field_0[0xdcf4];
    int managed;               // 0xdcf4
    char field_dcf8[0x1073c - 0xdcf8];
    int profileMode;           // 0x1073c
};
__declspec(thread) ThreadState tls_0;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

void PogoSwCombineCase(casenode_st *a, casenode_st *b, int mode);
void Free(Tuple *t);

// The link knows these two callees: the first leaves ecx and edx alone, the second (a stand-in) does not read `how`.
__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & 1)
            break;
    return t;
}
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->next->prev = t->prev;
    Free(t);
}

static __forceinline bool IsBranchOpcode(unsigned op)
{
    if (op == 0x54d)
        return false;
    if (op <= 0x5bb)
        return true;
    if (op >= 0x71d)
        return true;
    if (op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
        return true;
    return false;
}

static __forceinline Tuple *LabelOf(Tuple *t) { __assume(t != 0); return t->label; }

// A branch without a condition of its own: 0x11 with nothing in field_3c.
#define IS_PLAIN_BRANCH(t) ((t) && (t)->kind == 0x11 && !(t)->field_3c && IsBranchOpcode((t)->opcode))

// Whether one of the operands of an assumption is the constant 0: this case cannot happen.
static __forceinline bool IsAssumeZero(Tuple *assume)
{
    for (Tuple *c = assume->field_3c; c; c = c->next)
        if (c->opcode == 0x58e && c->src->kind == 7 && c->src->value == 0)
            return true;
    return false;
}

// @ 0x10165660 forced 0,1,2,3,56,4,5,6,7,8,9,10,11,12,13,14,15,51,16,17,18,19,20,21,22,23,24,25,26,27,69,36,37,38,39,44,28,29,30,31,32,33,34,35,52,53/57,45,46,47,48,54,55~,58,59,60,61,62,63,64,65,66,67,68,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,40,41,42,43,49,50~,89; counts entry=212000 fill @5=61000 @6=151000 @9=151000 @10=0 @17=61000 @18=151000 @21=140000 @22=11000 @25=1000 @26=10000 @33=0 @34=10000 @37=212000 @38=1117000 @45=0 @46=1117000 @49=1117000 @50=0 @61=100000 @62=1017000 @65=1000 @66=1016000 @69=0 @70=1117000 @73=1117000 @74=0 @157=10000 @158=1107000 @161=1000 @162=1107000 @165=1082000 @166=25000 @169=1000 @170=24000 @177=1000 @178=24000 @185=0 @186=25000 @189=15000 @190=3000 @197=1000 @198=2000 @201=17000 @202=1000 @209=1000 @210=1311000 @213=212000 @214=1100000 @217=852000 @218=248000 @221=33000 @222=215000 @225=215000 @226=0 @233=1000 @234=885000 @237=1117000 @238=212000; speed off; prio _assume$1 last
long SwTidyCases(casenode_st *node, int flag)
{
    Tuple *t = node->t;
    Tuple *instr = Tuple::FindNextInstr(t);
    if (instr && instr->opcode == 0x54e)
        instr = Tuple::FindNextInstr(instr);
    Tuple *target;
    if (IS_PLAIN_BRANCH(instr))
        target = instr->src->label;
    else
        target = 0;

    long n = -1;
    casenode_st *next;
    do {
        next = node->next;
        ++n;
        if (next) {
            Tuple *ti = Tuple::FindNextInstr(next->t);
            if (ti && ti->kind == 0x14 && ti->opcode == 0x58f && ti->sym->field_4 == 5)
                ti = ti->next;
            if (tls_0.managed && !FWvmSafe.value && ti && ti->opcode == 0x58d) {
                if (IsAssumeZero(ti)) {
                    if (tls_0.profileMode == 2)
                        PogoSwCombineCase(next, node, 2);
                    node->next = next->next;
                    next = node;
                    --n;
                    continue;
                }
                do
                    ti = Tuple::FindNextInstr(ti);
                while (ti && ti->opcode == 0x58d && ti->next);
                if (ti && ti->opcode == 0x54e)
                    ti = Tuple::FindNextInstr(ti);
                if (IS_PLAIN_BRANCH(ti)) {
                    Tuple *assume = ti;
                    while (assume && assume->opcode == 0x58d) {
                        Tuple *dead = assume;
                        assume = Tuple::FindNextInstr(assume);
                        Tuple::Remove(dead, 0);
                    }
                }
            }
            if (next->t == t ||
                (IS_PLAIN_BRANCH(ti) && (LabelOf(ti->src) == t->field_2c || (target && LabelOf(ti->src) == target)))) {
                if (tls_0.profileMode == 2)
                    PogoSwCombineCase(next, node, 1);
                node->next = next->next;
                next = node;
                --n;
                continue;
            }
        }
        if (flag && next && node->t == next->t && node->high == next->low - 1) {
            if (tls_0.profileMode == 2)
                PogoSwCombineCase(next, node, 0);
            node->high = next->high;
            node->next = next->next;
            next = node;
            --n;
            continue;
        }
        if (next)
            next->prev = node;
    } while ((node = next) != 0);
    return n;
}
