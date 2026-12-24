// build: ltcg
// WvmEHTransformUnmanagedHandler: turns a C++ catch handler of code compiled to MSIL into a filter funclet, which asks
// the C runtime whether the exception fits, and the handler itself.
#include <intrin.h>

class Tuple;
struct tagSYM;
struct tagFUNC;
struct tagSYMTAB;
typedef void (__fastcall *Insert)(Tuple *, Tuple *);

class TupleType {
public:
    union {
        unsigned bits;
        unsigned short low;
    };
    __forceinline TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { unsigned short size = low; size &= 0xfff; return size; }
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x35];
    unsigned char field_35;             // 0x35
    char field_36[0x11];
    unsigned short labelFlags;          // 0x47
};
#pragma pack(pop)

// What a tuple of the exception handling refers to.
struct HandlerInfo {
    char field_0[0x14];
    int index;                          // 0x14: counted from 1; negative when the try block has been transformed
};

enum { KIND_LABEL = 0x1a };

class Tuple {
public:
    void *vtable;
    Tuple *next;                        // 0x04
    unsigned long opcode;               // 0x08
    unsigned char kind;                 // 0x0c
    char field_d[3];
    TupleType type;                     // 0x10
    int field_14;
    Tuple *prev;                        // 0x18
    int field_1c;
    unsigned short line;                // 0x20
    unsigned short field_22;
    int field_24;
    int field_28;
    tagSYMBOL *label;                   // 0x2c
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
    int field_38;
    HandlerInfo *handler;               // 0x3c

    static Tuple *MakeLabel(tagSYMBOL *symbol);
    static Tuple *MakeExcept(unsigned long op, TupleType type);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeUserAddr(tagSYMBOL *symbol);
    static Tuple *MakeDataAddr(unsigned long op, tagSYM *sym);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src, Insert insert, Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long op, TupleType type, Tuple *src, Insert insert, Tuple *where);
    static Tuple *MakeBinary(unsigned long op, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Insert insert,
                             Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Insert insert, Tuple *where);
    static Tuple *MakeTmpCompare(unsigned long op, TupleType type, Tuple *a, Tuple *b, Insert insert, Tuple *where);
    static Tuple *MakeBranch(unsigned long op, unsigned char condition, Tuple *target, Tuple *flags, Tuple *setter,
                             Insert insert, Tuple *where);
    static Tuple *MakeIntrinsic(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *e,
                                unsigned short number, Insert insert, Tuple *where);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static Tuple *FindNextInstr(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                       // 0x1c
    Tuple *last;                        // 0x20
};
struct BlockList { tagBLOCK *head, *tail; };
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    BlockList *blocks;                  // 0x08
    char field_c[0xc];
    tagSYMTAB *symtab;                  // 0x18
    char field_1c[0x2c];
    int firstLine;                      // 0x48
};

struct _eh_try_info {
    char field_0[0x28];
    Tuple *end;                         // 0x28
};
struct _catch_info {
    int field_0;
    unsigned adjectives;                // 0x04
    int field_8;
    tagSYMBOL *type;                    // 0x0c: the type descriptor; 0 for catch (...) and __except
    int field_10;
    tagSYMBOL *object;                  // 0x14: the object the handler catches
    char field_18[0xc];
    Tuple *filterLabel;                 // 0x24
    int field_28, field_2c;
    tagFUNC *filter;                    // 0x30
};

struct ThreadState {
    char field_0[0xdca0];
    TupleType pointerType;              // 0xdca0
    char field_dca4[0xc];
    int line;                           // 0xdcb0: of the file
    char field_dcb4[8];
    int lineInFunction;                 // 0xdcbc
    char field_dcc0[0xc];
    tagFUNC *func;                      // 0xdccc
    char field_dcd0[0x14];
    tagSYM **rethrowVars;               // 0xdce4: by handler index, as the next two
    tagSYM **storageVars;               // 0xdce8
    tagSYM **codeVars;                  // 0xdcec
    char field_dcf0[0x1297c - 0xdcf0];
    int handlerCount;                   // 0x1297c
    tagSYM *frameSizeVar;               // 0x12980
    int storageMade;                    // 0x12984
};
// Defined here, so that the link puts it at the start of the thread block.
__declspec(thread) ThreadState tls_0;

