// build: /GS /Zc:wchar_t-
// RdrPragma (reader.obj): reads a PRAGMA node: line numbers, warnings, inlining and optimisation settings, and the
// markers that later phases look for.
#include "context.h"
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned field_3b_0 : 10;                           // 0x3b
    unsigned imported : 1;
    unsigned field_3b_11 : 21;
};
#pragma pack(pop)
struct warning_struct {
    short code, level;
};
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x00
    char field_4[0x20 - 4];
    int pragstat;                                       // 0x20
    warning_struct *warnings;                           // 0x24, code -1 at the end
    char field_28[0x38 - 0x28];
    int field_38;
    char field_3c[0x48 - 0x3c];
    unsigned long firstLine;                            // 0x48
    char field_4c[0xe4 - 0x4c];
    int flags;                                          // 0xe4
    int flags2;                                         // 0xe8
};
struct tagMOD {
    char field_0[0x398];
    unsigned char flags;                                // 0x398
};
enum tagMEMPOOL { MP_HEAP = 0 };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;
    unsigned char allocationFlags;                      // 0x0e, 1: from the heap
    unsigned char condition;
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    int operandFlags;
    unsigned short line;                                // 0x20
    unsigned short field_22;
    int field_24;
    int value;                                          // 0x28, of a pragma
    int field_2c[4];
    Tuple *last;                                        // 0x3c, of a list

    __forceinline Tuple(unsigned char k) : kind(k) {}
    static void Free(Tuple *);
    static void Unlink(Tuple *);
    static Tuple *MakePragma(unsigned long);
    static Tuple *MakeTupList(unsigned long, TupleType);
};
class PragmaTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    __forceinline PragmaTuple() : Tuple(0x16) {}
};
enum { PRAGMA_TUPLE_SIZE = 0x30, OPLIST = 0x555 };
struct tagTUPSTACK {
    tagTUPSTACK *next;                                  // 0x00
    Tuple *head;                                        // 0x04, a block; the tuples come after it
    Tuple *tail;                                        // 0x08
};
struct tagNODE {
    int op;                                             // 0x00
    int field_4[5];
    int value;                                          // 0x18
    int field_1c[3];
    warning_struct *warnings;                           // 0x28
    short pragma;                                       // 0x2c
};
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
struct tagLINERANGE {
    tagLINERANGE *next, *prev;
    unsigned long start, end;
    unsigned long physical;
    const unsigned short *filename;                     // 0x14
    void *field_18;
    void *frame;
    int field_20;
};

// An accessor of our own (a guess): a value read through it is loaded again at each use, as in the original, where a
// plain tlsContext member is joined with the value stored just before. The __assume is what keeps the two apart.
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
extern TupleType g_103ea4bc;                            // the type of an int constant
extern AccessControlled<int, ValidateNoWorkerWrite> DeferredDiagnosticPragma;

extern "C" void *__cdecl memset(void *, int, unsigned);
extern "C" __declspec(dllimport) int __cdecl wcscpy_s(unsigned short *, unsigned, const unsigned short *);
#pragma function(memset)
char *getmem(unsigned pool, unsigned size);
__declspec(noreturn) void assert(const unsigned short *file, int line);
void __cdecl error(int number, ...);
void __cdecl warning(unsigned level, int number, ...);
tagTUPSTACK *RdrNewTupStack();
// noalias: it keeps no address of the stack it is given (its body: stack_push.cpp), which the original's link saw.
__declspec(noalias) void RdrTupStackPush(tagTUPSTACK **, Tuple *);
void MscProcessPragstat(tagFUNC *);
void SetUserWarningLevel(short number, short level);
tagSYMBOL *get_nonimport(tagSYMBOL *);
unsigned short *und_namew(tagSYMBOL *, int);
void preload_msgs();
unsigned short *get_msg(int number, int);

