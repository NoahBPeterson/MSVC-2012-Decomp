// ehexcept.obj: the first pass over a function's exception handling: a record for each try, catch and finally, and
// the names of the labels that unwinding leaves through.
#include <string.h>
#include <intrin.h>
#include "context.h"
#pragma intrinsic(strlen)

class Tuple;
struct tagSYMLIST;
struct tagFUNC;
struct _eh_info;

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;                     // +4
    char field_8[0x2d];
    signed char storage;            // +0x35: 'G' and 'H' are the two kinds of unwinding label
    char field_36[5];
    int state;                      // +0x3b
};
#pragma pack(pop)
struct tagSYM {
    char field_0[0x18];
    Tuple *def;                     // +0x18
};
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
struct _catch_info {
    _catch_info *next;
    int field_4;
    unsigned char nested;           // +8: another try stands inside it
};
struct _finally_info { int isFault; };
struct _eh_try_info {
    _eh_try_info *next;             // +0: in the order they end
    _eh_try_info *stackNext;        // +4
    _eh_info *info;
    int number;                     // +0xc
    char field_10[0x14];
    _catch_info *lastCatch;         // +0x24
    Tuple *start;                   // +0x28
    char field_2c[0x14];
    _finally_info *finally;         // +0x40
    unsigned inFinally : 1;         // +0x44
    unsigned field_44_1 : 31;
};
struct EHAUX {
    _catch_info *handler;           // of a catch, before the pass: its variable
    tagSYMBOL *field_4;
    union { unsigned long catchFlags; _finally_info *finally; };
    int field_c;
    _eh_try_info *tryInfo;          // +0x10
    int field_14;
    int field_18;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;            // +0x20
    unsigned short field_22;
    union { tagSYM *sym; tagSYMBOL *symbol; int value; };
    int field_28;
    tagSYMBOL *label;               // +0x2c
    Tuple *src;
    Tuple *dst;
    int field_38;
    EHAUX *aux;                     // +0x3c
    int field_40;
    int field_44;
    unsigned short intrinNum;       // +0x48
    static void Remove(Tuple *, int);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeExcept(unsigned long, TupleType);
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // +0x1c
};
struct tagFLOWGRAPH { tagBLOCK *first; };
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;            // +8
    char field_c[0x3c];
    int firstLine;                  // +0x48
    char field_4c[0x98];
    unsigned flags;                 // +0xe4
    unsigned field_e8;
};
extern TupleType g_103fa54c;                        // the type of an int

void ComEHTryCatchFinallyTransform(tagFUNC *);
Tuple *move_na_unwind(Tuple *, Tuple **);
_eh_try_info *new_ehtry();
_eh_try_info *ehtry_pop();
_catch_info *new_catch(Tuple *, _eh_try_info *, unsigned long, tagSYMBOL *, tagSYMBOL *);
_finally_info *new_finally();
char *getmem(unsigned, unsigned);
extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *, unsigned, const char *, ...);

static __forceinline unsigned short LineOf(Tuple *t) { __assume(t != 0); return t->line; }
static __forceinline signed char StorageOf(tagSYMBOL *symbol) { signed char storage = symbol->storage; __assume(storage < 127); return storage; }
static __forceinline unsigned short IntrinOf(Tuple *t) { __assume(t != 0); return t->intrinNum; }
static __forceinline CContext *State() { CContext *s = &tlsContext; __assume(s != 0); return s; }
static __forceinline bool TransformsComEh()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->managed != 0;
}
static __forceinline char *FunctionName() { return tlsContext.func->symbol->name; }