extern TupleType g_103fa150;            // int
extern TupleType g_103fa154;            // void
extern unsigned short g_1001ac90[];     // L"GetExceptionPointers"
extern unsigned short g_1001ac6c[];     // L"GetExceptionCode"

tagSYMBOL *newlabel();
tagFUNC *EhMakeFunclet(tagSYMBOL *symbol, tagSYMTAB *symbols);
tagSYM *WvmEHMakeVar(unsigned storage, long size, const char *name, int index);
tagSYM *SymMakeUserVar(tagSYMBOL *symbol);
Tuple *WvmEhMakeComCall(Tuple *dst, unsigned short *name, Insert insert, Tuple *where);
Tuple *WvmEhMakeCrtCall(Tuple *dst, int helper, Insert insert, Tuple *where);

// Which function of the C++ runtime to call. The names are inferred from the arguments and the order of the calls.
enum { EXCEPTION_FILTER = 0, REGISTER_EXCEPTION = 1, DETECT_RETHROW = 2, QUERY_EXCEPTION_SIZE = 3,
       UNREGISTER_EXCEPTION = 4 };

// New tuples take the line of this one.
#define SET_LINE(t) \
    { \
        tls_0.lineInFunction = (t)->line; \
        if ((t)->line) \
            tls_0.line = tls_0.func->firstLine + (t)->line; \
    }
#define SYM(type, sym) Tuple::MakeSym(0x4fc, type, sym)

// Passes a leaf to a call, through a temporary.
#define PASS_LEAF(call, type, leaf) \
    { \
        Tuple *copy = Tuple::MakeTmpUnary(0x50d, type, leaf, Tuple::InsertBefore, call); \
        Tuple::AppendSrc(call, copy->dst); \
    }

// A null pointer constant.
static __forceinline Tuple *MakeNull(TupleType &type)
{
    return Tuple::MakeIntConst(type, 0);
}