// LinSetLinenum, inlined: the virtual line number of a physical line.
static __forceinline unsigned long SetLine(unsigned long line)
{
    tagLINERANGE *last = State()->firstRange;
    if (last && !tlsContext.tls_11544 && last->filename == tlsContext.fileName && last->field_20 == ((int &)tlsContext.tls_11554)) {
        unsigned long offset = last->physical - last->start, limit = last->end + offset;
        if (line >= limit && line <= limit + 1000) {
            unsigned long number = last->start - last->physical + line;
            if (number > tlsContext.highestVirtualLine) {
                last->end = number;
                tlsContext.highestVirtualLine = number;
            }
            return number;
        }
    }
    tagLINERANGE *range = (tagLINERANGE *)getmem(MP_HEAP, sizeof(tagLINERANGE));
    tlsContext.tls_11544 = 0;
    tlsContext.highestVirtualLine++;
    unsigned long number = tlsContext.highestVirtualLine;
    if (!State()->firstRange)
        tlsContext.freeRanges = range;
    else
        State()->firstRange->next = range;
    range->physical = line;
    range->start = number;
    range->end = number;
    range->filename = tlsContext.fileName;
    range->field_18 = ((void *&)tlsContext.tls_11550);
    range->field_20 = ((int &)tlsContext.tls_11554);
    range->prev = State()->firstRange;
    State()->firstRange = range;
    return number;
}
// A helper of our own (a guess): with a plain `while (t->next)` c2 moves the loop's test to its end.
static __forceinline bool HasNext(Tuple *t)
{
    return t->next != 0;
}
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }
// Tuple::MakePragma, inlined, for a pragma with a value and without a line.
static __forceinline Tuple *MakeValuePragma(unsigned long op, tagNODE *node)
{
    Tuple *p = tlsContext.freeTuples[0x30];
    if (p) {
        tlsContext.freeTuples[0x30] = p->next;
        memset(p, 0, PRAGMA_TUPLE_SIZE);
    } else {
        p = (Tuple *)getmem(MP_HEAP, PRAGMA_TUPLE_SIZE);
    }
    p->allocationFlags |= 1;
    PragmaTuple *t = ::new(p) PragmaTuple;
    t->opcode = op;
    t->line = 0;
    t->value = node->value;
    return t;
}
// RdrTupStackPush, inlined.
static __forceinline void Push(tagTUPSTACK **stack, Tuple *list)
{
    tagTUPSTACK *s = RdrNewTupStack();
    Tuple *tail = s->tail;
    Tuple *after = tail->next;
    tail->next = list;
    list->prev = tail;
    if (after) {
        Tuple *p = list;
        while (HasNext(p))
            p = p->next;
        p->next = after;
        after->prev = p;
    }
    while (HasNext(list))
        list = list->next;
    s->tail = list;
    s->next = *stack;
    *stack = s;
}
// MscProcessWarnings, inlined.
static __forceinline void ProcessWarnings(warning_struct *warnings)
{
    if (warnings) {
        if (!tlsContext.compilingInlinee && ((int &)tlsContext.funcSymbol))
            tlsContext.tls_11560 = 0;
        for (; warnings->code != -1; ++warnings)
            SetUserWarningLevel(warnings->code, warnings->level);
    }
}

