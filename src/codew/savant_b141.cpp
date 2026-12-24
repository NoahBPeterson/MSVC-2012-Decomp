// build: ltcg
// The exception table of a method with C++ handlers (codew.obj) and a check of the uninitialised-variable warning
// (warn.obj).
struct tagFUNC;
struct tagSYMBOL;
struct tagCILMETASCOPE;
struct DATABUF;
struct tagSYM;

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
};
class Tuple {
public:
    char field_0[8];
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    char field_d[3];
    TupleType type;                                 // 0x10
    char field_14[4];
    long offset;                                    // 0x18: a label's offset in the code
    char field_1c[8];
    union { Tuple *field_24; tagSYM *sym; };        // 0x24
    char field_28[4];
    Tuple *label;                                   // 0x2c
    char field_30[4];
    Tuple *dst;                                     // 0x34
    static Tuple *FindUse(Tuple *t, Tuple **iterator);
};

// ---- codew.obj ----

struct EitTry {
    char field_0[0x34];
    Tuple *start;                                   // 0x34
    char field_38[4];
    Tuple *end;                                     // 0x3c
};
struct EitCatch {
    char field_0[0xc];
    tagSYMBOL *type;                                // 0x0c
    Tuple *start;                                   // 0x10
    char field_14[8];
    Tuple *end;                                     // 0x1c
    char field_20[4];
    Tuple *filter;                                  // 0x24
};
struct EitFinally {
    char field_0[4];
    Tuple *start;                                   // 0x04
    char field_8[4];
    Tuple *end;                                     // 0x0c
};
struct EitClause {
    EitCatch *handler;                              // none: a finally clause
    char field_4[4];
    EitFinally *finally;                            // 0x08
    char field_c[4];
    EitTry *guarded;                                // 0x10
};
// One clause: a record of the region, or three labels when separate is set.
struct EitEntry {
    union { EitClause *clause; Tuple *tryStart; };
    Tuple *handlerStart;
    Tuple *handlerEnd;
    int separate;
    EitEntry *next;
};

struct tagMOD {
    char field_0[0x2f4];
    char scope[4];                                  // 0x2f4: a tagCILMETASCOPE
};

// The part of the compiler's thread state that this file reads. One struct, because the file is linked by itself and the
// link gives every thread-local name the next 16 bytes.
struct ThreadState {
    char field_60[0x850 - 0x60];
    tagMOD *module;                                 // 0x850
    char field_854[0x1241c - 0x854];
    EitEntry *clauses;                              // 0x1241c
    char field_12420[4];
    unsigned clauseCount;                           // 0x12424
};
extern __declspec(thread) ThreadState tls_60;

unsigned long IMetaClassToken(tagCILMETASCOPE *scope, const unsigned short *name);
void WvmEmitEITHeader(unsigned count, DATABUF *buf);
void WvmEmitEITRecord(unsigned long kind, unsigned long tryStart, unsigned long tryEnd, unsigned long handlerStart,
                      unsigned long handlerEnd, unsigned long token, int isClass, tagSYMBOL *type, DATABUF *buf);

// As in labeloffset.cpp: the caller relies on edx being kept.
__declspec(noinline) long WvmCoGetLabelOffset(Tuple *tuple)
{
    Tuple *label;
    if (tuple->kind == 0x1a)
        label = tuple->label;
    else
        label = tuple->field_24;
    return label->offset;
}

static __forceinline unsigned long ClassToken()
{
    return IMetaClassToken((tagCILMETASCOPE *)tls_60.module->scope, (const unsigned short *)L"System.ClassReferenceNull");
}

