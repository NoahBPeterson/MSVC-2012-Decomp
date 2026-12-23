// Final flow graph records for the profile database.
struct tagBLOCK;
class Tuple;
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;
    char field_8[0x33];
    unsigned flags;
    char field_3f[0x6b];
    tagSYMBOL *target;
    unsigned char field_ae;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x23];
    Tuple *value;
    char field_30[7];
    Tuple *label;
};
#pragma pack(pop)
struct tagPROBEINFO {
    int field_0, kind;
    unsigned id;
    int field_c, field_10;
    union {
        int field_14;
        struct { unsigned char condition, field_15; unsigned short : 11; unsigned short inverted : 1; };
    };
    char field_18[12];
    unsigned field_24;
    char field_28[0x21];
    unsigned char field_49;
};
class Tuple {
public:
    int field_0;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    unsigned short field_e;
    unsigned type;
    int field_14;
    Tuple *prev;
    int field_1c;
    unsigned short line, field_22;
    tagSYM *sym;
    union { tagBLOCK *block; tagPROBEINFO *probe; };
    int field_2c;
    Tuple *src, *dst;
    int field_38;
    Tuple *field_3c;

    static int HasBranchLabel(Tuple *);
    static Tuple *FindPrev(Tuple *, unsigned char);
    static tagSYMBOL *GetCallFeSym(Tuple *);
};
struct tagARC {
    char field_0[12];
    tagBLOCK *target;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    int field_8;
    tagARC *successors;
    char field_10[12];
    Tuple *first, *last;
    char field_24[0x94];
    int number;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC { tagSYMBOL *sym; int field_4; tagFLOWGRAPH *graph; };
struct SwitchCase {
    SwitchCase *next;
    int field_4, value;
    char field_c[12];
    Tuple *target;
};
struct tagPOGOVALUEPROBE { char field_0[0x18]; SwitchCase *cases; };
enum POGOBRANCHSTATUS { StatusUnknown };
enum POGO_PROBE_FLAVORS { FlavorDefault };
int FuncHasScopeExitFlow(tagFUNC *);
int FgFixScopeGotoFlow(tagFUNC *);
void PogoFgPrepFinalFG(tagFUNC *);
POGO_PROBE_FLAVORS PogoProbeFlavorEntry(tagSYMBOL *);
POGOBRANCHSTATUS PogoGetBranchStatus(tagPROBEINFO *);
tagPOGOVALUEPROBE *PogoSwLookupSwitch(unsigned);
Tuple *FgGetLastTuple(tagBLOCK *);
extern int PogoNoMDSThunks;
extern char g_1003c8d0[];
extern unsigned short g_1003c878[];
__declspec(noreturn) void assert(const unsigned short *, int);
struct ProbeCost { int entry, exit; };
extern ProbeCost PogoProbeFlavorInstInstr[];
extern "C" {
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphStart();
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphNode(int, int, int, int, int, int);
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphSwitch(unsigned, int, int, int, int);
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphSwitchData(int, int);
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphDummy();
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphCond(unsigned, int, int, int, int, int);
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphUncond(int);
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphReturn();
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphFallThrough();
__declspec(dllimport) unsigned long __stdcall PogoDbLookupFunctionRef(const char *, unsigned, unsigned);
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphCall(unsigned, int, int, int);
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphEnd(int, int);
}

static __forceinline bool isConditional(Tuple *t)
{
    unsigned op = t->opcode;
    return t->field_3c || op == 0x54d ||
        (op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af);
}

// @ 0x1020f010 open 88% frame: group counters and switch cursor spills differ
void __fastcall PogoFgWriteFinalFG(tagFUNC *func)
{
    if (FuncHasScopeExitFlow(func))
        FgFixScopeGotoFlow(func);
    PogoFgPrepFinalFG(func);
    PogoDbWriteFlowGraphStart();
    tagBLOCK *next = func->graph->first->next;
    while (next->number == -3)
        next = next->next;
    int previous = 0, maxExit = 0, totalEntry = 0;
    while (next != func->graph->last) {
        tagBLOCK *b = next;
        next = b->next;
        int after = 0, before = 0, instructions = 0;
        int exit = 0, entry = 0, calls = 0;
        Tuple *sw = 0;
        int low = 0xffff, high = 0;
        tagBLOCK *stop = next;
        while (next->next && next->number < -1)
            next = next->next;
        if (stop->number != -3)
            stop = next;
        Tuple *end = stop->first->prev->next;
        Tuple *following;
        for (Tuple *t = b->first; t != end; t = following) {
            following = t->next;
            unsigned char kind = t->kind;
            if (((1u << kind) & 0xaffff000) && t->line) {
                if (low >= t->line)
                    low = t->line;
                if (high <= t->line)
                    high = t->line;
            }
            if ((t->flags & 1) && !(kind == 0x14 && t->opcode == 0x58f)) {
                if (!entry)
                    ++before;
                if (exit)
                    ++after;
                ++instructions;
                if (kind == 0xe) {
                    if (t->probe && t->probe->kind != 4 && t->probe->id)
                        ++calls;
                } else if (kind == 0x14 && t->probe)
                    ++calls;
            } else if (kind == 0x14 && t->opcode == 0x58f) {
                if (t->probe->kind == 9) {
                    Tuple *src = t->src;
                    if (src->kind == 7)
                        continue;
                    if (src->kind == 1 && src->sym->kind == 0xd && src->sym->value->kind == 7)
                        continue;
                    sw = t;
                } else if (t->probe->kind == 4)
                    ++calls;
            } else if (kind == 0x16) {
                switch (t->opcode) {
                case 0x595: entry = 1; break;
                case 0x597: exit = 1; break;
                }
            }
        }
        if (!sw) {
            Tuple *last = b->last->prev;
            if (last->opcode == 0x550 ||
                (last->kind == 0x11 && !isConditional(last) && !Tuple::HasBranchLabel(last)))
                continue;
        }
        if (low == 0xffff)
            low = high = previous;
        else
            previous = high;
        if (entry) {
            instructions -= before;
            before -= PogoProbeFlavorInstInstr[PogoProbeFlavorEntry(func->sym)].entry;
            if (before > 0)
                totalEntry += before;
        }
        if (exit) {
            instructions -= after;
            after -= PogoProbeFlavorInstInstr[PogoProbeFlavorEntry(func->sym)].exit;
            if (after > 0 && after >= maxExit)
                maxExit = after;
        }
        PogoDbWriteFlowGraphNode(b->number, low, high, instructions, calls, 0);

        int caseCount = 0;
        if (sw) {
            SwitchCase *head = PogoSwLookupSwitch(sw->probe->id)->cases;
            Tuple *def = head->target ? Tuple::FindPrev(head->target, 0x19) : 0;
            SwitchCase *cases = head->next;
            for (SwitchCase *c = cases; c; c = c->next) {
                Tuple *target = c->target;
                if (target) {
                    do {
                        target = target->prev;
                        if (target->kind == 0x19)
                            break;
                        if (target->kind == 0x14 && target->opcode == 0x58f &&
                            (target->probe->kind == 9 ||
                             (target->probe->kind == 5 && target->probe->id != sw->probe->id)))
                            break;
                    } while (true);
                    if (target->kind != 0x19)
                        continue;
                    c->target = target;
                }
                ++caseCount;
            }
            if (caseCount) {
                tagPROBEINFO *probe = sw->probe;
                PogoDbWriteFlowGraphSwitch(probe->id, (sw->type & 0x1f000) == 0x1000,
                                           def ? def->block->number : -1, caseCount, probe->field_24 & 1);
                for (SwitchCase *c = cases; c; c = c->next) {
                    if (!c->target)
                        PogoDbWriteFlowGraphSwitchData(c->value, -1);
                    else if (c->target->kind == 0x19)
                        PogoDbWriteFlowGraphSwitchData(c->value, c->target->block->number);
                }
            }
        }

        if (!caseCount) {
            tagBLOCK *tail = stop->prev;
            Tuple *last = FgGetLastTuple(tail);
            while (!(last->flags & 1) && last->kind != 0x1a && last->kind != 0x19)
                last = last->prev;
            if (last->kind == 0x11 && isConditional(last) && last->opcode != 0x54d) {
                tagPROBEINFO *probe = last->probe;
                int form = probe->field_10;
                if (form <= 2)
                    PogoDbWriteFlowGraphCond(probe->id, probe->condition, form,
                                            PogoGetBranchStatus(probe), last->src->sym->label->block->number,
                                            probe->inverted);
                else if (form == 3)
                    PogoDbWriteFlowGraphFallThrough();
                else
                    PogoDbWriteFlowGraphDummy();
            } else if (last->kind == 0xf || last->opcode == 0x54e) {
                PogoDbWriteFlowGraphReturn();
            } else if (last->kind == 0x11 && !isConditional(last)) {
                tagBLOCK *target = tail->successors->target;
                while (target->number < -1) {
                    target = target->next;
                    if (!target)
                        assert(g_1003c878, 0x2c1);
                }
                PogoDbWriteFlowGraphUncond(target->number);
            } else if (last->opcode == 0x551) {
                if (last->field_3c)
                    PogoDbWriteFlowGraphUncond(last->field_3c->block->number);
                else
                    PogoDbWriteFlowGraphReturn();
            } else
                PogoDbWriteFlowGraphFallThrough();
        }

        if (calls) {
            Tuple *last = next->first->prev;
            for (Tuple *t = b->first; t != last->next; t = t->next) {
                if (t->kind == 0xe && t->probe && t->probe->kind == 4)
                    continue;
                if (t->kind == 0xe) {
                    tagPROBEINFO *probe = t->probe;
                    if (!probe || !probe->id)
                        continue;
                    unsigned flags = 0;
                    tagSYMBOL *sym = Tuple::GetCallFeSym(t);
                    char *name;
                    if (!sym)
                        name = g_1003c8d0;
                    else {
                        if (probe->field_49 & 0x10)
                            flags = 0x40000000;
                        else if (sym->flags & 0x8000) {
                            if (!PogoNoMDSThunks && (sym->field_ae & 0x10))
                                sym = sym->target;
                            if ((sym->flags & 0x1e0) == 0x60)
                                flags = 0x80000000;
                        }
                        name = sym->name;
                    }
                    unsigned long ref = PogoDbLookupFunctionRef(name, (probe->field_49 >> 2) & 1, flags);
                    PogoDbWriteFlowGraphCall(probe->id, probe->field_10, ref, probe->field_14);
                } else if (t->kind == 0x14 && (t->opcode == 0x58f ? t->probe->kind == 4 : t->probe != 0))
                    PogoDbWriteFlowGraphCall(t->probe->id, -1, -1, 0);
            }
        }
    }
    PogoDbWriteFlowGraphEnd(totalEntry, maxExit);
}
