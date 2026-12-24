// build: ltcg
// Completes the funclets of a function: pads and encodes each one, then turns the EH marker tuples of the function
// and of its funclets into their final form and drops the rest.

// The types are declared here because the original inlines TupleType's copy constructor even in the cold MakeInstr
// call, which takes a __forceinline one.
class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagBLOCK;
struct tagFUNC;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    char field_d[0x18 - 0xd];
    Tuple *prev;                                    // 0x18
    tagBLOCK *block;                                // 0x1c

    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void Free(Tuple *t);
    static Tuple *MakeInstr(unsigned long op, TupleType type, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};
struct tagREGION {
    int field_0, kind;
    char field_8[0x48 - 8];
    tagFUNC *funclet;                               // 0x48
};
struct RegionList {
    tagREGION *region;
    RegionList *next;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker, *last;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
    char field_c[0x24];
    RegionList *regions;                            // 0x30
};

// What this pass reads in a function besides tagFUNC's fields.
struct FuncletCode {
    char field_0[0x74];
    int field_74, field_78, field_7c, field_80, field_84;
};
struct BlockMarker {
    int field_0, field_4;
    Tuple *field_8;
};
struct ThreadState {
    int field_0[2];
    char field_8[0xdccc - 8];
    tagFUNC *func;                                  // 0xdccc
    char field_dcd0[0xdcf4 - 0xdcd0];
    int field_dcf4;                                 // 0xdcf4
    char field_dcf8[0xdd00 - 0xdcf8];
    int field_dd00;                                 // 0xdd00
    char field_dd04[0x123f4 - 0xdd04];
    int managed;                                    // 0x123f4
};
__declspec(thread) ThreadState tls_0;

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern TupleType g_103fa844;

unsigned long __fastcall MapOpcode(unsigned long);
void __fastcall RgnMdPadEh(tagFUNC *);
void __fastcall dop2_EncodeAndRelated(tagFUNC *);
void __fastcall MdmEnsureNotIllegalEnd(tagFUNC *);
int __fastcall SehShouldMaterializeTuple(Tuple *);

static __forceinline ThreadState *State() { ThreadState *s = &tls_0; __assume(s != 0); return s; }
static __forceinline unsigned long OpcodeOf(const Tuple *t) { __assume(t != 0); return t->opcode; }

// The registers of the unlinking depend on these accessors.
static __forceinline Tuple *PrevOf(Tuple *t) { __assume(t != 0); return t->prev; }
static __forceinline Tuple *NextOf(Tuple *t) { __assume(t != 0); return t->next; }
static __forceinline void SetPrev(Tuple *t, Tuple *prev) { __assume(t != 0); t->prev = prev; }
static __forceinline void SetNext(Tuple *t, Tuple *next) { __assume(t != 0); t->next = next; }

static __forceinline bool IsHandler(tagREGION *region)
{
    return region->kind == 7 || region->kind == 8 || region->kind == 6 || region->kind == 5;
}

static __forceinline FuncletCode *CurrentCode() { return (FuncletCode *)State()->func; }

// @ 0x1011a8b0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,32,33,34,35,36,31,27,28,29,30,37,38,39,40,41,42,43,47,48,49,50,44,45,46/51; lines docs/forced/1011a8b0.txt
void __fastcall RgnMdCompleteFunclets(tagFUNC *func)
{
    tagFUNC *saved = State()->func;
    if (State()->managed)
        return;
    for (RegionList *r = func->regions; r; r = r->next) {
        tagREGION *region = r->region;
        if (IsHandler(region)) {
            int state = State()->field_dcf4 && !FWvmSafe.value;
            State()->func = region->funclet;
            CurrentCode()->field_74 = CurrentCode()->field_80;
            CurrentCode()->field_7c = CurrentCode()->field_84;
            CurrentCode()->field_78 = CurrentCode()->field_84;
            if (region->kind == 7) {
                State()->field_dd00 = 1;
                State()->field_dcf4 = 0;
            }
            RgnMdPadEh(region->funclet);
            if (State()->field_dcf4 && !FWvmSafe.value)
                MdmEnsureNotIllegalEnd(region->funclet);
            dop2_EncodeAndRelated(region->funclet);
            State()->field_dd00 = state == 0;
            State()->field_dcf4 = state;
        }
    }
    State()->func = saved;

    // Walks the function and then its funclets, each made current in turn.
    RegionList *p = func->regions;
    tagFUNC *outer = State()->func;
    tagFUNC *current = func;
    do {
        State()->func = current;
        tagFLOWGRAPH *graph = current->graph;
        // Read from its stack slot by the first test, then kept in a register for the loop, as the original does.
        Tuple *volatile last = graph->last->last;
        Tuple *next, *t = graph->first->marker->next;
        if (t != last) {
            Tuple *end = last;
            do {
                next = t->next;
                if (t->kind == 0x14 || t->opcode == 0x54d) {
                    if (t->opcode == 0x579 || t->opcode == 0x57d)
                        t->opcode = MapOpcode(0x4f6);
                    if (t->opcode == 0x571) {
                        BlockMarker *marker = (BlockMarker *)t->block;
                        marker->field_8 = Tuple::FindPrevLabelOrInstr(t);
                    }
                    if (t->opcode == 0x56d && SehShouldMaterializeTuple(t))
                        Tuple::MakeInstr(0x16a, g_103fa844, Tuple::InsertBefore, t);
                    SetNext(PrevOf(t), NextOf(t));
                    SetPrev(NextOf(t), PrevOf(t));
                    Tuple::Free(t);
                }
            } while ((t = next) != end);
        }
        int managed = State()->managed;
        do {
            if (current == func)
                current = 0;
            else
                p = p->next;
        } while (!managed && p && !IsHandler(p->region));
        current = p && !managed ? p->region->funclet : 0;
    } while (current);
    State()->func = outer;
}