// @ 0x100c5070 forced 0,1,4,5,6,7,8,9,10,11,12,13,63,64,65,35,36,37,38,39,40,41,60,61,62,14,21,22,23,24,25,26,27,33,34,15,16,19,20,49,42,28,29,43,45,46,48,50,53,2,3,18~,54,55,56,57,58,59,47,51,52,30,31,32,44/17; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; spill t875; frame align pad; spill _again$1; reg _line$1 edx
void preprocess_EH(tagFUNC *func, int again)
{
    Tuple *unwind = 0;
    func->flags |= 0x10000000;
    if ((func->field_e8 & 2) || ((func->flags & 0x800000) && TransformsComEh()))
        ComEHTryCatchFinallyTransform(func);
    for (int i = 0; i < 5; i++)
        State()->cxxEhTokens[i] = 0;
    tlsContext.openTries = 0;

    Tuple *next;
    for (Tuple *t = func->graph->first->first; t; t = next) {
        next = t->next;
        tlsContext.line = t->line;
        unsigned short line = LineOf(t);
        if (line)
            tlsContext.sourceLine = line + func->firstLine;
        switch (t->kind) {
        case 0x11:
            if (t->opcode == 0x547 && t->src->symbol->storage == 'G')
                next = move_na_unwind(t, &unwind);
            break;
        case 0x12:
            if (IntrinOf(t) == 0x328) {
                int i = 0;
                for (Tuple *src = t->src; src; src = src->next) {
                    Tuple *def = src->sym->def;
                    State()->cxxEhTokens[i++] = def->src->value;
                    Tuple::Remove(def, 0);
                }
                Tuple::Remove(t, 0);
            }
            break;
        case 0x14:
            if (!(func->flags & 0x800000))
                break;
            switch (t->opcode) {
            case 0x57d: {
                if (tlsContext.openTries && tlsContext.openTries->lastCatch)
                    tlsContext.openTries->lastCatch->nested = 1;
                _eh_try_info *info = new_ehtry();
                t->aux->tryInfo = info;
                info->start = t;
                info->stackNext = tlsContext.openTries;
                tlsContext.openTries = info;
                break;
            }
            case 0x57e: {
                EHAUX *aux = t->aux;
                _eh_try_info *info = tlsContext.openTries;
                aux->handler = new_catch(t, info, aux->catchFlags, aux->field_4, (tagSYMBOL *)aux->handler);
                t->aux->tryInfo = info;
                break;
            }
            case 0x57f: {
                _eh_try_info *info = ehtry_pop();
                _finally_info *finally = info->finally;
                if (finally) {
                    unsigned long opcode = finally->isFault ? 0x58c : 0x587;
                    Tuple *end = Tuple::MakeExcept(opcode, g_103fa54c);
                    end->aux = (EHAUX *)getmem(0, sizeof(EHAUX));
                    end->aux->tryInfo = info;
                    end->aux->finally = info->finally;
                    Tuple::InsertBefore(t, end);
                }
                t->aux->tryInfo = info;
                if (!tlsContext.tls_db38) {
                    tlsContext.tls_db20 = info;
                    _ReadWriteBarrier();    // keeps this store here; the original does not share it with the else
                    tlsContext.tls_db38 = info;
                } else {
                    tlsContext.tls_db20->next = info;
                    tlsContext.tls_db20 = info;
                }
                t->line = 0;
                break;
            }
            case 0x586:
            case 0x58b: {
                _eh_try_info *info = tlsContext.openTries;
                EHAUX *aux = t->aux;
                aux->finally = new_finally();
                info->finally = t->aux->finally;
                t->aux->finally->isFault = t->opcode == 0x58b;
                info->inFinally = 1;
                t->aux->tryInfo = info;
                break;
            }
            }
            break;
        case 0x17:
            if (!again)
                tlsContext.ehFlagInits = t;
            break;
        case 0x1a: {
            _eh_try_info *info = tlsContext.openTries;
            while (info && (info->lastCatch || (info->finally && info->inFinally)))
                info = info->stackNext;
            t->label->state = info ? info->number : -1;
            switch (StorageOf(t->label)) {
            case 'G': {
                unsigned size = strlen(FunctionName()) + 0x16;
                char *name = getmem(4, size);
                sprintf_s(name, size, "__unwind$%s$%d", FunctionName(), tlsContext.funcletCount++);
                t->label->name = name;
                break;
            }
            case 'H': {
                unsigned size = strlen(FunctionName()) + 0x16;
                char *name = getmem(4, size);
                sprintf_s(name, size, "__tryend$%s$%d", FunctionName(), tlsContext.funcletCount++);
                t->label->name = name;
                break;
            }
            }
            break;
        }
        }
    }
}
