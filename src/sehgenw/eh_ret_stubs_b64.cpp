// Return stubs of managed exception handlers, in sehgenw.obj.
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagCORSIG;
class Tuple;
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x20];
    unsigned field_20;                // 0x20
    char pad_24[0x17];                // 0x24..0x3a
    unsigned field_3b;                // 0x3b
    char pad_3f[0x16];                // 0x3f..0x54
    void *field_55;                   // 0x55
};
#pragma pack(pop)
struct tagTUPLIST {
    tagTUPLIST *next;                 // 0x00
    Tuple *tuple;                     // 0x04
};
struct tagSYM {
    TupleType type;                   // 0x00
    char pad_4[4];                    // 0x04
    unsigned char kind;               // 0x08
    char pad_9[3];                    // 0x09
    unsigned field_c;                 // 0x0c
};
struct tagBLOCK {
    char pad_0[0x20];
    Tuple *last;                      // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;                // 0x00
    char pad_4[4];
    tagFLOWGRAPH *graph;              // 0x08
};
enum tagMEMPOOL { MP_HEAP = 0 };

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    char pad_0[8];
    int opcode;                       // 0x08
    unsigned char kind;               // 0x0c
    unsigned char flags;              // 0x0d
    char pad_e[2];
    TupleType type;                   // 0x10
    char pad_14[0x10];
    tagSYM *sym;                      // 0x24
    char pad_28[8];
    Tuple *src;                       // 0x30

    static Tuple *FindOrMakeAnAdjacentLabel(Tuple *t);
    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static Tuple *FindNextLabelOrInstr(Tuple *t);
    static Tuple *FindNextInstr(Tuple *t);
    static void ReplaceBranchTarget(Tuple *t, Tuple *dest, int);
    static void Remove(Tuple *t, int how);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeUnaryNoDst(unsigned long opcode, TupleType type, Tuple *t,
                                 void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeReturn(unsigned long opcode, TupleType type, Tuple *unused, Tuple *source, Insert insert, Tuple *where);
};
enum { TUPLE_IS_INSTR = 1 };

extern TupleType g_103fa154;
extern const unsigned long SymExtractOpcode[];

tagCORSIG *__fastcall WvmGetNontrivialRetTypeFromSig(tagSYMBOL *);
tagSYMBOL *__fastcall newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *);
tagSYMBOL *__fastcall newlabel();

static __forceinline unsigned short SizeOf(const TupleType &type) { return type.bits & 0xfff; }

// @ 0x101b0ca0 open 92% regalloc: with the dead arguments dropped (Remove dead=1, MakeReturn dead=2), layout 0,6,7,8,10,11,15,16,18,19,20,21,23,24,17/9,12,13,14,22,1,2,3,4,5, reg func=ebx, reg t574=eax and slots prev -4, var -8, t 8, what differs is that the original reloads var before the last use ahead of the loop, so the three register choices for the type argument's address alternate the other way, and one push ebx sits after mov edx, esi
void __fastcall WvmEhCreateRetStubs(tagTUPLIST *list, tagTUPLIST *other, tagFUNC *func)
{
    if (list->tuple->type.bits == g_103fa154.bits) {
        Tuple *label;
        if (other)
            label = Tuple::FindOrMakeAnAdjacentLabel(Tuple::FindPrevLabelOrInstr(other->tuple));
        else {
            label = Tuple::FindOrMakeAnAdjacentLabel(
                Tuple::FindPrevLabelOrInstr(func->graph->last->last));
            Tuple::MakeReturn(
                0x621, g_103fa154, 0, 0, Tuple::InsertAfter, label);
        }
        for (tagTUPLIST *l = list; l; l = l->next) {
            Tuple::ReplaceBranchTarget(Tuple::FindNextInstr(l->tuple), label, 0);
            Tuple::Remove(l->tuple, 0);
        }
        return;
    }

    tagCORSIG *ret = WvmGetNontrivialRetTypeFromSig(func->symbol);
    unsigned short size = SizeOf(list->tuple->type);
    unsigned kind = func->symbol->field_3b & 0x1f;
    tagSYMBOL *name = newname(kind, size, 1, MP_HEAP, 4, 0);
    name->field_55 = ret;
    if (ret)
        name->field_20 |= 0x2000000;
    tagSYM *var = SymMakeUserVar(name);
    Tuple *prev = Tuple::FindPrevLabelOrInstr(func->graph->last->last);
    if (prev->flags & TUPLE_IS_INSTR) {
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple::InsertAfter(prev, label);
        prev = label;
    }
    Tuple::MakeReturn(
        0x621, var->type, 0, 0, Tuple::InsertAfter, prev);
    unsigned delta = var->kind == 5 ? 0xd : 0;
    Tuple::MakeUnaryNoDst(0x5c8 + delta, var->type,
                          Tuple::MakeSym(SymExtractOpcode[var->kind], var->type, var),
                          Tuple::InsertAfter, prev);

    for (tagTUPLIST *l = list; l; l = l->next) {
        Tuple *t = l->tuple;
        Tuple *start = Tuple::FindPrevLabelOrInstr(t);
        Tuple *next = Tuple::FindNextLabelOrInstr(t);
        if (var->kind == 5) {
            if (start->opcode == 0x5d5 && var->field_c == start->src->sym->field_c)
                Tuple::Remove(start, 0);
            else
                Tuple::MakeUnaryNoDst(0x5db, t->type,
                                      Tuple::MakeSym(SymExtractOpcode[var->kind], var->type, var),
                                      Tuple::InsertAfter, start);
        } else {
            if (start->opcode == 0x5c8 && var->field_c == start->src->sym->field_c)
                Tuple::Remove(start, 0);
            else
                Tuple::MakeUnaryNoDst(0x5ce, t->type,
                                      Tuple::MakeSym(SymExtractOpcode[var->kind], var->type, var),
                                      Tuple::InsertAfter, start);
        }
        Tuple::Remove(t, 0);
        if (next->opcode == 0x6ae)
            Tuple::ReplaceBranchTarget(next, prev, 0);
        else
            Tuple::MakeBranch(0x6ae, 0, prev, 0, 0, Tuple::InsertBefore, next);
    }
}