// @ 0x100bdf30 forced 0,1,3,10,11,14,15,16,29,30,31,43,44,7,12,9,2,17,18,23,36,25,26,28,21,22,35,19,20,38,39,40,41,42,4,13,6,45,46,5,24,32,27,47,48,49,50,51,52,8/72,74,75,76,77,78,79,80,81,73,53,54,33,34,37,55,56,57,58,59,60,61,62,63,65,64,66,67,68,69,70,71,82,83,84,85,86,87,88; frame align on; counts entry=9900 fill v@1=2:9000,16:300,14:300,18:300 vflags@1=2; prio _last$1 first; reg _last$1 edi; reg _node$GSCopy$1 ebx; reg _func$GSCopy$1#1 edi; reg _func$GSCopy$1#2 ecx; reg _offset$1 ecx; reg _p$1 ecx; conv ?get_msg@@YIPAGHH@Z dead=1; reg t1108 eax; reg t1107 ecx
void RdrPragma(tagFUNC *func, tagTUPSTACK **pstack, tagNODE *node, Tuple **position)
{
    tagTUPSTACK *stack = *pstack;
    switch (node->pragma) {
    case 0x01:
    case 0x24:                                          // the line of what follows
        if (unsigned long value = node->value) {
            unsigned long current = SetLine(value);
            ((unsigned long &)tlsContext.sourceLine) = current;
            tlsContext.line = (unsigned short)(((unsigned long &)State()->sourceLine) - func->firstLine > 0xffff
                ? 0xffff : ((unsigned long &)State()->sourceLine) - func->firstLine);
        }
        break;
    case 0x0f:
        RdrTupStackPush(&stack, Tuple::MakePragma(0x598));
        break;
    case 0x10: {
        Tuple *t = Tuple::MakePragma(0x599);
        RdrTupStackPush(&stack, t);
        t->line = tlsContext.line;
        break;
    }
    case 0x11:
    case 0x12:
        break;
    case 0x19: {                                        // what follows goes into a list ...
        Tuple *t = *position;
        if (t && t->opcode == OPLIST) {
            Tuple *end = t->last;
            tlsContext.listStart = t;
            *position = (*position)->prev;
            Tuple::Unlink(tlsContext.listStart);
            while (HasNext(end))
                end = end->next;
            tlsContext.listEnd = end;
        } else {
            tlsContext.listStart = Tuple::MakeTupList(OPLIST, g_103ea4bc);
        }
        func->flags |= 0x40;
        break;
    }
    case 0x1a:                                          // ... that ends here
        if (tlsContext.listEnd)
            RdrTupStackPush(&stack, tlsContext.listStart);
        else
            Tuple::Free(tlsContext.listStart);
        tlsContext.listStart = 0;
        tlsContext.listEnd = 0;
        break;
    case 0x1f:
        func->pragstat = node->value;
        if (!tlsContext.compilingInlinee)
            MscProcessPragstat(func);
        break;
    case 0x20:
        Push(&stack, MakeValuePragma(0x59a, node));
        break;
    case 0x23:
    case 0x33:                                          // the warning levels of the function
        if (!func->warnings) {
            func->warnings = node->warnings;
            ProcessWarnings(func->warnings);
        }
        break;
    case 0x28:
        func->field_38 = node->value;
        break;
    case 0x29:
        RdrTupStackPush(&stack, Tuple::MakePragma(0x5a7));
        break;
    case 0x2a:
        RdrTupStackPush(&stack, Tuple::MakePragma(0x5a8));
        break;
    case 0x2b:
        RdrTupStackPush(&stack, Tuple::MakePragma(0x5a9));
        func->flags2 |= 0x800000;
        break;
    case 0x2c:
        RdrTupStackPush(&stack, Tuple::MakePragma(0x5aa));
        func->flags2 |= 0x800000;
        break;
    case 0x2d:
        RdrTupStackPush(&stack, Tuple::MakePragma(0x5ab));
        func->flags2 |= 0x800000;
        break;
    case 0x2e:
        RdrTupStackPush(&stack, Tuple::MakePragma(0x5ac));
        func->flags2 |= 0x800000;
        break;
    case 0x2f:
        RdrTupStackPush(&stack, Tuple::MakePragma(0x5ad));
        func->flags2 |= 0x800000;
        break;
    case 0x30:
        RdrTupStackPush(&stack, Tuple::MakePragma(0x5ae));
        func->flags2 |= 0x800000;
        break;
    case 0x31:
        RdrTupStackPush(&stack, Tuple::MakePragma(0x5af));
        func->flags2 |= 0x800000;
        break;
    case 0x32: {                                        // a warning that waited until the function is compiled
        if (!DeferredDiagnosticPragma.value)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\reader.c", 0x1201);
        tagSYMBOL *symbol = func->symbol;
        unsigned imported = symbol->imported;           // in a variable: the original shifts the bit down to test it
        if (imported)
            symbol = get_nonimport(symbol);
        unsigned short *name = und_namew(symbol, 0);
        int text[0x180 / 2] = { 0 };                    // wide characters, cleared four bytes first
        unsigned short *message = (unsigned short *)text;
        int number = node->value;
        preload_msgs();
        wcscpy_s(message, 0x180, get_msg(number, 0));
        if (State()->module->flags & 1) {
            error(0x1d8, name, message);
            tlsContext.tls_12410 = 1;
        } else if (!tlsContext.managed && (State()->module->flags & 2)) {
            warning(3, 0x319, name, message);
        } else {
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\reader.c", 0x11fc);
        }
        break;
    }
    case 0x35: {
        Tuple *t = Tuple::MakePragma(0x5b0);
        t->value = node->value;
        RdrTupStackPush(&stack, t);
        func->flags2 |= 0x20000000;
        break;
    }
    case 0x38:
        RdrTupStackPush(&stack, Tuple::MakePragma(0x5b1));
        break;
    case 0x36:
        RdrTupStackPush(&stack, Tuple::MakePragma(0x5b2));
        break;
    case 0x39:
        RdrTupStackPush(&stack, Tuple::MakePragma(0x5b3));
        break;
    case 0x37:
        RdrTupStackPush(&stack, Tuple::MakePragma(0x5b4));
        break;
    case 0x3a:
        RdrTupStackPush(&stack, Tuple::MakePragma(0x5b5));
        break;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\reader.c", 0x12cf);
    }
    *pstack = stack;
}
