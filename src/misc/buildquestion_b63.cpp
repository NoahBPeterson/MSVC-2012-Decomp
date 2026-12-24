// misc.obj: turns the flow graphs that came from ?: back into QUESTION tuples.

class Tuple;
struct tagFUNC;

struct FuncBlock {
    char field_0[0x1c];
    Tuple *first;              // 0x1c
};

struct FuncData {
    FuncBlock *blocks;         // 0x00
};

struct tagFUNC {
    char field_0[8];
    FuncData *field_8;         // 0x08
};

class Tuple {
public:
    void *vtable;              // 0x00
    Tuple *next;               // 0x04
    int opcode;                // 0x08
    unsigned char kind;        // 0x0c
    unsigned char flags;       // 0x0d
    unsigned char field_e;
    unsigned char condition;
    unsigned field_10;         // 0x10
    int field_14;              // 0x14
    Tuple *prev;               // 0x18
    unsigned field_1c;         // 0x1c
    unsigned short field_20;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;              // 0x2c
    Tuple *src;                // 0x30
    Tuple *dst;                // 0x34
    int field_38;
    int field_3c;              // 0x3c
    static Tuple *__fastcall FindNextInstr(Tuple *t);
};

// The compiler's module state, reached through the thread block at TLS offset 8.
struct ModuleState {
    char field_0[0x398];
    unsigned field_398;        // 0x398
};
extern __declspec(thread) ModuleState *tls_850;
extern __declspec(thread) char tls_8[];

static __forceinline decltype(tls_850) &State_850()
{
    char *state = tls_8;
    __assume(state != 0);
    return *(decltype(tls_850) *)(state + 0x848);
}

Tuple *__fastcall BuildQuestion(tagFUNC *func, Tuple *t, int flag);
int __fastcall MscQuestionToIntrinsic(Tuple *t, int flag, Tuple **out);

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline bool MscHasBlock(Tuple *t)
{
    for (; t; t = t->next) {
        if (!(t->flags & 1) || t->kind != 0xe || !t->dst)
            continue;
        if (KindOf(t->dst) != 0xb)
            return true;
    }
    return false;
}

// The range test in two steps: written as one condition the compiler folds it into a subtraction.
static __forceinline bool MscNotQuestionOpcode(unsigned op)
{
    if (op == 0x54d)
        return false;
    if (op <= 0x5bb)
        return true;
    if (op >= 0x71d)
        return true;
    return op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

// @ 0x1004e330 forced 0,1,2,3,4,11,12,13,14,15,10,17,18,19,5,16/6,8,9,20,22,23,29,24,21,7~,25,26,27,28,30,31,32; counts entry=1000 fill; speed off; reg t ecx
void __fastcall MscBuildQuestion(tagFUNC *func)
{
    int flag = 1;
    if (State_850()->field_398 & 0x1000) {
        if (MscHasBlock(func->field_8->blocks->first))
            flag = 0;
    }
    for (Tuple *t = func->field_8->blocks->first; t; t = t->next) {
        if (t->kind == 0x11) {
            if (t->field_3c) {
                if (t->flags & 8)
                    continue;
                t = BuildQuestion(func, t, flag);
            } else if (!MscNotQuestionOpcode(t->opcode)) {
                if (t->flags & 8)
                    continue;
                t = BuildQuestion(func, t, flag);
            }
        }
        if (t->kind == 0x10)
            MscQuestionToIntrinsic(t, 1, &t);
    }
}
