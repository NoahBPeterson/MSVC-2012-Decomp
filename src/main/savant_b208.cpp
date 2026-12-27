// build: /GS /Zc:wchar_t-
// Functions of c2.dll reconstructed from its code.
//
// dop2_EncodeAndRelated (main.obj): the passes that encode a function's flow graph and those that follow them.
// namestring2 (p2symtab.obj): the decorated name a symbol is written under.
// LtcgProcessSection (ltcg.obj): the ".cil$" sections of a CLR object, handed to the module state.

#include <string.h>
#include <malloc.h>

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
template <size_t N> int sprintf_s(char (&buffer)[N], const char *format, ...);

struct tagCALLGRAPHNODE;
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
struct tagFUNC;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    char *name;             // 0x04
    char field_8[0x18];
    unsigned field_20;      // 0x20
    char field_24[4];
    unsigned hash;          // 0x28
    char field_2c[8];
    unsigned char field_34; // 0x34: what kind of symbol this is
    unsigned char field_35; // 0x35
    unsigned char field_36; // 0x36
    char field_37[8];
    unsigned char field_3f; // 0x3f
    char field_40[3];
    unsigned long field_43; // 0x43: the name id
    unsigned short field_47; // 0x47
    char field_49;
    unsigned long field_4a; // 0x4a
    char field_4e[0x15];
    char field_63;          // 0x63
};
#pragma pack(pop)

struct tagFUNC {
    tagSYMBOL *symbol;      // 0x00
    char field_4[0xe0];
    unsigned flags;         // 0xe4
};

struct tagILMAP {
    char *cur;              // 0x00: where the reader stands
    char *start;            // 0x04
    int end;                // 0x08
};

struct tagMOD {
    char field_0[0x254];
    tagFILEMAPLIST *files;  // 0x254
    tagOBJMAPLIST *objects;  // 0x258
    tagILMAP maps[7];       // 0x25c: one IL stream per .cil$ section kind
    char field_2b0[0x388 - 0x2b0];
    unsigned flags_388;     // 0x388
    unsigned field_38c;     // 0x38c
    char field_390[4];
    unsigned flags_394;     // 0x394
};

// The compiler's thread block.
struct tagThread {
    char field_0[0x850];
    tagMOD *module;         // 0x850
    char field_854[0xdcbc - 0x854];
    int dcbc;               // 0xdcbc
    char field_dcc0[0xdcf4 - 0xdcc0];
    int dcf4;               // 0xdcf4
    char field_dcf8[0xdd00 - 0xdcf8];
    int dd00;               // 0xdd00
    char field_dd04[0x1073c - 0xdd04];
    volatile int phase;     // 0x1073c: the pogo pass selector
    char field_10740[0x123f4 - 0x10740];
    int field_123f4;        // 0x123f4
};
extern __declspec(thread) tagThread tls_0;

// The same block from offset 8, where the module pointer is a member at 0x848.
struct tagThread8 {
    char field_0[0x848];
    tagMOD *module;         // 0x848
    char field_84c[0x2870 - 0x84c];
    char name[0x1020];      // 0x2870: the name being built
    char field_3890[0xdcc4 - 0x3890];
    tagFUNC *func;          // 0xdcc4: the current function
    char field_dcc8[0xf700 - 0xdcc8];
    unsigned nextNameId;    // 0xf700
};
extern __declspec(thread) tagThread8 tls_8;

extern volatile long AbortInProgress;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> FcvtcilLoadingPch;
extern AccessControlled<int, ValidateNoWorkerWrite> Argc;
extern AccessControlled<unsigned short **, ValidateNoWorkerWrite> Argv;

extern "C" void __fastcall ExitPass(unsigned long);

// ---- dop2_EncodeAndRelated ----
void __fastcall PogoMarkHotColdLabels(tagFUNC *);
void __fastcall PogoLowerProbes(tagFUNC *);
void __fastcall PogoRecordDynInstr(tagFUNC *);
void __fastcall PogoMdFixFalseEpilogues(tagFUNC *);
void __fastcall RgnDeadRegionElimination(tagFUNC *);
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *, bool = false);
void __fastcall EhSetEhStates(tagFUNC *);
void __fastcall RgnMdFindFunclets(tagFUNC *);
enum FG_MERGE_ENUM { FG_MERGE_0 = 0, FG_MERGE_2 = 2 };
void __fastcall FgDoLateFlowOpts(tagFUNC *, FG_MERGE_ENUM);
void __fastcall RgnMdPadEh(tagFUNC *);
void __fastcall FgLowerSwitches(tagFUNC *);
void __fastcall MdmInsertProfileCode(tagFUNC *);
void __fastcall MscRecordInterProcRegInfo(tagFUNC *);
void __fastcall MdmEnsureNotIllegalEnd(tagFUNC *);
void __fastcall EncEmitFunc(tagFUNC *);

