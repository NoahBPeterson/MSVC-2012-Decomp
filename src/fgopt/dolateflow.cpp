// The late flow optimizations of a function (fgopt.obj): rounds over its flow graph until one changes nothing.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class Tuple;
struct tagDAGNODE;

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};
struct tagFUNC {
    int field_0[2];
    tagFLOWGRAPH *graph;            // 0x08
};
class Tuple {
public:
    void *field_0;
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char field_e[0x2e];
    Tuple *condSetterList;          // 0x3c: of a conditional branch
    static Tuple *FindPrevLabelOrInstr(Tuple *);
};
// The dependences between the instructions of a piece of code that may be merged with another.
struct tagFGDAGGRAPH {
    int field_0[2];
    tagDAGNODE *head;               // 0x08
    tagDAGNODE *tail;               // 0x0c
    char field_10[0x30];
};
struct ThreadBlock {
    char field_0[0xdc60];
    int exitGotosChanged;           // 0xdc60
    int field_dc64;
    int field_dc68;
    char field_dc6c[0x4788];
    int field_123f4;                // 0x123f4
};
extern __declspec(thread) ThreadBlock tls_0;

enum FG_MERGE_ENUM { FG_MERGE_NONE = 0, FG_MERGE_EPILOG = 1, FG_MERGE_ALL = 2 };
enum { KIND_BRANCH = 0x11, FLAG_UNMAPPED = 8 /* the name is a guess */, OP_GOTO = 0x547, MAX_ROUNDS = 16 };

int FgDoLateFlowOptsOnce(tagFUNC *, FG_MERGE_ENUM, tagFGDAGGRAPH *, tagFGDAGGRAPH *, int *);
void SchmdInitialize(tagFUNC *);
unsigned long MapOpcode(unsigned long);
int FgFixInvertedBranches(Tuple *);

static __forceinline bool IsMachineJump(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}
// A plain jump: no condition, and an opcode that only transfers control.
static __forceinline bool IsJump(Tuple *t)
{
    if (t->condSetterList)
        return false;
    unsigned op = t->opcode;
    return op != 0x54d && (op <= 0x5bb || IsMachineJump(op));
}

// Runs the late flow optimizations until they change nothing (or MAX_ROUNDS is passed). When they turned gotos to the
// function's exit into plain ones, maps their opcodes to the machine's and looks again at the branches before them.
// The inner scope ends the life of `init`, whose address the callee takes: `end` has its stack slot in the original.
// @ 0x100b3550 forced 0,2,3,4,5,6,32,1/7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31; frame align on; conv ?SchmdInitialize@@YIXPAUtagFUNC@@@Z dead=0; prio _merge$1 13; prio _end$1 last; reg _end$1#1 eax
void FgDoLateFlowOpts(tagFUNC *func, FG_MERGE_ENUM merge)
{
    {
        tagFGDAGGRAPH ga, gb;
        int rounds = 0;
        int init = 1;
        tls_0.exitGotosChanged = 0;
        tls_0.field_dc68 = 0;
        tls_0.field_dc64 = 0;
        if (merge != FG_MERGE_NONE)
            SchmdInitialize(func);
        while (FgDoLateFlowOptsOnce(func, merge, &ga, &gb, &init)) {
            if (++rounds > MAX_ROUNDS)
                break;
        }
    }
    if (tls_0.exitGotosChanged) {
        Tuple *end = func->graph->last->last;
        Tuple *next;
        for (Tuple *t = func->graph->first->first->next; t != end; t = next) {
            next = t->next;
            if (t->kind == KIND_BRANCH && IsJump(t)) {
                unsigned char flags = t->flags;
                if ((flags & FLAG_UNMAPPED) && t->opcode == OP_GOTO) {
                    t->opcode = MapOpcode(tls_0.field_123f4 ? OP_GOTO : 0x103);
                    t->flags = flags & ~FLAG_UNMAPPED;
                    Tuple *prev = Tuple::FindPrevLabelOrInstr(t);
                    if (!(prev->kind == KIND_BRANCH && !IsJump(prev) && !(prev->flags & FLAG_UNMAPPED)))
                        continue;
                    FgFixInvertedBranches(prev);
                }
            }
            // A guess: it emits nothing, but keeps this place apart from the loop's end, which decides the register of
            // `next` there.
            _ReadWriteBarrier();
        }
    }
}
