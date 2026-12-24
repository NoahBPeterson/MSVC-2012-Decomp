// sehgenw.obj: the pass that gives every tuple its exception-handling state.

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

// What an except tuple's field_3c points at.
struct ExceptData {
    int field_0;               // 0x00
    void *field_4;             // 0x04
    int field_8;               // 0x08
    int field_c;               // 0x0c
    struct TryInfo *tryInfo;   // 0x10
};

struct TryInfo {
    void *next;                // 0x00
    int field_4;               // 0x04
    struct EhInfo *info;       // 0x08
};

struct EhInfo {
    char field_0[0x14];
    int previousState;         // 0x14
};

int __fastcall WvmEhgPropagateEhStateTup(Tuple *t, int state);
unsigned long __fastcall MapOpcode(unsigned long opcode);

// @ 0x10182cd0 forced 0,1,2,3,6,7,8,9,18,19,31,11,12,13,27,4,14,15,20,21,22,23,25,35,36,26,34,28,29,30,5,33,16,24/17,10,32; counts entry=1000 bi@57.0=0:0:0 bi@69.0=0:0:0 fill; speed off; reg q edx; reg p ecx
void __fastcall WvmEhgPropagateEhState(tagFUNC *func)
{
    Tuple *t, *u, *p, *q;
    int changed;
    int state = -1;
    WvmEhgPropagateEhStateTup(func->field_8->blocks->first, state);
    do {
        changed = 0;
        for (t = func->field_8->blocks->first; t; t = t->next) {
            switch (t->opcode) {
            case 0x57a:
                t->opcode = MapOpcode(0x581);
                // fall through
            case 0x581:
                if (state != -2)
                    changed = WvmEhgPropagateEhStateTup(t, ((ExceptData *)t->field_3c)->field_8) || changed;
                break;
            case 0x57d: case 0x57e: case 0x57f:
            case 0x586: case 0x587: case 0x589: case 0x58b: case 0x58c:
                changed = WvmEhgPropagateEhStateTup(t, ((ExceptData *)t->field_3c)->tryInfo->info->previousState) || changed;
                break;
            default:
                if (t->kind == 0x1a) {
                    u = Tuple::FindNextInstr(t);
                    if (!u)
                        continue;
                    while (u->opcode == 0x54d)
                        u = Tuple::FindNextInstr(u);
                    switch (u->opcode) {
                    case 0x57d: case 0x57e: case 0x57f:
                    case 0x581: case 0x586: case 0x587:
                    case 0x589: case 0x58b: case 0x58c:
                        continue;
                    }
                    state = u->field_2c;
                    for (p = t->src; p; p = p->next) {
                        q = (Tuple *)p->field_10;
                        if (q->kind == 0x1d)
                            q = (Tuple *)q->field_1c;
                        if (q->opcode == 0x54d)
                            continue;
                        if (q->field_2c > state)
                            state = q->field_2c;
                    }
                    if (state != -2 && WvmEhgPropagateEhStateTup(t, state))
                        changed = 1;
                }
                break;
            }
        }
    } while (changed);
}
