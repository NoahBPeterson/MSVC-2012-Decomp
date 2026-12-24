// build: ltcg /O1 /Ob1
// Give the scheduler room at both ends of the function. SchmdRestoreProEpi
// uses the saved neighbours, or the list of up to ten displaced tuples.
#include "tuple.h"
#include "accessors.h"

// Reads through these accessors are not merged with one another, so each test
// loads its operand's kind, symbol and register again, as the original does.
CHECKED_READ(proAnchor)
CHECKED_READ(regs)
CHECKED_READ(prev)
CHECKED_READ(kind)
CHECKED_READ(next)
CHECKED_READ(symbol)
CHECKED_READ(reg)

struct tagSYM {
    unsigned field_0;
    tagSYMBOL *symbol;
    char pad_8[0x64 - 8];
};
struct FuncNode {
    char pad_0[0x1c];
    Tuple *first, *last;
};
struct FuncLists { FuncNode *head, *tail; };
struct tagFUNC {
    char pad_0[8];
    FuncLists *lists;
    char pad_c[0x50];
    unsigned char flags_5c;
    char pad_5d[0xb];
    tagSYMBOL *field_68;
    char pad_6c[8];
    tagSYM *field_74;
    unsigned field_78;
    tagSYM *field_7c;
    char pad_80[0x68];
    unsigned flags;
};
struct Scheduler {
    char pad_0[0xdccc];
    tagFUNC *current;
    char pad_dcd0[0x1073c - 0xdcd0];
    int skip;
    char pad_10740[0x113f4 - 0x10740];
    tagSYM *regs; // the table of physical registers
    char pad_113f8[0x11c54 - 0x113f8];
    Tuple *proAnchor, *epiAnchor;
    Tuple *saved[20];
    int count;
};
__declspec(thread) Scheduler tls_0;

// The three list operations stand in this file because the scan relies on the
// registers they leave alone.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}
__declspec(noinline) void Tuple::InsertAfter(Tuple *where, Tuple *t)
{
    t->next = where->next;
    where->next = t;
    t->prev = where;
    t->next->prev = t;
}
__declspec(noinline) void Tuple::InsertBefore(Tuple *where, Tuple *t)
{
    t->prev = where->prev;
    where->prev = t;
    t->next = where;
    t->prev->next = t;
}

static __forceinline Scheduler *State()
{
    Scheduler *state = &tls_0;
    __assume(state != 0);
    return state;
}

// The descriptor of a physical register.
static __forceinline tagSYM *Reg(unsigned id)
{
    return &Read_regs(State())[id];
}

#define IS_REG(op, id) (Read_kind(op) == KIND_REG && Read_reg(op) == Reg(id))
#define IS_FRAME_SYMBOL(op, func) ((op)->kind == 2 && Read_symbol((op)->sym) && (op)->sym->symbol == (func)->field_68)

