// Turns the probes of an instrumented function into code, and writes what each of them counts to the program database.
#include "context.h"
struct tagSYMBOL;
struct tagPROBEINFO;
struct tagPOGOVALUETEMPLATE;

enum { KIND_CALL = 0x0e, KIND_RETURN = 0x0f, KIND_BRANCH = 0x11, KIND_VALUEOP = 0x13, KIND_PRAGMA = 0x14, KIND_LABEL = 0x1a };
enum { TUPLE_IS_INSTR = 1 };
enum { OP_PROBE = 0x58f };
enum _pogo_probe_type {
    PROBE_CALL = 0,
    PROBE_CALL_AFTER = 1,
    PROBE_ENTRY = 2,
    PROBE_EXCEPT_ENTRY = 3,
    PROBE_EXCEPT = 4,
    PROBE_MULTI = 5,
    PROBE_6 = 6,
    PROBE_7 = 7,
    PROBE_VALUE = 8,
    PROBE_SWITCH = 9,
    PROBE_VALUE_10 = 0xa,
    PROBE_PATH = 0xb,
    PROBE_COUNT = 0xc,
    PROBE_ASSIGNED = 0xd,       // a pair of counters, chosen by an assignment
    PROBE_ASSIGNED_AFTER = 0xe,
    PROBE_INFO_VALUE = 0x14,
    PROBE_INFO_VALUEOP = 0x15,
    PROBE_TYPES = 0x1c
};
enum POGO_VECTOR_ENUM {         // which of the runtime's helpers a probe calls
    PV_SIMPLE = 0,
    PV_ENTRY = 3,
    PV_VALUE = 6,
    PV_SWITCH = 9,
    PV_VALUE_10 = 0xc,
    PV_EXCEPT_ENTRY = 0x15
};
enum POGO_PROBE_FLAVORS { PPF_1 = 1 };
enum { WRITE_AFTER = 0x20000000, WRITE_SHARED = 0x40000000, WRITE_SWITCH = 0x40000000 };

class Tuple {
public:
    void *vtable;
    Tuple *next;                                        // 0x4
    int opcode;                                         // 0x8
    unsigned char kind;                                 // 0xc
    unsigned char flags;                                // 0xd
    char field_e[0x20 - 0xe];
    unsigned short line;                                // 0x20
    char field_22[6];
    tagPROBEINFO *probe;                                // 0x28

    static void Remove(Tuple *t, int how);
};
enum { PROBE_NEEDS_CODE = 1, PROBE_ONCE = 4 };
struct tagPROBEINFO {
    int field_0;
    int kind;                                           // 0x4   _pogo_probe_type
    unsigned id;                                        // 0x8
    int field_c;
    unsigned long counter;                              // 0x10
    int field_14;
    union {
        int flags;                                      // 0x18
        Tuple *selector;                                //       of a pair of counters
    };
    Tuple *first;                                       // 0x1c
    Tuple *second;                                      // 0x20
    unsigned secondId;                                  // 0x24
    unsigned long secondCounter;                        // 0x28
};
struct tagPOGOVALUEPROBE {
    int field_0[8];
    tagPOGOVALUETEMPLATE *values;                       // 0x20
};
struct ProbeList {
    ProbeList *next;
    Tuple *probe;
};
struct tagPOGOBRANCHINFO {
    tagPOGOBRANCHINFO *next;
    int id;                                             // 0x4
    int site;                                           // 0x8
    int status;                                         // 0xc
    int type;                                           // 0x10
    int field_14;
};
struct tagPOGOCALLSITE {
    int field_0[6];
    tagPOGOBRANCHINFO **branches;                       // 0x18
    int field_1c[5];
    unsigned short ownIdCount;                          // 0x30
    unsigned short field_32;
    unsigned short branchListCount;                     // 0x34
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x0
    int field_4;
    tagFLOWGRAPH *graph;                                // 0x8
    int field_c[0xf];
    unsigned firstLine;                                 // 0x48
};