// @ 0x100c4940 forced 0,1,2,3,4,5,6,7,8,9,10,12,11; counts entry=1000 bi@5.0=0:0:0 fill; speed off; reg _offset$1 ebx; reg _entry$1 edi; slot _tryEnd$1$2915 -28; slot _handlerEnd$1$2917 -4
void WvmEmitEITForEH(tagFUNC *, long offset, DATABUF *buf)
{
    WvmEmitEITHeader(tls_60.clauseCount, buf);
    offset += 12;
    for (EitEntry *entry = tls_60.clauses; entry; entry = entry->next) {
        unsigned long kind, tryStart, tryEnd, handlerStart, handlerEnd, token;
        int isClass;
        tagSYMBOL *type;
        if (entry->separate) {
            kind = 4;
            tryStart = WvmCoGetLabelOffset(entry->tryStart) - offset;
            tryEnd = WvmCoGetLabelOffset(entry->handlerStart) - offset;
            handlerStart = tryEnd;
            handlerEnd = WvmCoGetLabelOffset(entry->handlerEnd) - offset;
            token = ClassToken();
            type = 0;
            isClass = 1;
        } else {
            EitClause *clause = entry->clause;
            EitTry *guarded = clause->guarded;
            tryStart = WvmCoGetLabelOffset(guarded->start) - offset;
            EitCatch *handler = clause->handler;
            if (handler) {
                if (handler->filter) {
                    kind = 1;
                    token = handler->filter->label->offset - offset;
                    isClass = 0;
                    type = 0;
                } else {
                    token = 0;
                    kind = 0;
                    isClass = 1;
                    type = handler->type;
                }
                tryEnd = WvmCoGetLabelOffset(guarded->end) - offset;
                handlerStart = handler->start->offset - offset;
                handlerEnd = handler->end->label->offset - offset;
            } else {
                EitFinally *finally = clause->finally;
                token = ClassToken();
                kind = 2;
                type = 0;
                isClass = 1;
                tryEnd = finally->start->offset - offset;
                handlerStart = tryEnd;
                handlerEnd = finally->end->label->offset - offset;
            }
        }
        WvmEmitEITRecord(kind, tryStart, tryEnd, handlerStart, handlerEnd, token, isClass, type, buf);
    }
}

// ---- warn.obj ----

struct tagSYM {
    char field_0[0xc];
    tagSYM *root;                                   // 0x0c
    char field_10[8];
    Tuple *definition;                              // 0x18
    char field_1c[8];
    int size;                                       // 0x24
    int offset;                                     // 0x28
};

int WrnIsPackedBitfieldIntrin(Tuple *t);
int WrnIsMMIntrinProvidesDefOfArg(Tuple *t, Tuple *arg);

static __forceinline unsigned short SizeOf(Tuple *t)
{
    __assume(t != 0);
    return (unsigned short)t->type.bits & 0xfff;
}
static __forceinline int Overlap(tagSYM *a, tagSYM *b)
{
    if (a->root != b->root)
        return 0;
    return a == b || (a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

// Whether a use of a multimedia intrinsic's result before its definition is apparently legal.
// @ 0x100faa00 forced 0,1,7,9,10,22,3,4,5,6/8,21,23,24,2,11,12,15,16,17,25,26,13,18,19,20,27,28,29,30,31,14; counts entry=1000 bi@61.0=0:0:0 fill; speed off; reg _packed$1 ebx; reg _last$1 edi
int WrnIsMMIntrinApparentlyLegalUseBeforeDef(Tuple *t, Tuple *var)
{
    if (t->opcode == 0x50d || t->opcode == 0x524) {
        unsigned base = (t->type.bits >> 12) & 0x1f;
        if (base == 0xf || (base == 0xc && SizeOf(t) <= 16) || (base == 0xd && SizeOf(t) <= 16) ||
            (base == 0xe && SizeOf(t) <= 16)) {
            Tuple *argument;
            Tuple *use = Tuple::FindUse(t, &argument);
            if (use->kind == 0x12) {
                int packed = WrnIsPackedBitfieldIntrin(use);
                Tuple *last = use;
                Tuple *dst;
                for (;;) {
                    dst = last->dst;
                    if (!dst || !((1 << dst->kind) & 6) || !dst->sym->definition)
                        break;
                    last = Tuple::FindUse(last, 0);
                    if (WrnIsPackedBitfieldIntrin(use))
                        packed = 1;
                }
                if (packed && dst && dst->kind == 2 && Overlap(dst->sym, var->sym))
                    return 1;
                return WrnIsMMIntrinProvidesDefOfArg(use, argument) != 0;
            }
        }
    }
    return 0;
}