// @ 0x10192790 forced 0,1,2,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,3,21,41,42,43,44,45,46,47,57,58,59,60,61,62,83,63,64,65,48,49,50,51,52,53,54,55,56,72,73,77,78,79,80,86,84,66,67,68,69,70,71,76,74,75,82~,81/85~; speed off; counts entry=10000000 fill v@1=2:17190,3:8595,4:2511459,6:17190,7:8595,8:2673045,9:8595,10:17190,11:8595,12:381618,13:238941,14:17190,16:17190,17:34380,18:3171555,19:34380 v@2=1:8595,2:3128580,3:5157000,4:2669607,5:2578500,6:434907,8:17190,9:1719000,10:182214,11:1719000,12:17190,13:1823859 L2#1=20000/9980000 L2#2=9960040/19960 L5#1=9960040/9960040 L22#1=279109/194531 L22#2=188187/6344 L22#6=389/194103 L22#7=194103/0 L26#1=422858/50743 L9#1=9960040/10676096 L48#1=9959474/283169 L53#1=9940120/19920 L59#1=9960040/9960040 @179=19920 @180=9940120 L62#2=9894121/22999596 L66#1=8358/4170638 L66#2=513268/3705595 @177=45999 @178=22953597 L84#1=32299/9907821 L38#1=7449/3717068 L38#2=7434/3709634 L26#2=101/50642 L14#1=52381/6120524 L48#2=566/282603 L22#3=13/6331 L22#4=13/6318 L22#5=13/6305 L79#1=32190/181069 L79#2=156927/24142 L79#8=106765/82592 L79#9=74534/8058 L79#11=165/82411 L79#12=82247/164 L79#14=140937/48322 L79#15=97/48225 L79#3=48/24094 L79#4=48/24046 L79#5=48/23998 L79#6=48/23950 L79#7=23902/48 L79#10=16/8042 L79#13=82/82 L22#8=0/0
void SchmdAdjustProEpi(tagFUNC *func)
{
    if (tls_0.skip == 1 || (tls_0.current->flags_5c & 1))
        return;
    Tuple *anchor = func->lists->head->first;
    while (anchor->kind != 0x17)
        anchor = anchor->next;
    int adjusted = 0;
    Tuple *pro;
    for (pro = anchor->next; pro->opcode != 0x595; pro = pro->next) {
        switch ((unsigned)pro->opcode) {
        default:
            break;
        case 0x7e:
            if (!adjusted)
                anchor = pro;
            break;
        case 0xa:
        case 0x114:
        case 0x13b:
            if ((IS_REG(pro->dst, 6) && ((func->flags & 0x4000000) ||
                    func->field_74 == Reg(6) || func->field_7c == Reg(6))) ||
                (IS_REG(pro->dst, 14) && func->field_74 == Reg(14))) {
                anchor = pro;
                break;
            }
            if (!IS_FRAME_SYMBOL(pro->dst, func))
                break;
            // fall through
        case 0x1fd:
        case 0x1fe:
            anchor = pro;
            break;
        case 0x7f: // an arm of its own: it does not share the frame test's exit
        case 0x81:
            anchor = pro;
            break;
        case 0x29e:
            if (IS_REG(pro->dst, 5)) {
                adjusted = 1;
                anchor = pro;
            }
            break;
        }
    }
    tls_0.proAnchor = Read_prev(pro);
    Tuple *p = Read_proAnchor(State());
    tls_0.count = 0;
    while (p != anchor && State()->count < 10) {
        tls_0.saved[State()->count] = p;
        p = p->prev;
        ++tls_0.count;
    }
    if (State()->count == 10)
        anchor = p;
    Tuple::Unlink(pro);
    Tuple::InsertAfter(anchor, pro);

    anchor = func->lists->tail->last;
    while (anchor->kind != 0x18)
        anchor = anchor->prev;
    Tuple *epi;
    for (epi = anchor->prev; epi && epi->opcode != 0x597; epi = epi->prev) {
        switch ((unsigned)epi->opcode) {
        case 3:
        case 0x114:
            if (IS_REG(epi->dst, 5))
                anchor = epi;
            break;
        case 0x80:
        case 0x115:
        case 0x1d4:
            anchor = epi;
            break;
        case 0x13b:
            if ((IS_REG(epi->dst, 5) && IS_REG(epi->src, 12) &&
                    Read_next(epi->src) && IS_REG(Read_next(epi->src), 5)) ||
                (IS_REG(epi->src, 6) && func->field_7c == Reg(6)) ||
                (IS_REG(epi->src, 14) && func->field_7c == Reg(14)) ||
                IS_FRAME_SYMBOL(epi->src, func))
                anchor = epi;
            break;
        }
    }
    if (epi) {
        tls_0.epiAnchor = epi->next;
        Tuple::Unlink(epi);
        Tuple::InsertBefore(anchor, epi);
    } else {
        tls_0.epiAnchor = 0;
    }
}
