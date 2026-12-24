// build: ltcg /O2 /Ob2 /EHs-c- /GS
// RdrPragma (reader.obj): reads a PRAGMA node: line numbers, warnings, inlining and optimisation settings, and the
// markers that later phases look for.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned field_3b_0 : 10;                           // 0x3b
    unsigned imported : 1;
    unsigned field_3b_11 : 21;
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x00
    char field_4[0x20 - 4];
    int pragstat;                                       // 0x20
    short *warnings;                                    // 0x24, pairs of number and level, -1 at the end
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
    short *list;                                        // 0x28
    short pragma;                                       // 0x2c
};
struct ValidateNoWorkerWrite {};
template<class T, class V> struct AccessControlled { T value; };
struct tagLINERANGE {
    tagLINERANGE *next, *prev;
    unsigned long start, end;
    unsigned long physical;
    const unsigned short *filename;                     // 0x14
    void *field_18;
    void *frame;
    int field_20;
};
struct ReaderState {                                    // names count from the start of the thread's block
    char field_8[0x7bc - 8];
    Tuple *freePragmaTuples;                            // 0x7bc
    char field_7c0[0x850 - 0x7c0];
    tagMOD *module;                                     // 0x850
    char field_854[0xdcb0 - 0x854];
    unsigned long virtualLine;                          // 0xdcb0
    char field_dcb4[0xdcbc - 0xdcb4];
    int line;                                           // 0xdcbc, from the function's first line
    char field_dcc0[0xdd24 - 0xdcc0];
    int field_dd24;
    char field_dd28[0xdd30 - 0xdd28];
    int inlining;                                       // 0xdd30
    char field_dd34[0x108d0 - 0xdd34];
    Tuple *listStart;                                   // 0x108d0
    Tuple *listEnd;                                     // 0x108d4
    char field_108d8[0x11538 - 0x108d8];
    tagLINERANGE *firstRange;                           // 0x11538
    tagLINERANGE *volatile lastRange;                   // 0x1153c
    int field_11540;
    int newRange;                                       // 0x11544
    unsigned long lastLine;                             // 0x11548
    const unsigned short *filename;                     // 0x1154c
    void *field_11550;
    int field_11554;
    char field_11558[8];
    int field_11560;
    char field_11564[0x123f4 - 0x11564];
    int managed;                                        // 0x123f4
    char field_123f8[0x12410 - 0x123f8];
    int failed;                                         // 0x12410
};
struct ThreadState {
    char field_0[8];
    ReaderState state;
};
__declspec(thread) ThreadState tls_0;
extern TupleType g_103ea4bc;                            // the type of an int constant
extern AccessControlled<int, ValidateNoWorkerWrite> DeferredDiagnosticPragma;
extern const unsigned short g_1002a820[];               // the name of this source file

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void *__cdecl memset(void *, int, unsigned);
extern "C" __declspec(dllimport) int __cdecl wcscpy_s(unsigned short *, unsigned, const unsigned short *);
#pragma function(memset)
char *getmem(unsigned pool, unsigned size);
__declspec(noreturn) void assert(const unsigned short *file, int line);
void __cdecl error(int number, ...);
void __cdecl warning(unsigned level, int number, ...);
tagTUPSTACK *RdrNewTupStack();
void RdrTupStackPush(tagTUPSTACK **, Tuple *);
void MscProcessPragstat(tagFUNC *);
void SetUserWarningLevel(short number, short level);
tagSYMBOL *get_nonimport(tagSYMBOL *);
unsigned short *und_namew(tagSYMBOL *, int);
void preload_msgs();
unsigned short *get_msg(int number, int);

// LinSetLinenum, inlined: the virtual line number of a physical line.
static __forceinline unsigned long SetLine(unsigned long line)
{
    tagLINERANGE *last = tls_0.state.lastRange;
    if (last && !tls_0.state.newRange && last->filename == tls_0.state.filename && last->field_20 == tls_0.state.field_11554) {
        // The volatile reads keep c2 from folding the two sums: the original reads physical a second time.
        unsigned long start = last->start, physical = last->physical, end = *(volatile unsigned long *)&last->end;
        physical -= start;
        unsigned long limit = end + physical;
        if (line >= limit && line <= limit + 1000) {
            unsigned long number = start - *(volatile unsigned long *)&last->physical + line;
            if (number > tls_0.state.lastLine) {
                last->end = number;
                tls_0.state.lastLine = number;
            }
            return number;
        }
    }
    tagLINERANGE *range = (tagLINERANGE *)getmem(MP_HEAP, sizeof(tagLINERANGE));
    tls_0.state.newRange = 0;
    tls_0.state.lastLine++;
    unsigned long number = tls_0.state.lastLine;
    if (!tls_0.state.lastRange)
        tls_0.state.firstRange = range;
    else
        tls_0.state.lastRange->next = range;
    range->physical = line;
    range->start = number;
    range->end = number;
    range->filename = tls_0.state.filename;
    range->field_18 = tls_0.state.field_11550;
    range->field_20 = tls_0.state.field_11554;
    range->prev = tls_0.state.lastRange;
    tls_0.state.lastRange = range;
    return number;
}
static __forceinline int RelativeLine(unsigned long line, unsigned long first)
{
    return line - first > 0xffff ? 0xffff : (unsigned short)(line - first);
}
template<int Mask> static __forceinline bool HasFlag(tagMOD *module)
{
    __assume(module != 0);
    return (module->flags & Mask) != 0;
}
// Tuple::MakePragma, inlined, for a pragma with a value and without a line.
static __forceinline Tuple *MakeValuePragma(unsigned long op, tagNODE *node)
{
    Tuple *p = tls_0.state.freePragmaTuples;
    if (!p) {
        p = (Tuple *)getmem(MP_HEAP, PRAGMA_TUPLE_SIZE);
    } else {
        tls_0.state.freePragmaTuples = p->next;
        memset(p, 0, PRAGMA_TUPLE_SIZE);
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    PragmaTuple *t = (PragmaTuple *)p;
    t->PragmaTuple::PragmaTuple();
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
        for (;;) {
            _ReadWriteBarrier();
            Tuple *behind = p->next;
            if (!behind)
                break;
            p = behind;
        }
        p->next = after;
        after->prev = p;
    }
    for (;;) {
        _ReadWriteBarrier();
        Tuple *following = list->next;
        if (!following)
            break;
        list = following;
    }
    s->tail = list;
    s->next = *stack;
    *stack = s;
}
static __forceinline unsigned IsImported(tagSYMBOL *symbol)
{
    unsigned imported = symbol->imported;
    __assume(symbol != 0);
    return imported;
}

