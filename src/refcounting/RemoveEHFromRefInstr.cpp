// build: ltcg
// refcounting.obj: RefCounting::RemoveEHFromRefInstr, with Tuple::Remove's body in the file (it never reads its second
// argument, so the whole-program link leaves edx alone at the call).

struct tagFUNC;
struct tagGRAPH;
struct tagEDGE;

struct EdgeNode { EdgeNode *next; int field_4, field_8; void *target; };
struct EdgeHolder { char field_0[0xc]; EdgeNode *edges; };
struct KeyOwner { char field_0[0x28]; void *key; };
struct TypeInfo { char field_0[0x37]; unsigned char field_37[4]; };  // field_37 holds an unaligned KeyOwner *
struct Operand { char field_0[0x24]; TypeInfo *type; };

class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char field_e[10];
    Tuple *prev;
    char field_1c[12];
    EdgeHolder *field_28;
    char field_2c[4];
    Operand *src;
    char field_34[8];
    Tuple *field_3c;
    static void __fastcall Remove(Tuple *, int);
    static void __fastcall Free(Tuple *);
};
struct tagFUNC { char field_0[8]; tagGRAPH *graph; };
void __fastcall GrDeleteEdge(tagGRAPH *, EdgeNode *);

class RefCounting {
    static void RemoveEHFromRefInstr(tagFUNC *, Tuple *);
};

__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int)
{
    Tuple *prev = t->prev;
    prev->next = t->next;
    Tuple *next = t->next;
    next->prev = prev;
    Tuple::Free(t);
}

// @ 0x1008d5e0 open 95% regalloc: the 0x510 skip loop hoists the constant into eax; the original compares the immediate each time, and the profile un-rotates the loops (tests at the loop top)
void RefCounting::RemoveEHFromRefInstr(tagFUNC *func, Tuple *instr)
{
    for (Tuple *cur = instr->next; ; cur = cur->next) {
        if (cur->opcode == 0x510)
            continue;
        for (Tuple *eh = instr->field_3c; eh; eh = eh->next) {
            if (eh->opcode != 0x54e && eh->opcode != 0x54d)
                continue;
            Tuple *victim = cur;
            if (cur->kind == 0x19) {
                // The member at 0x37 is not pointer-aligned, so it is read through a cast.
                KeyOwner *owner = *(KeyOwner **)eh->src->type->field_37;
                void *key = owner->key;
                for (EdgeNode *e = cur->field_28->edges; e; e = e->next) {
                    if (e->target == key) {
                        GrDeleteEdge(func->graph, e);
                        break;
                    }
                }
                victim = cur->next;
            }
            cur = victim->next;
            Tuple::Remove(victim, 0);
        }
        return;
    }
}
