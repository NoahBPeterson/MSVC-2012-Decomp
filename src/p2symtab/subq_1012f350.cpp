// build: ltcg /Zc:wchar_t-
// read_gloil_header (p2symtab.obj): check the 'g' stream header and set the IL-format feature flags.
#include "tuple.h"

struct tagMODULENAME {
    char field_0[8];
    int field_8;
};

struct tagMODULE {
    char field_0[0x254];
    tagMODULENAME *name;            // 0x254
    char field_258[0x348 - 0x258];
    int language;                   // 0x348
    char field_34c[0x354 - 0x34c];
    int field_354;                  // 0x354
    int field_358;                  // 0x358
    char field_35c[0x3a4 - 0x35c];
    unsigned short field_3a4;       // 0x3a4: version numbers
    unsigned short field_3a6;       // 0x3a6
    unsigned short field_3a8;       // 0x3a8
    unsigned short field_3aa;       // 0x3aa
};

struct ThreadState {
    char field_0[8];
    struct State {
        char field_0[0x848];
        tagMODULE *module;          // the one being read
    } state;                        // 0x8
};
__declspec(thread) ThreadState tls_0;

struct tagILMAP {
    unsigned char *cur;             // 0x00
    unsigned char *end;             // 0x04
};

extern int g_103fa9f8;              // the flags already initialised
extern int g_10304044;              // the version of the first file read
extern tagMODULE *g_10304048;       // and its module









class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
};
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea44c;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea448;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea440;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea43c;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea438;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea434;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea430;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea428;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea424;
extern AccessControlled<int, ValidateNoWorkerWrite>
    AlignmentInfo, AlwaysOPfunctionTI, BitfieldoptSupported,
    ClrCallIL, DebugCallSiteInfo, DeferredDiagnosticPragma,
    EmitIDRefProcSym, ExpectAssemblyLocations, GeneralizedHFA,
    GeneralizedOPthunkx, LinenumbersAre32bit, LongTypeIndex,
    NoExtraOPextractOnOPmfunc, QuestionHasCorsig, WideAsmIL,
    AllowCompatibleILVersions;
class NoValidation;
extern AccessControlled<int, NoValidation> IsCorModule;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> P2_Start_Key;
extern AccessControlled<long, ValidateNoWorkerWrite> SsrTrailerOffset;
template<class T> class InterlockedCounter {
public:
    volatile T value;
};
extern InterlockedCounter<unsigned long> Key;


__declspec(noreturn) void __cdecl fatal(int, ...);
short shread(tagILMAP *map);
struct tagSYMBOL;
tagSYMBOL *readsym(tagILMAP *map, int a, int b, int c);

// The original was linked knowing which registers this one leaves alone. (It is matched in name_lookup.cpp.)
__declspec(noinline) int compare_il_version_compatibility(int a, int b)
{
    if (AllowCompatibleILVersions.value) {
        if ((a == 20080116 || a == 20081106 || a == 20081201) &&
            (b == 20080116 || b == 20081106 || b == 20081201))
            return 0;
        if ((a == 20100610 || a == 20100826) && (b == 20100610 || b == 20100826))
            return 0;
    }
    return a - b;
}

// The barriers below make the linked build read the cursor and the module again, as the original does.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline unsigned char ReadByte(tagILMAP *map)
{
    return *map->cur++;
}

// A little-endian number, read byte by byte into a variable of the caller's.
union Raw {
    int number;
    unsigned value;
    unsigned short half;
    unsigned char bytes[4];
};

static __forceinline void Read2(tagILMAP *map, Raw &raw)
{
    raw.number = 0;
    raw.bytes[0] = ReadByte(map);
    raw.bytes[1] = ReadByte(map);
}

static __forceinline void Read4(tagILMAP *map, Raw &raw)
{
    _ReadWriteBarrier();
    raw.number = 0;
    raw.bytes[0] = ReadByte(map);
    raw.bytes[1] = ReadByte(map);
    raw.bytes[2] = ReadByte(map);
    raw.bytes[3] = ReadByte(map);
}