#define IMPORT extern "C" __declspec(dllimport)
IMPORT unsigned long __stdcall PogoDbAllocEntryProbeId();
IMPORT unsigned long __stdcall PogoDbAllocSimpleProbeId();
IMPORT unsigned long __stdcall PogoDbAllocValueProbeId();
IMPORT void __stdcall PogoDbInitOffsetAllocation(int);
IMPORT unsigned long __stdcall PogoDbValueProbeOffset();
IMPORT void __stdcall PogoDbWriteBranchInfo(unsigned short id, unsigned short site, unsigned char type,
                                            unsigned short status, int);
IMPORT void __stdcall PogoDbWriteBranchInfoEnd();
IMPORT void __stdcall PogoDbWriteBranchInfoStart();
IMPORT void __stdcall PogoDbWriteProbeInfoEnd();
IMPORT void __stdcall PogoDbWriteProbeInfoStart();
IMPORT void __stdcall PogoDbWriteSimpleProbeInfo(unsigned line, unsigned id, unsigned long counter, unsigned long);
IMPORT void __stdcall PogoDbWriteValueProbeInfo(unsigned line, unsigned id, unsigned long counter, unsigned values,
                                                unsigned long);

char *getmem(unsigned pool, unsigned size);
unsigned long PogoLineNumber(tagFUNC *, Tuple *);
void PogoMdLowerMultiProbe(Tuple *, Tuple *, unsigned counter);
void PogoMdLowerPathProbe(tagFUNC *, Tuple *);
void PogoMdLowerProbe(Tuple *, Tuple *value, tagPOGOVALUETEMPLATE *, POGO_VECTOR_ENUM);
Tuple *PogoMdLowerValueProbe(Tuple *, Tuple *, POGO_VECTOR_ENUM);
POGO_PROBE_FLAVORS PogoProbeFlavorEntry(tagSYMBOL *);
tagPOGOVALUEPROBE *PogoSwLookupSwitch(unsigned id);
void PogoWriteFunctionInfo(tagFUNC *, long entryCounter, int);

