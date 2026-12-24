// build: /GS
// Listing one instruction: its bytes, its text and, after a branch, how often the profile saw it taken.
struct tagFUNC;
struct tagSYMBOL;
struct DATABUF;

struct TagModule {
    char field_0[0x394];
    unsigned char listing : 1, : 1, bytes : 1;  // +0x394
};

struct BranchCounts {
    char field_0[0x16];
    unsigned char flags;                        // +0x16, 0x10: the counts are there
    char field_17[9];
    unsigned __int64 taken;                     // +0x20
    unsigned __int64 notTaken;                  // +0x28
};

class Tuple {
public:
    int field_0;
    Tuple *next;                                // +4
    unsigned opcode;                            // +8
    unsigned char kind;                         // +0xc
    char field_d[0x1b];
    BranchCounts *counts;                       // +0x28
    char field_2c[0x10];
    void *condition;                            // +0x3c
};

struct ListFuncTable {
    char field_0[0x14];
    void (__fastcall *text)(Tuple *, char *, int);          // +0x14
    void (__fastcall *bytes)(long, int, char *);            // +0x18
};

int __cdecl LiPrint(const char *format, ...);
void LiSetColumn(int column);
void LiStartComment();
int decode(tagFUNC *f, Tuple *t, char *buffer, long offset, int, tagSYMBOL *, DATABUF *);
int WvmDecode(Tuple *t, char *buffer, long offset, int, DATABUF *);
int WvmMdPrintInstr(Tuple *t, long *offset);
int LiMdPrintValidInstr(Tuple *t, Tuple *last, char *buffer);

extern const __int64 Opcode_dope[];
extern const char szNewline[];

struct ThreadState {
    char field_8[0x848];
    TagModule *module;                          // +0x850
    char field_854[0x904c];
    int column;                                 // +0x98a0
    ListFuncTable *functions;                   // +0x98a4
    char field_98a8[0x6e94];
    int listLevel;                              // +0x1073c
    char field_10740[0x1cb4];
    int isWvm;                                  // +0x123f4
};
extern __declspec(thread) ThreadState tls_8;

// Every read through this accessor stays a read of its own.
static __forceinline ThreadState *State() { ThreadState *state = &tls_8; __assume(state != 0); return state; }

static __forceinline void NewLine()
{
    State()->column = 0;
    LiPrint(szNewline);
}

static __forceinline int Decode(tagFUNC *f, Tuple *t, char *buffer, long *offset, int length)
{
    if (State()->isWvm)
        return WvmDecode(t, buffer + length, *offset + length, 0, 0);
    return decode(f, t, buffer + length, *offset + length, 0, 0, 0);
}

static __forceinline int IsBranch(Tuple *t)
{
    return t->kind == 0x11
        && (t->condition || t->opcode == 0x54d
            || t->opcode > 0x5bb && t->opcode < 0x71d && t->opcode != 0x627 && t->opcode != 0x63f
               && t->opcode != 0x6ae && t->opcode != 0x6af);
}

// Is t listed as one with the instruction after it? (Opcode_dope 0x100; that these are prefixes is a guess.) The test
// has to be a helper: written in the loop's condition, the compiler copies it to the loop's end.
static __forceinline int IsPrefix(Tuple *t) { return (Opcode_dope[t->opcode] & 0x100) != 0; }

// @ 0x101cfb10 forced conv ?decode@@YIHPAUtagFUNC@@PAVTuple@@PADJHPAUtagSYMBOL@@PAUDATABUF@@@Z dead=0; conv ?WvmMdPrintInstr@@YIHPAVTuple@@PAJ@Z dead=1; conv ?LiMdPrintValidInstr@@YIHPAVTuple@@0PAD@Z dead=2; frame align pad
Tuple *LiPrintInstr(tagFUNC *f, Tuple *t, long *offset)
{
    char buffer[0x40];
    Tuple *last = t;
    switch (t->opcode) {
    case 0x517:
    case 0x54e:
    case 0x58f:
        return t;
    }
    int length = 0;
    if (State()->module->listing) {
        if (!State()->isWvm) {
            while (IsPrefix(last)) {
                length += Decode(f, last, buffer, offset, length);
                last = last->next;
            }
        }
        length += Decode(f, last, buffer, offset, length);
        if (State()->module->bytes) {
            State()->functions->bytes(*offset, length, buffer);
            LiSetColumn(0x18);
        }
        *offset += length;
    } else {
        LiSetColumn(8);
    }
    if (State()->isWvm)
        WvmMdPrintInstr(t, offset);
    else if (!LiMdPrintValidInstr(t, last, buffer))
        return last;
    State()->functions->text(t, buffer, length);
    NewLine();
    if (State()->listLevel == 2 && IsBranch(t)) {
        BranchCounts *counts = t->counts;
        if (counts && (counts->flags & 0x10)) {
            unsigned __int64 total = counts->taken + counts->notTaken;
            LiStartComment();
            if (total)
                State()->column += LiPrint("\t\ttaken %I64u(%u%%), not-taken %I64u(%u%%)",
                                           counts->taken, (unsigned)(counts->taken * 100 / total),
                                           counts->notTaken, (unsigned)(counts->notTaken * 100 / total));
            else
                State()->column += LiPrint("\t\ttaken %I64u, not-taken %I64u", counts->taken, counts->notTaken);
            NewLine();
        }
    }
    return last;
}