// @ 0x1012f350 forced 0,1,2,3,4,7,9,10,17,39,49,50,51,52,53,54,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,79,80,81,82,83,85,86,87,88,89,91,92,95,96,98,99,100,11,14,16,78,84,8,97/5,55,6,12,15,13,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,40,41,42,43,44,45,46,47,48,90,93,94; reg t764 ecx; shrinkwrap off; order 5 17 < 10 < 19 < 18 < 20 < 22 < 26 < 21 < 23; order 14 14 < 7; order 19 14 < 7
void read_gloil_header(tagILMAP *map)
{
    Raw magic, version, key, flags, trailer;

    // Two statics of the function, and the compiler's guard for them.
    if (!(g_103fa9f8 & 1)) {
        g_103fa9f8 |= 1;
        g_10304044 = 0;
    }
    if (!(g_103fa9f8 & 2)) {
        g_103fa9f8 |= 2;
        g_10304048 = 0;
    }
    int hasFlags = 0;
    int hasTrailer = 0;

    if (ReadByte(map) != 0x11)
        fatal(0x384, L"P1", 0, L"P2", 19980831);
    Read2(map, magic);
    if (magic.half != 0x1d46)
        fatal(0x389);
    g_103ea448.value = 0;
    ClrCallIL.value = 0;
    g_103ea44c.value = 0;
    Read4(map, version);
    int first = g_10304044;
    if (first == 0) {
        g_10304044 = version.number;
        ThreadState::State *state = &tls_0.state;
        __assume(state != 0);
        g_10304048 = state->module;
    } else {
        int order = compare_il_version_compatibility(first, version.number);
        if (order > 0)
            fatal(0x2f, tls_0.state.module->name->field_8);
        if (order < 0)
            fatal(0x2f, g_10304048->name->field_8);
    }

    // Versions are dates. Each has what the ones before it had.
    switch (version.number) {
    case 20100826:
    {
        ThreadState::State *state = &tls_0.state;
        __assume(state != 0);       // keeps the block's address in a register of its own
        state->module->field_358 = 1;
    }
    case 20100610:
        EmitIDRefProcSym.value = 1;
    case 20100414:
        BitfieldoptSupported.value = 1;
    case 20081201:
        GeneralizedHFA.value = 1;
    case 20081106:
    case 20080116:
    case 20070207:
        g_103ea424.value = 1;
    case 20060617:
        DeferredDiagnosticPragma.value = 1;
    case 20060201:
    case 20050411:
        AlwaysOPfunctionTI.value = 1;
    case 20050211:
        GeneralizedOPthunkx.value = 1;
    case 20050109:
        DebugCallSiteInfo.value = 1;
    case 20040924:
        LinenumbersAre32bit.value = 1;
    case 20040904:
        hasTrailer = 1;
    case 20040126:
        NoExtraOPextractOnOPmfunc.value = 1;
    case 20040120:
        QuestionHasCorsig.value = 1;
        ExpectAssemblyLocations.value = 1;
    case 20031023:
        g_103ea44c.value = 1;
    case 20030915:
        g_103ea448.value = 1;
    case 20030813:
    case 20030807:
    case 20021211:
    case 20020916:
        ClrCallIL.value = 1;
    case 20001025:
    case 20000717:
        g_103ea43c.value = 1;
        g_103ea440.value = 1;
    case 20000523:
        g_103ea438.value = 1;
    case 19980831:
        g_103ea430.value = 1;
    case 19991026:
        AlignmentInfo.value = 1;
    case 19970710:
        LongTypeIndex.value = 0;
        hasFlags = 1;
        WideAsmIL.value = hasFlags;
        break;
    case 19960416:
        LongTypeIndex.value = 1;
        break;
    case 19931217:
        LongTypeIndex.value = 0;
        break;
    default:
        fatal(0x384, L"P1", version.number, L"P2", 20100826);
    }

    Read4(map, key);
    unsigned start = Key.value > key.value ? Key.value : key.value;
    P2_Start_Key.value = start;
    Key.value = start;

    _ReadWriteBarrier();
    tls_0.state.module->language = (signed char)ReadByte(map);
    if (hasFlags) {
        Read4(map, flags);
        if (flags.value & 2)
            LongTypeIndex.value = 1;
        if (flags.value & 4)
            IsCorModule.value = 1;
        if (flags.value & 0x10)
            g_103ea428.value = 1;
        if (flags.value & 0x20)
            g_103ea434.value = 1;
        if (!(flags.value & 0x200))
            tls_0.state.module->field_354 = 0;
        tls_0.state.module->field_3a4 = shread(map);
        tls_0.state.module->field_3a6 = shread(map);
        tls_0.state.module->field_3a8 = shread(map);
        if (g_103ea424.value)
            tls_0.state.module->field_3aa = shread(map);
        else {
            _ReadWriteBarrier();
            tls_0.state.module->field_3aa = 0;
        }
    } else {
        _ReadWriteBarrier();
        tls_0.state.module->language = 0;
    }

    int offset;
    if (hasTrailer) {
        Read4(map, trailer);
        SsrTrailerOffset.value = trailer.number;
        offset = trailer.number;
    } else {
        offset = SsrTrailerOffset.value;
    }
    if (offset) {
        unsigned char *current = map->cur;
        map->cur = map->end + offset;
        readsym(map, 0, 1, 1);
        map->cur = current;
    }
}
