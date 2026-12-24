// build: /O2 /EHs-c- /GS /Zc:wchar_t-
// read_pragma_info (p2pragma.obj): reads the operands of a pragma from the IL. A string for each pragma says how: one
// character for each operand.
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);

struct tagILMAP {
    char *cur;
};
struct IL_INFO {
    const char *operands;       // 0x00
    int field_4;
};
struct warning_struct { short code, level; };

struct SsrFile {
    SsrFile *next;              // 0x00
    unsigned long key;          // 0x04
    char *name;                 // 0x08
};
struct tagMOD {
    char field_0[0x2c];
    SsrFile *files[127];        // 0x2c
};
struct WarningList {
    int count;                  // 0x00
    unsigned long *keys;        // 0x04
    short *levels;              // 0x08
};
struct tagNODE {
    int op;                     // 0x00
    char field_4[0xc];
    short count;                // 0x10
    char field_12[6];
    union {                     // 0x18
        __int64 number;
        short shortNumber;
        char *string;
        WarningList *list;
    };
    char field_20[8];
    void *data;                 // 0x28
    char kind;                  // 0x2c
};

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> LinenumbersAre32bit, DeferredDiagnosticPragma;
struct ThreadState {
    char field_0[0x850];
    tagMOD *module;             // 0x850
    char field_854[0x1004];
    char string[0xc46c];        // 0x1858
    char *fileName;             // 0xdcc4
};
extern __declspec(thread) ThreadState tls_0;

extern const IL_INFO Pragma_attrs[];
enum { WARNINGS = 631 };
extern const int UTC_KNOWN_WARNINGS[WARNINGS];
extern const unsigned short g_10018810[];
__declspec(noreturn) void assert(const unsigned short *, int);
char *getmem(unsigned, unsigned);
short shread(tagILMAP *);
long loread(tagILMAP *);
unsigned long keyread(tagILMAP *);
short lsread(tagILMAP *, char *, int);
void read_comment(tagILMAP *, int);
int ReadWarningInfo(tagILMAP *, warning_struct *, int);

static __forceinline char cread(tagILMAP *map) { return *map->cur++; }

// The readers of ioin.obj, which the original has inlined here.
static __forceinline unsigned long ReadKey(tagILMAP *map)
{
    unsigned long low = 0, high = 0;
    char *bytes = (char *)&low;
    bytes[0] = cread(map);
    bytes[1] = cread(map);
    if (bytes[1] < 0) {
        bytes[1] &= 0x7f;
        ((char *)&high)[2] = cread(map);
        ((char *)&high)[3] = cread(map);
        low |= high >> 1;
    }
    return low;
}
static __forceinline long ReadLong(tagILMAP *map)
{
    long value = 0;
    char c = cread(map);
    if (c != -128)
        return c;
    ((char *)&value)[0] = cread(map);
    ((char *)&value)[1] = cread(map);
    ((char *)&value)[2] = cread(map);
    ((char *)&value)[3] = cread(map);
    return value;
}
static __forceinline short ReadShort(tagILMAP *map)
{
    short value = 0;
    char c = cread(map);
    if (c != -128)
        return c;
    ((char *)&value)[0] = cread(map);
    ((char *)&value)[1] = cread(map);
    return value;
}

static __forceinline int IsKnownWarning(int code)
{
    int low = 0, high = WARNINGS - 1;
    while (high >= low) {
        int mid = (low + high) / 2;
        if (code < UTC_KNOWN_WARNINGS[mid])
            high = mid - 1;
        else if (code > UTC_KNOWN_WARNINGS[mid])
            low = mid + 1;
        else
            return 1;
    }
    return 0;
}

// Warnings by level: the level, the first number and the distances to the next ones, up to a zero; level 15 ends the list.
static __forceinline int ReadWarningsByLevel(tagILMAP *map, warning_struct *out)
{
    int count = 1;
    short level;
    while ((level = cread(map)) != 15) {
        long number = (unsigned short)ReadKey(map);
        long distance = 0;
        do {
            number += distance;
            unsigned short code = (unsigned short)(number - 4000);
            if (IsKnownWarning(code)) {
                out->code = code;
                out->level = level;
                ++out;
                if (++count >= WARNINGS)
                    assert(g_10018810, 0xef);
            }
            distance = ReadLong(map);
        } while (distance);
    }
    out->code = -1;
    return count;
}

