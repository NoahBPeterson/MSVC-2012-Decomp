// Merges the label right before a jump into the jump's own target.
struct tagREGION;
struct tagPROBEINFO { int field_0; int type; };
struct tagARC;
class Tuple;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;                   // 0x37
    char field_3b[4];
    int refs;                       // 0x3f
    int field_43;
    unsigned short nonBranch : 1;   // 0x47
    unsigned short field_47_1 : 1;
    unsigned short aligned : 1;
    unsigned short field_47_3 : 13;
};
#pragma pack(pop)
struct tagBLOCK {
    int field_0;
    int number;
    tagARC *preds;                  // 0x08
    char field_c[0x10];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};
struct FlowGraph { tagBLOCK *head; tagBLOCK *tail; };
struct tagFUNC { int field_0[2]; FlowGraph *graph; };
class Tuple {
public:
    void *field_0;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    Tuple *user;                    // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    tagBLOCK *block;                // 0x1c
    int line;
    tagSYMBOL *sym;                 // 0x24
    union { tagPROBEINFO *probe; tagBLOCK *start; };    // 0x28
    tagSYMBOL *labelSym;            // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;
    int field_3c;
    static int HasBranchLabel(Tuple *);
    void __thiscall set_region(tagREGION *);
    static void MoveBefore(Tuple *, Tuple *);
};
// Whether the branch keeps its condition with it: a compare-and-branch, or one that is more than a jump.
static __forceinline bool IsCompound(Tuple *t)
{
    if (t->field_3c)
        return true;
    return t->opcode == 0x54d || ((unsigned)t->opcode > 0x5bb && (unsigned)t->opcode < 0x71d
        && t->opcode != 0x627 && t->opcode != 0x63f && t->opcode != 0x6ae && t->opcode != 0x6af);
}
unsigned FgRemoveDeadCodeAfterBranchOrReturn(tagFUNC *, Tuple *);
int FgCantCoalesceLabel(Tuple *);
void FgCoalesceLabel(Tuple *, Tuple *);
// @ 0x101c2440 exact
void FgOptimizeLabelBranch(tagFUNC *func)
{
    for (Tuple *t = func->graph->tail->last; t; t = t->prev) {
        if (t->kind == 0x11 && !IsCompound(t) && !(t->flags & 8)) {
            FgRemoveDeadCodeAfterBranchOrReturn(func, t);
            if (!(t->flags & 8) && Tuple::HasBranchLabel(t)) {
                Tuple *prev = t->prev;
                if (prev->kind == 0x1a) {
                    Tuple *target = t->src;
                    if (target->sym->label != prev) {
                        if (FgCantCoalesceLabel(prev)) {
                            Tuple *label = target->sym->label;
                            __assume(label != 0);  // invented: keeps the name, and with it the register of target->sym
                            Tuple::MoveBefore(label, prev);
                            FgCoalesceLabel(t->src->sym->label, prev);
                        } else
                            FgCoalesceLabel(prev, target->sym->label);
                    }
                }
            }
        }
    }
}
