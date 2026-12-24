// warn.obj: the pragma tuples around code that was expanded in line.
struct tagSYMBOL;
struct tagSYM;
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }
char *getmem(unsigned, unsigned);

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                    // +0x04
    unsigned long opcode;           // +0x08
    unsigned char kind;             // +0x0c
    unsigned char flags;            // +0x0d
    unsigned char allocationFlags;  // +0x0e
    unsigned char field_f;
    unsigned type;                  // +0x10
    int field_14;
    Tuple *prev;                    // +0x18
    int field_1c;
    unsigned short line;            // +0x20
    unsigned short field_22;

    __forceinline Tuple(unsigned char k) : kind(k) {}
    static Tuple *MakePragma(unsigned long opcode);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
};

// A pragma is only as long as the fields up to 0x30.
class PragmaTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    int field_24;
    int state;                      // +0x28: 1 opens and 0 closes, of a 0x5ae pragma
    int field_2c;
    __forceinline PragmaTuple() : Tuple(0x16) {}
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                  // +0x1c
    Tuple *last;                    // +0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first, *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;            // +0x08
};

extern __declspec(thread) Tuple *tls_7bc;   // the free pragmas

template<class T> __forceinline T *allocateTuple(Tuple *&freeList)
{
    Tuple *p = freeList;
    if (p) {
        freeList = p->next;
        memset(p, 0, sizeof(T));
    } else {
        p = (Tuple *)getmem(0, sizeof(T));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    return ::new(p) T;
}

// These three stand in tuple.obj (src/tuple); the whole-program link expanded them in the hot branch below.
static __forceinline Tuple *NewPragma(unsigned long opcode)
{
    PragmaTuple *t = allocateTuple<PragmaTuple>(tls_7bc);
    t->line = 0;
    t->opcode = opcode;
    return t;
}
static __forceinline void LinkBefore(Tuple *where, Tuple *t)
{
    t->prev = where->prev;
    where->prev = t;
    t->next = where;
    t->prev->next = t;
}
static __forceinline void LinkAfter(Tuple *where, Tuple *t)
{
    t->next = where->next;
    where->next = t;
    t->prev = where;
    t->next->prev = t;
}

static __forceinline unsigned IsInstruction(Tuple *t)
{
    unsigned mask = (1 << t->kind) & 0xa0000;
    if (!mask)
        return 0;
    return mask;
}

// Puts the matching pragma pair around an instruction or a call to the outside: 0x5a4 before and 0x5a3 after it while
// one 0x5a3 is open, 0x5a8 and 0x5a7 while one 0x5a7 is open, and a 0x5ae pair while one 0x5ae is
// open. All three may stand around one tuple.
// @ 0x100977a0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,18,14,19,16,20,21,22,17,23,24,25,13,15/26,27,28,29; counts entry=1000 L5#1=1/1000 L27#1=1/20 L27#2=20/1 L28#1=30/1 L32#1=30/1 L36#1=1/0 fill vflags@1=2 v@1=1:1000001,2:300,4:300,6:200,8:200
void __fastcall WrnInsertWarnPragmas(tagFUNC *func)
{
    int warnDepth = 0, otherDepth = 0, last = 0;
    Tuple *end = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->marker->next; t != end; t = next) {
        next = t->next;
        switch (t->opcode) {
        case 0x5a3:
            ++warnDepth;
            continue;
        case 0x5a4:
            warnDepth = 0;
            continue;
        case 0x5a7:
            ++otherDepth;
            continue;
        case 0x5a8:
            otherDepth = 0;
            continue;
        case 0x5ae:
            if (((PragmaTuple *)t)->state)
                ++last;
            else
                last = 0;
            continue;
        }
        if (IsInstruction(t) || t->kind == 0x1a) {
            if (warnDepth == 1) {
                LinkBefore(t, NewPragma(0x5a4));
                LinkAfter(t, NewPragma(0x5a3));
            }
            if (otherDepth == 1) {
                Tuple::InsertBefore(t, Tuple::MakePragma(0x5a8));
                Tuple::InsertAfter(t, Tuple::MakePragma(0x5a7));
            }
            if (last == 1) {
                PragmaTuple *p = (PragmaTuple *)Tuple::MakePragma(0x5ae);
                p->state = 0;
                Tuple::InsertBefore(t, p);
                p = (PragmaTuple *)Tuple::MakePragma(0x5ae);
                p->state = 1;
                Tuple::InsertAfter(t, p);
            }
        }
    }
}