// @ 0x100c5790 forced 0,1,3,4,41,6,7,9,20,21,42,10,11,12,13,44,45,46,47,34,48,36,49,38,39,29,30,31,32,33,5,22,23,43,24,25,26,27,28,14,40,15,16,17,18,50,2,53,54,55,37/51,52,19,8,56,35; conv ?WvmEhMakeCrtCall@@YIPAVTuple@@PAV1@HP6IX00@Z0@Z dead=2; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; frame align on; counts entry=1000 bi@25.0=0:0:0 bi@621.0=0:0:0 fill; speed off; reg _at$1 ecx; prio _leaf$2 64; prio t2208 7; reg t2181 ecx
void WvmEHTransformUnmanagedHandler(Tuple *t, _eh_try_info *tryInfo, _catch_info *info)
{
    int index = t->handler->index - 1;
    int needsCode = 1;
    int isCatchAll = 0;
    if (!tls_0.storageMade) {
        // Once in a function: the storage for the runtime's record of an exception, allocated on entry.
        tls_0.frameSizeVar = WvmEHMakeVar(2, tls_0.pointerType.Size(), "fr_size", 0);
        tls_0.storageVars[tls_0.handlerCount - 1] = WvmEHMakeVar(3, 8, "storage", tls_0.handlerCount - 1);
        Tuple *first = Tuple::FindNextInstr(tls_0.func->blocks->head->first);
        tls_0.lineInFunction = first->line;
        if (first->line) {
            // As SET_LINE, but the original copies the line before it loads the function.
            int number = first->line;
            _ReadWriteBarrier();
            number += tls_0.func->firstLine;
            tls_0.line = number;
        }
        Tuple *at = tls_0.func->blocks->head->first->next;
        while (at != first && !(at->kind == KIND_LABEL && at->src))
            at = at->next;
        Tuple *size = WvmEhMakeCrtCall(SYM(tls_0.pointerType, tls_0.frameSizeVar), QUERY_EXCEPTION_SIZE,
                                       Tuple::InsertAfter, at->prev);
        Tuple *total = Tuple::MakeTmpBinary(0x52e, tls_0.pointerType, size->dst,
                                            Tuple::MakeIntConst(tls_0.pointerType, tls_0.handlerCount),
                                            Tuple::InsertAfter, size);
        total = Tuple::MakeTmpUnary(0x50d, tls_0.pointerType, total->dst, Tuple::InsertAfter, total);
        // Nobody reads the opcode, so the original does not show which one it passes.
        Tuple::MakeIntrinsic(0, g_103fa150, SYM(tls_0.pointerType, tls_0.storageVars[tls_0.handlerCount - 1]),
                             total->dst, 0, 0, 0, 0xd8, Tuple::InsertAfter, total);
        tls_0.storageMade = 1;
    }
    if (!info->type) {
        if (info->object) {
            needsCode = 0;
            isCatchAll = 1;
        } else {
            needsCode = 1;
            isCatchAll = 0;
        }
        info->object = 0;
    } else {
        isCatchAll = 0;
        needsCode = 0;
    }

    Tuple *label = Tuple::MakeLabel(newlabel());
    info->filterLabel = label;
    label->label->field_35 = 0x54;
    label->label->labelFlags |= 1;
    tagSYMBOL *symbol = tls_0.func->symbol;     // loaded before the symbol table
    tagFUNC *filter = EhMakeFunclet(symbol, tls_0.func->symtab);
    info->filter = filter;
    Tuple::InsertListAfter(filter->blocks->head->first, label, 0);
    SET_LINE(label);
    Tuple *entry = Tuple::MakeExcept(0x588, tls_0.pointerType);
    Tuple::InsertListAfter(label, entry, 0);

    if (needsCode && !tls_0.codeVars[index])
        tls_0.codeVars[index] = WvmEHMakeVar(2, 4, "excode", index);
    if (!tls_0.rethrowVars[index]) {
        tls_0.rethrowVars[index] = WvmEHMakeVar(2, 4, "rethrow", index);
        if (index != tls_0.handlerCount - 1)
            tls_0.storageVars[index] = WvmEHMakeVar(3, 8, "storage", index);
    }
    tagSYM *rethrow = tls_0.rethrowVars[index];
    tagSYM *storage = tls_0.storageVars[index];
    tagSYM *code = tls_0.codeVars[index];
    int line;

    if (!isCatchAll) {
        Tuple *end = tryInfo->end;
        if (end->handler->index > 0) {
            // The storage of this handler lies behind that of the handlers inside it.
            SET_LINE(end);
            end->handler->index = -1 - index;
            int inside = tls_0.handlerCount - index - 1;
            if (inside) {
                Tuple *offset;
                if (inside == 1) {
                    offset = SYM(tls_0.pointerType, tls_0.frameSizeVar);
                } else {
                    end = Tuple::MakeTmpBinary(0x52e, tls_0.pointerType, SYM(tls_0.pointerType, tls_0.frameSizeVar),
                                               Tuple::MakeIntConst(tls_0.pointerType, inside), Tuple::InsertAfter, end);
                    offset = end->dst;
                }
                Tuple::MakeBinary(0x52c, tls_0.pointerType, SYM(tls_0.pointerType, storage),
                                  SYM(tls_0.pointerType, tls_0.storageVars[tls_0.handlerCount - 1]), offset,
                                  Tuple::InsertAfter, end);
            }
        }
        line = t->line;
        Tuple *pointers = WvmEhMakeComCall(Tuple::MakeTmpReg(g_103fa150), g_1001ac90, Tuple::InsertAfter, entry);
        Tuple *fits = WvmEhMakeCrtCall(Tuple::MakeTmpReg(g_103fa150), EXCEPTION_FILTER, Tuple::InsertAfter, pointers);
        PASS_LEAF(fits, g_103fa150, pointers->dst);
        Tuple *leaf;
        if (info->type)
            leaf = Tuple::MakeDataAddr(0x4fd, SymMakeUserVar(info->type));
        else
            leaf = MakeNull(tls_0.pointerType);
        PASS_LEAF(fits, tls_0.pointerType, leaf);
        PASS_LEAF(fits, g_103fa150, Tuple::MakeIntConst(g_103fa150, info->adjectives));
        if (info->object)
            leaf = Tuple::MakeUserAddr(info->object);
        else
            leaf = MakeNull(tls_0.pointerType);
        PASS_LEAF(fits, tls_0.pointerType, leaf);
        if (needsCode)
            WvmEhMakeComCall(SYM(g_103fa150, code), g_1001ac6c, Tuple::InsertAfter, entry);
        Tuple *value = fits->dst;
        Tuple *result = Tuple::MakeExcept(0x580, g_103fa150);
        Tuple::AppendSrc(result, value);
        Tuple::InsertListAfter(fits, result, 0);
    } else {
        // The handler registers the exception itself, and the filter only looks whether it was thrown again.
        t->handler->index = -1 - index;
        Tuple *start = tryInfo->end->prev;
        Tuple *body = t->next->next;
        SET_LINE(start);
        Tuple *enter = Tuple::MakeExcept(0x588, tls_0.pointerType);
        Tuple::InsertBefore(start, enter);
        Tuple *pointers = WvmEhMakeComCall(Tuple::MakeTmpReg(g_103fa150), g_1001ac90, Tuple::InsertAfter, enter);
        Tuple *call = WvmEhMakeCrtCall(Tuple::MakeTmpVar(g_103fa150), REGISTER_EXCEPTION, Tuple::InsertAfter, pointers);
        Tuple *copy = Tuple::MakeTmpUnary(0x50d, g_103fa150, pointers->dst, Tuple::InsertBefore, call);
        Tuple::AppendSrc(call, copy->dst);
        Tuple *record = Tuple::MakeTmpUnary(0x50d, tls_0.pointerType, SYM(tls_0.pointerType, storage),
                                            Tuple::InsertAfter, pointers);
        Tuple::AppendSrc(call, record->dst);
        Tuple::MakeUnary(0x510, g_103fa150, SYM(g_103fa150, rethrow), Tuple::MakeIntConst(g_103fa150, 0),
                         Tuple::InsertBefore, copy);
        SET_LINE(body);
        line = body->line;
        call = WvmEhMakeCrtCall(0, UNREGISTER_EXCEPTION, Tuple::InsertAfter, body);
        PASS_LEAF(call, tls_0.pointerType, SYM(tls_0.pointerType, storage));
        PASS_LEAF(call, g_103fa150, SYM(g_103fa150, rethrow));
        pointers = WvmEhMakeComCall(Tuple::MakeTmpReg(g_103fa150), g_1001ac90, Tuple::InsertAfter, entry);
        call = WvmEhMakeCrtCall(SYM(g_103fa150, rethrow), DETECT_RETHROW, Tuple::InsertAfter, pointers);
        PASS_LEAF(call, g_103fa150, pointers->dst);
        Tuple *value = call->dst;
        Tuple *result = Tuple::MakeExcept(0x580, g_103fa150);
        Tuple::AppendSrc(result, value);
        Tuple::InsertListAfter(call, result, 0);
        Tuple *compare = Tuple::MakeTmpCompare(0x53d, g_103fa150, SYM(g_103fa150, rethrow),
                                               Tuple::MakeIntConst(g_103fa150, 0), Tuple::InsertBefore, body);
        Tuple *skip = Tuple::MakeLabel(newlabel());
        Tuple::InsertAfter(compare, skip);
        Tuple *branch = Tuple::MakeBranch(0x546, 1, skip, compare->dst, compare, Tuple::InsertAfter, compare);
        Tuple::InsertAfter(branch, Tuple::MakeExcept(0x585, g_103fa154));
    }
    unsigned short number = (unsigned short)line;
    for (Tuple *at = filter->blocks->head->first; at != filter->blocks->tail->last->next; at = at->next)
        at->line = number;
}
