// @ 0x101abcc0 forced 0,1,2,3,4,27,28,29,5,6,7,9,10,17,24,25,8,11,12,13,14,15,16,26/18,19,20,21,22,23
// misc.obj: whether a tuple can lie in the loop between two statements.

struct tagSYMBOL;
class Tuple;

class BottomUpInformation {
public:
    bool get_ipIsNoThrow();
};

struct SymExt {
    char field_0[0x50];
    BottomUpInformation info;       // 0x50
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned field_20;              // 0x20
    char field_24[0x10];
    unsigned char field_34;         // 0x34
    char field_35[6];
    unsigned field_3b;              // 0x3b
    char field_3f[0x19];
    SymExt *field_58;               // 0x58
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    int type;                       // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    int field_1c;                   // 0x1c
    int field_20;                   // 0x20
    tagSYMBOL *sym;                    // 0x24
    int field_28;                   // 0x28
    tagSYMBOL *indirectSym;            // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static tagSYMBOL *GetCallFeSym(Tuple *t);
};

char *__fastcall getmem(unsigned pool, unsigned size);

struct FuncFlags {
    char field_0[0xe4];
    unsigned flags;                 // 0xe4
};
struct TlsState {
    char field_0[0xdcc4];
    FuncFlags *currentFunc;         // 0xdcc4
};
extern __declspec(thread) TlsState tls_8;

struct SymListNode {
    SymListNode *next;              // 0x00
    tagSYMBOL *sym;                    // 0x04
};

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline bool Contains(SymListNode *node, Tuple *t)
{
    if (node) {
        tagSYMBOL *sym = t->src->sym;
        do {
            if (sym == node->sym)
                return true;
            node = node->next;
        } while (node);
    }
    return false;
}

unsigned char __fastcall MscTupleCouldBeInLoop(Tuple *a, Tuple *b, Tuple *c)
{
    Tuple *t = a;
    do {
        if (t == b)
            return 0;
        if (KindOf(t) == 0x1a) {
            SymListNode *list = 0;
            TlsState *state = &tls_8;
            __assume(state != 0);
            volatile int flag = (state->currentFunc->flags >> 23) & 1;
            for (t = c; t != a; t = t->prev) {
                if (t == b) {
                    if (t != a)
                        return 0;
                    break;
                }
                if (t->kind == 0x1a) {
                    SymListNode *node = (SymListNode *)getmem(8, 8);
                    node->sym = t->indirectSym;
                    node->next = list;
                    list = node;
                }
                unsigned char kind = t->kind;
                if (kind == 0x11 && t->opcode != 0x54e) {
                    if (!Contains(list, t))
                        return 1;
                }
                if (flag && kind == 0xe) {
                    tagSYMBOL *sym = Tuple::GetCallFeSym(t);
                    if (!sym)
                        return 1;
                    if (!(sym->field_20 & 0x800)) {
                        if (sym->field_34 != 4)
                            return 1;
                        if (!(sym->field_3b & 0x8000))
                            return 1;
                        SymExt *ext = sym->field_58;
                        __assume(ext != 0);
                        if (!ext->info.get_ipIsNoThrow())
                            return 1;
                    }
                }
            }
            return 1;
        }
        t = t->next;
    } while (t);
    return 0;
}