// @ 0x100bdf30 open 82% layout: the whole body. With frame align on and counts (case 1 hot: v@1=2:900 vflags@1=2; cases 0f, 10, 19, 1a, 28..2a, 32, 35..3a and default 0; bi@45.0=0:0:0 and Push's bi@9.0, bi@13.0=0:0:0 for the walks) c2 makes all 87 blocks of the original; with reg pstack eax, node ebx, func edi and #2 ecx, Push's s edx, after eax, next edi, p ecx, following eax the registers agree too. Left then: the second line - first of the relative line (mov eax, edx; sub eax, ecx; movzx eax, ax in the original, sub edx, ecx; movzx eax, dx in ours; no spelling, reg, recalc or copyprop changes it), and the block order was not proven
void RdrPragma(tagFUNC *func, tagTUPSTACK **pstack, tagNODE *node, Tuple **position)
{
    tagTUPSTACK *stack = *pstack;
    switch (node->pragma) {
    case 0x01:
    case 0x24:                                          // the line of what follows
        if (node->value) {
            unsigned long line = SetLine(node->value);
            tls_0.state.virtualLine = line;
            tls_0.state.line = RelativeLine(line, func->firstLine);
        }
        break;
    case 0x0f:
        RdrTupStackPush(&stack, Tuple::MakePragma(0x598));
        break;
    case 0x10: {
        Tuple *t = Tuple::MakePragma(0x599);
        RdrTupStackPush(&stack, t);
        t->line = tls_0.state.line;
        break;
    }
    case 0x11:
    case 0x12:
        break;
    case 0x19: {                                        // what follows goes into a list ...
        Tuple *t = *position;
        if (t && t->opcode == OPLIST) {
            Tuple *last = t->last;
            tls_0.state.listStart = t;
            *position = (*position)->prev;
            Tuple::Unlink(tls_0.state.listStart);
            for (;;) {
                _ReadWriteBarrier();
                Tuple *next = last->next;
                if (!next)
                    break;
                last = next;
            }
            tls_0.state.listEnd = last;
            func->flags |= 0x40;
        } else {
            tls_0.state.listStart = Tuple::MakeTupList(OPLIST, g_103ea4bc);
            func->flags |= 0x40;
        }
        break;
    }
    case 0x1a:                                          // ... that ends here
        if (tls_0.state.listEnd)
            RdrTupStackPush(&stack, tls_0.state.listStart);
        else
            Tuple::Free(tls_0.state.listStart);
        tls_0.state.listStart = 0;
        tls_0.state.listEnd = 0;
        break;
    case 0x1f:
        func->pragstat = node->value;
        if (!tls_0.state.inlining)
            MscProcessPragstat(func);
        break;
    case 0x20:
        Push(&stack, MakeValuePragma(0x59a, node));
        break;
    case 0x23:
    case 0x33:                                          // the warning levels of the function
        if (!func->warnings) {
            short *list = node->list;
            func->warnings = list;
            if (list) {
                if (!tls_0.state.inlining && tls_0.state.field_dd24)
                    tls_0.state.field_11560 = 0;
                for (; *list != -1; list += 2)
                    SetUserWarningLevel(list[0], list[1]);
            }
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
            assert(g_1002a820, 0x1201);
        tagSYMBOL *symbol = func->symbol;
        if (IsImported(symbol))
            symbol = get_nonimport(symbol);
        unsigned short *name = und_namew(symbol, 0);
        int text[0x180 / 2] = { 0 };                    // wide characters, cleared four bytes first
        unsigned short *message = (unsigned short *)text;
        int number = node->value;
        preload_msgs();
        wcscpy_s(message, 0x180, get_msg(number, 0));
        if (HasFlag<1>(tls_0.state.module)) {
            error(0x1d8, name, message);
            tls_0.state.failed = 1;
        } else if (!tls_0.state.managed && HasFlag<2>(tls_0.state.module)) {
            warning(3, 0x319, name, message);
        } else {
            assert(g_1002a820, 0x11fc);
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
        assert(g_1002a820, 0x12cf);
    }
    *pstack = stack;
}