static __forceinline unsigned short Read_line(Tuple *t)
{
    unsigned short line = t->line;
    __assume(line <= 0xffff);
    return line;
}
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    ((unsigned &)tlsContext.line) = Read_line(t);
    if (Read_line(t))
        ((unsigned &)tlsContext.sourceLine) = Read_line(t) + func->firstLine;
}
static __forceinline int IsKindIn(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline tagPROBEINFO *Probe(Tuple *t)
{
    __assume(t != 0);
    return t->probe;
}

static __forceinline int IsProbe(Tuple *t)
{
    return t->kind == KIND_PRAGMA && t->opcode == OP_PROBE;
}

// @ 0x10204dd0 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?PogoMdLowerPathProbe@@YIXPAUtagFUNC@@PAVTuple@@@Z dead=0; conv ?PogoMdLowerValueProbe@@YIPAVTuple@@PAV1@0W4POGO_VECTOR_ENUM@@@Z dead=2; frame align pad; csplit _next$1; slot _values$1$4286 -8; slot _entry$1$4284 -24; slot _next$1$4269 -24; slot _entryCounter$1$4259 -28; slot _flavor$1$4264 -36; slot _written$1$4265 -44; slot _value$1$4287 -12; reg s1507 edx; reg t1299 edx; reg _value$1 edx
void PogoLowerProbeTuples(tagFUNC *func)
{
    unsigned long entryCounter = 0;
    int *shared = (int *)getmem(8, tlsContext.callsite->ownIdCount * 4);
    int *written = (int *)getmem(8, tlsContext.callsite->ownIdCount * 4);
    PogoLineNumber(func, 0);
    int flavor = PogoProbeFlavorEntry(func->symbol) == PPF_1;
    int firstVector = 0;
    if (flavor)
        firstVector = 1;
    PogoDbInitOffsetAllocation(flavor);

    ProbeList *heads[PROBE_TYPES];
    ProbeList *tails[PROBE_TYPES];
    for (int i = 0; i < PROBE_TYPES; ++i)
        heads[i] = 0;
    for (int i = 0; i < PROBE_TYPES; ++i)
        tails[i] = 0;
    Tuple *previous = 0;
    int codeBetween = 0;
    Tuple *last = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->first->next; t != last; t = next) {
        unsigned char kind = t->kind;
        next = t->next;
        if (IsProbe(t)) {
            SetLine(func, t);
            switch (t->probe->kind) {
            case PROBE_ENTRY:
            case PROBE_EXCEPT_ENTRY:
                if (!entryCounter)
                    entryCounter = PogoDbAllocEntryProbeId();
                t->probe->counter = entryCounter;
                break;
            case PROBE_CALL:
            case PROBE_CALL_AFTER:
            case PROBE_EXCEPT:
                if (t->probe->flags & PROBE_NEEDS_CODE)
                    previous = codeBetween ? 0 : previous;
                if (previous) {
                    t->probe->counter = previous->probe->counter;
                    shared[t->probe->id] = 1;
                } else if (!t->probe->counter) {
                    t->probe->counter = PogoDbAllocSimpleProbeId();
                }
                break;
            case PROBE_ASSIGNED:
            case PROBE_ASSIGNED_AFTER:
                t->probe->counter = PogoDbAllocSimpleProbeId();
                t->probe->secondCounter = PogoDbAllocSimpleProbeId();
                PogoMdLowerMultiProbe(t->probe->selector, t->probe->first, t->probe->counter);
                PogoMdLowerMultiProbe(t->probe->selector, t->probe->second, t->probe->secondCounter);
                break;
            case PROBE_VALUE:
            case PROBE_SWITCH:
            case PROBE_VALUE_10:
                t->probe->counter = PogoDbAllocValueProbeId();
                break;
            case PROBE_MULTI:
                Tuple::Remove(t, 0);
                continue;
            case PROBE_PATH:
                PogoMdLowerPathProbe(func, t);
                Tuple::Remove(t, 0);
                continue;
            }
            switch (t->probe->kind) {
            case PROBE_CALL:
            case PROBE_CALL_AFTER:
            case PROBE_EXCEPT:
                previous = t;
                break;
            case PROBE_ENTRY:
            case PROBE_EXCEPT_ENTRY:
            case PROBE_VALUE:
            case PROBE_SWITCH:
            case PROBE_VALUE_10:
            case PROBE_ASSIGNED:
            case PROBE_ASSIGNED_AFTER:
                previous = 0;
                break;
            }
            ProbeList *entry = (ProbeList *)getmem(8, sizeof(ProbeList));
            entry->probe = t;
            entry->next = 0;
            int type = t->probe->kind;
            if (tails[type])
                tails[type]->next = entry;
            else
                heads[type] = entry;
            tails[type] = entry;
            codeBetween = 0;
        } else if (kind == KIND_CALL || IsKindIn(kind, 1 << KIND_BRANCH | 1 << KIND_VALUEOP) || kind == KIND_LABEL
                   || kind == KIND_RETURN) {
            previous = 0;
        } else if (t->flags & TUPLE_IS_INSTR) {
            codeBetween = 1;
        }
    }

    PogoDbWriteProbeInfoStart();
    for (unsigned type = 0; type < PROBE_TYPES; ++type) {
        if (type == PROBE_CALL || type == PROBE_CALL_AFTER || type == PROBE_EXCEPT || type == PROBE_ASSIGNED
            || type == PROBE_ASSIGNED_AFTER) {
            for (ProbeList *entry = heads[type]; entry; entry = entry->next) {
                Tuple *t = entry->probe;
                if ((type == PROBE_CALL || type == PROBE_CALL_AFTER || type == PROBE_EXCEPT) && (Probe(t)->flags & PROBE_ONCE)) {
                    if (written[Probe(t)->id])
                        continue;
                    written[Probe(t)->id] = 1;
                }
                unsigned long how = 0;
                if (shared[t->probe->id])
                    how = WRITE_SHARED;
                if (type == PROBE_CALL_AFTER || type == PROBE_ASSIGNED_AFTER)
                    how |= WRITE_AFTER;
                unsigned long line = PogoLineNumber(func, t);
                if (type == PROBE_CALL || type == PROBE_CALL_AFTER || type == PROBE_EXCEPT) {
                    PogoDbWriteSimpleProbeInfo((unsigned short)line, (unsigned short)t->probe->id, t->probe->counter, how);
                } else {
                    PogoDbWriteSimpleProbeInfo((unsigned short)line, (unsigned short)t->probe->id, t->probe->counter, how);
                    PogoDbWriteSimpleProbeInfo((unsigned short)line, (unsigned short)t->probe->secondId,
                                               t->probe->secondCounter, how);
                }
            }
        }
    }
    for (unsigned type = 0; type < PROBE_TYPES; ++type) {
        if (type == PROBE_VALUE || type == PROBE_SWITCH || type == PROBE_VALUE_10 || type == PROBE_INFO_VALUE
            || type == PROBE_INFO_VALUEOP) {
            for (ProbeList *entry = heads[type]; entry; entry = entry->next) {
                Tuple *t = entry->probe;
                if (flavor)
                    t->probe->counter += PogoDbValueProbeOffset();
                unsigned long how = 0;
                if (type == PROBE_SWITCH)
                    how = WRITE_SWITCH;
                unsigned long line = PogoLineNumber(func, t);
                PogoDbWriteValueProbeInfo((unsigned short)line, (unsigned short)t->probe->id,
                                          t->probe->counter, (unsigned short)t->probe->flags, how);
            }
        }
    }
    PogoDbWriteProbeInfoEnd();

    for (unsigned type = 0; type < PROBE_TYPES; ++type) {
        for (ProbeList *entry = heads[type]; entry; entry = entry->next) {
            Tuple *probe = entry->probe;
            SetLine(func, probe);
            tagPOGOVALUETEMPLATE *values = 0;
            Tuple *value = 0;
            int vector;
            switch (type) {
            case PROBE_CALL:
            case PROBE_CALL_AFTER:
            case PROBE_EXCEPT: {
                if (shared[Probe(probe)->id] || flavor && !Probe(probe)->id)
                    continue;
                vector = PV_SIMPLE;
                break;
            }
            case PROBE_ENTRY:
                vector = PV_ENTRY;
                break;
            case PROBE_EXCEPT_ENTRY:
                vector = PV_EXCEPT_ENTRY;
                break;
            case PROBE_6:
                continue;
            default:
                if (type <= PROBE_VALUE_10) {
                    switch (type) {
                    case PROBE_VALUE:
                        vector = PV_VALUE;
                        break;
                    case PROBE_SWITCH:
                        values = PogoSwLookupSwitch(probe->probe->id)->values;
                        vector = PV_SWITCH;
                        break;
                    default:
                        vector = PV_VALUE_10;
                        break;
                    }
                    value = PogoMdLowerValueProbe(probe, probe, (POGO_VECTOR_ENUM)vector);
                } else {
                    vector = PV_SIMPLE;
                }
                break;
            }
            PogoMdLowerProbe(probe, value, values, (POGO_VECTOR_ENUM)(firstVector + vector));
        }
    }

    PogoDbWriteBranchInfoStart();
    for (unsigned i = 0; i < tlsContext.callsite->branchListCount; ++i) {
        for (tagPOGOBRANCHINFO *info = tlsContext.callsite->branches[i]; info; info = info->next)
            PogoDbWriteBranchInfo((unsigned short)info->id, (unsigned short)info->site, (unsigned char)info->type,
                                  (unsigned short)info->status, info->field_14);
    }
    PogoDbWriteBranchInfoEnd();
    PogoWriteFunctionInfo(func, entryCounter, flavor);
    for (unsigned type = 0; type < PROBE_TYPES; ++type) {
        for (ProbeList *entry = heads[type]; entry; entry = entry->next)
            Tuple::Remove(entry->probe, 0);
    }
}