// @ 0x1011b150 forced 0,1,5,6,25,33,35,37,41,46,48,50,51,53,55,42,43,45,49,52,7,12,13,14,16,17,19,20,22,24,31,8,9,11,10,21,23/2,3,4,15,18,26,27,28,29,30,32,34,36,38,39,40,44,47,54; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1
void __fastcall dop2_EncodeAndRelated(tagFUNC *func)
{
    if (!(func->flags & 0x80000) && tls_0.phase == 2) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.dcbc = 0;
        PogoMarkHotColdLabels(func);
        tls_0.dcbc = 0;
    }
    if (!tls_0.field_123f4 && (func->flags & 0x5a00000)) {
        if (tls_0.dcf4 && !FWvmSafe.value) {
            if (AbortInProgress)
                ExitPass(0x80);
            tls_0.dcbc = 0;
            RgnDeadRegionElimination(func);
            tls_0.dcbc = 0;
        }
        if (!(func->flags & 0x80000)) {
            FgBuildFlowGraphMinimal(func);
            if (func->flags & 0xa00000) {
                if (AbortInProgress)
                    ExitPass(0x80);
                tls_0.dcbc = 0;
                EhSetEhStates(func);
                tls_0.dcbc = 0;
            }
            if (AbortInProgress)
                ExitPass(0x80);
            tls_0.dcbc = 0;
            RgnMdFindFunclets(func);
            tls_0.dcbc = 0;
        }
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.dcbc = 0;
        FgDoLateFlowOpts(func, FG_MERGE_0);
        tls_0.dcbc = 0;
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.dcbc = 0;
        RgnMdPadEh(func);
        tls_0.dcbc = 0;
    } else if (tls_0.phase) {
        if (!(func->flags & 0x80000)) {
            if (tls_0.phase == 1) {
                if (AbortInProgress)
                    ExitPass(0x80);
                tls_0.dcbc = 0;
                PogoLowerProbes(func);
                tls_0.dcbc = 0;
            } else {
                PogoRecordDynInstr(func);
            }
        }
    }
    if (tls_0.phase == 2)
        PogoMdFixFalseEpilogues(func);
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.dcbc = 0;
    FgLowerSwitches(func);
    tls_0.dcbc = 0;
    if (tls_0.module->flags_394 & 0x380000) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.dcbc = 0;
        MdmInsertProfileCode(func);
        tls_0.dcbc = 0;
    }
    if (CGnodes.value && !tls_0.dd00) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.dcbc = 0;
        MscRecordInterProcRegInfo(func);
        tls_0.dcbc = 0;
    }
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.dcbc = 0;
    if ((tls_0.dcf4 && !FWvmSafe.value) || (func->symbol->field_20 & 0x400) || tls_0.phase == 2)
        MdmEnsureNotIllegalEnd(func);
    tls_0.dcbc = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.dcbc = 0;
    EncEmitFunc(func);
    tls_0.dcbc = 0;
}

// ---- namestring2 ----
int our_ltoa(long value, char *out, int capacity, int radix);
char *GetShortFunctionName(tagSYMBOL *sym, tagFUNC *func);
unsigned long SSGetFunctionAssignedID(tagSYMBOL *sym);

extern "C" __declspec(dllimport) int __cdecl strcpy_s(char *dst, unsigned size, const char *src);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char *dst, unsigned size, const char *src);
#pragma intrinsic(strlen)
__declspec(noreturn) void assert(const unsigned short *expr, int line);

// The tests of the label's kind bits, taken out of the word before they are tested.
static __forceinline unsigned LabelBit(tagSYMBOL *sym, int bit)
{
    unsigned v = (sym->field_47 >> bit) & 1;
    __assume(sym != 0);
    return v;
}

// How much of a name the module keeps. Read through the local reference, the field's offset has a register that the
// three reads share, as in the original.
static __forceinline unsigned NameLimit(tagMOD *mod)
{
    unsigned &limit = mod->field_38c;
    return limit;
}