static __forceinline SsrFile *FindFile(unsigned long key)
{
    SsrFile *file = tls_0.module->files[key % 127];
    while (file->key != key)
        file = file->next;
    return file;
}

// @ 0x101278c0 open 94% regalloc: the source is whole, the profile decides the rest. With frame align pad, the last argument of lsread and ReadWarningInfo dead (conv dead=2) and counts entry=100000 L4=100/1 L6=1/1000 L9=1/1000 L65=100/1 L80=1/100 switch@L9=0:5,1:1000,3:5,9:20000,10:5000,11:5,12:5000,15:30,18:1,19:30,20:5,97:5000,104:1000,default:0 fill, and counts lines of their own for the inlined readers (ReadWarningsByLevel L89=10/1 L95=1000/1 L103=1/0, IsKnownWarning L110=1/100 L112=1000/1 L114=0/1, ReadKey L113=10/1 L91=1000/1, ReadLong L89=1/100, ReadShort L89=0/1, FindFile L88=100/1), map is in esi, node in ebx and nearly every instruction agrees. Left: out and count of the warnings loop swap ebx and edi, the thread block of case 's' is in edx, the string case shares the memcpy of the others, sub eax, 0xb for add eax, -0xb, slots and block order
void read_pragma_info(tagILMAP *map, tagNODE *node)
{
    warning_struct warnings[WARNINGS];
    const char *operand = Pragma_attrs[node->kind].operands;
    if (!operand)
        return;
    for (; *operand; operand++) {
        int kind = *operand;
        // The original compares with 'l' first and has it in the jump table too: its profile found it most often.
        if (kind != 'l') switch (kind) {
        case 0x14:
            node->number = ReadLong(map);
            continue;
        case 0x1f:
            node->number = loread(map);
            continue;
        case 0x15:
            node->number = ReadShort(map);
            continue;
        case 0x1d:
            if (!DeferredDiagnosticPragma.value)
                assert(g_10018810, 0x9c);
            node->number = shread(map);
            continue;
        case 0xe:
            node->shortNumber = shread(map);
            continue;
        case 0xb: {
            char comment = cread(map);
            read_comment(map, comment);
            continue;
        }
        case 0xc: {
            int length = lsread(map, tls_0.string, 0x1000);
            node->string = getmem(0, length + 1);
            tls_0.string[length] = 0;
            memcpy(node->string, tls_0.string, length + 1);
            continue;
        }
        case 's': {
            SsrFile *file = FindFile(ReadKey(map));
            node->data = file;
            tls_0.fileName = file->name;
            node->op = 0x56;
            continue;
        }
        case 0x17: {
            int size = ReadWarningInfo(map, warnings, 0) * sizeof(warning_struct);
            node->data = getmem(0, size);
            memcpy(node->data, warnings, size);
            continue;
        }
        case 0x1e: {
            int size = ReadWarningsByLevel(map, warnings) * sizeof(warning_struct);
            node->data = getmem(0, size);
            memcpy(node->data, warnings, size);
            continue;
        }
        case 0x1a: {
            node->count = shread(map);
            WarningList *list = (WarningList *)getmem(0, sizeof(WarningList));
            list->keys = (unsigned long *)getmem(0, node->count * sizeof(unsigned long));
            list->levels = (short *)getmem(0, node->count * sizeof(short));
            list->count = node->count;
            node->list = list;
            for (int i = 0; i < node->count; i++) {
                list->keys[i] = keyread(map);
                list->levels[i] = shread(map);
            }
            continue;
        }
        case 0xd:
            assert(g_10018810, 0x56);
        case 0x16:
            assert(g_10018810, 0x6a);
        case 'l':
            break;
        default:
            assert(g_10018810, 0xa2);
        }
        if (LinenumbersAre32bit.value)
            node->number = ReadLong(map);
        else
            node->number = (unsigned short)shread(map);
    }
}