// The thread's state. Through this pointer the uses share the block's address and each adds its member's offset; with
// tls_8 named at every use they share the address of `name` instead.
static __forceinline tagThread8 &State()
{
    tagThread8 *state = &tls_8;
    return *state;
}

// @ 0x101206c0 forced 0,1,2,3,6,7,8,10,11,13,30,31,32,68,69,14,19,26,28,29,39,40,41,42,44,46,52,67,12,15,16,59,60,61,63,64,66,65,20,21,22,24,25,38,53,54,56,58,18,45,9,4,23,43,57,62/36,5,17,27,33,34,35,37,47,48,49,50,51,55; conv ?our_ltoa@@YIHJPADHH@Z dead=3; prio _shortSym$1 43; reg _shortSym$1#1 ebx
char *namestring2(tagSYMBOL *sym, unsigned char longName)
{
    const unsigned size = sizeof tls_8.name;
    bool unnamed = false;
    if (sym->name) {
        if (strlen(sym->name) >= size)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xbd6);
        strcpy_s(State().name, sym->name);
        if (State().module && NameLimit(State().module) > 0) {
            if (NameLimit(State().module) >= size)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xbe0);
            State().name[NameLimit(State().module)] = 0;
        }
        if (State().name[0] == '?')
            return State().name;
    }
    // `continue` leaves the name as it stands; `break` in the switch goes on to the number that makes it unique.
    do {
        unsigned len;
        unsigned long id;
        switch (sym->field_34) {
        case 1:
            if (sym->name) {
                unsigned kind = (sym->field_3f >> 1) & 7;
                if (kind != 1 && kind != 3)
                    continue;
                len = strlen(State().name);
                if (len + 1 >= size)
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xc09);
                strcpy_s(State().name + len, size - len, "$");
                if (sym->field_63 <= 2)
                    continue;
                break;
            } else {
                const char *prefix = "T";
                switch ((char)sym->field_35) {
                case '$': prefix = "S"; break;
                case '%': prefix = "SG"; break;
                }
                id = (sym->field_36 & 0x20) ? sym->hash : SSGetFunctionAssignedID(sym);
                sprintf_s(State().name, "$%s%u", prefix, id);
                continue;
            }
        case 3:
            if (sym->field_35 == 0) {
                if (strlen(State().name) >= size - 1)
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xc24);
                strcat_s(State().name, "$");
            } else if (sym->field_35 == 'Z') {
                strcpy_s(State().name, "__annotation$");
            } else {
                if (sym->name)
                    continue;
                unnamed = true;
            }
            break;
        case 4:
            if (!sym->name) {
                State().name[0] = '$';
                State().name[1] = 'E';
                our_ltoa(sym->hash, State().name + 2, size - 2, 10);
            }
            continue;
        default:
            continue;
        }

        len = strlen(State().name);
        if (unnamed) {
            const char *prefix = "N";
            if (LabelBit(sym, 4))
                prefix = "C";
            else if (LabelBit(sym, 2))
                prefix = "L";
            if (longName) {
                tagSYMBOL *shortSym = 0;
                tagFUNC *func = 0;
                if (sym->field_36 & 0x20) {
                    shortSym = (tagSYMBOL *)sym->field_4a;
                } else {
                    func = State().func;
                    if (func)
                        shortSym = func->symbol;
                }
                id = sym->field_43;
                sprintf_s(State().name, "$L%s%u@%s", prefix, id, GetShortFunctionName(shortSym, func));
            } else {
                sprintf_s(State().name, "$L%s%u", prefix, sym->field_43);
            }
            continue;
        }
        if (sym->field_34 == 3) {
            if (sym->field_43 == 0) {
                unsigned next = State().nextNameId;
                State().nextNameId = next + 1;
                sym->field_43 = next;
            }
            id = sym->field_43;
        } else {
            id = SSGetFunctionAssignedID(sym);
        }
        our_ltoa(id, State().name + len, size - len, 10);
    } while (0);
    return State().name;
}

// ---- LtcgProcessSection ----
char *getmem(unsigned pool, unsigned size);
unsigned short *pwcsdup(const unsigned short *text, int pool);
tagILMAP *ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
void read_gloil_header(tagILMAP *);
void MscProcessSwitches();
void ModSetModuleFlags(tagMOD *);
void LtcgBuildSegments();
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(
    unsigned, unsigned long, const char *, int, unsigned short *, int);

// The callee (see src/ioin/wide_string.cpp): the compiler sees that it does not keep the address of the map.
__declspec(noinline) void zswread(tagILMAP *map, unsigned short *out, int capacity)
{
    int bytes = 3 * capacity;
    char *p = (char *)_alloca(bytes);
    char *text = p;
    char *limit = p + bytes;
    char ch;
    do {
        ch = *map->cur++;
        *p = ch;
        if (p > limit)
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\ioin.c", 0x13c);
        ++p;
    } while (ch);
    MultiByteToWideChar(65001, 0, text, -1, out, capacity);
}

// @ 0x100ff2b0 forced 0,3,7,15,16,17,21,22,23,24,4,10,11,12,20,1,2,18,25,26,27,28,29,8,9,5,13,14,19/6; speed off; counts entry=1000 fill v@2=1:10,2:10,4:10,6:10,7:10 bi@65.0=0:0:0; order 2 7 < 6
void LtcgProcessSection(char *name, unsigned char *data, unsigned size)
{
    if (strncmp(".cil$", name, 5) != 0) {
        if (memcmp(name, ".drectve", 9) != 0)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\ltcg.c", 0x374);
        return;
    }
    int c = name[5];
    if (c > 'i') {
        switch (c) {
        case 'm':
            if (!FcvtcilLoadingPch.value) {
                tls_0.module->maps[5].cur = (char *)data;
                tls_0.module->maps[5].start = (char *)data;
                tls_0.module->maps[5].end = size;
            }
            return;
        case 'p':
            tls_0.module->maps[6].cur = (char *)data;
            tls_0.module->maps[6].start = (char *)data;
            tls_0.module->maps[6].end = size;
            tls_0.module->flags_388 |= 0x40;
            return;
        default:
            if (!FcvtcilLoadingPch.value) {
                tls_0.module->maps[1].cur = (char *)data;
                tls_0.module->maps[1].start = (char *)data;
                tls_0.module->maps[1].end = size;
            }
            return;
        }
    }
    if (c == 'i') {
        if (!FcvtcilLoadingPch.value) {
            tls_0.module->maps[3].cur = (char *)data;
            tls_0.module->maps[3].start = (char *)data;
            tls_0.module->maps[3].end = size;
        }
        return;
    }
    switch (c) {
    case 'd':
        if (!FcvtcilLoadingPch.value) {
            tls_0.module->maps[4].cur = (char *)data;
            tls_0.module->maps[4].start = (char *)data;
            tls_0.module->maps[4].end = size;
        }
        return;
    case 'e':
        if (!FcvtcilLoadingPch.value) {
            tls_0.module->maps[2].cur = (char *)data;
            tls_0.module->maps[2].start = (char *)data;
            tls_0.module->maps[2].end = size;
        }
        return;
    case 'f': {
        if (FcvtcilLoadingPch.value)
            return;
        tagILMAP stream;
        stream.start = (char *)data;
        stream.end = size;
        stream.cur = (char *)data;
        union { int value; unsigned char bytes[4]; } count;     // the little-endian count in front of the strings
        count.value = 0;
        count.bytes[0] = *stream.cur++;
        count.bytes[1] = stream.cur[0];
        count.bytes[2] = stream.cur[1];
        count.bytes[3] = stream.cur[2];
        stream.cur += 3;
        int n = count.value + 1;
        unsigned size = n * 4;
        Argc.value = n;
        Argv.value = (unsigned short **)getmem(4, size);
        Argv.value[0] = 0;
        unsigned short buf[0x400];
        for (int i = 1; i < Argc.value; ++i) {
            zswread(&stream, buf, 0x400);
            unsigned short **argv = Argv.value;
            argv[i] = pwcsdup(buf, 4);
        }
        MscProcessSwitches();
        tagThread8 *thread = &tls_8;
        __assume(thread != 0);
        ModSetModuleFlags(thread->module);
        LtcgBuildSegments();
        return;
    }
    default:
        tls_0.module->maps[0].cur = (char *)data;
        tls_0.module->maps[0].start = (char *)data;
        tls_0.module->maps[0].end = size;
        read_gloil_header(ModGetILMap(&tls_0.module->maps[0], tls_0.module->files, tls_0.module->objects, 0));
        return;
    }
}
