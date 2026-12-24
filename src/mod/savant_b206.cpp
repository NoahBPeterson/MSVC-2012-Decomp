// Functions of mod.obj, reader.obj and dbg.obj (batch 206).
#include "tuple.h"

// ---- dbg.obj ----

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *nextL2;              // 0x0
    char *name;                    // 0x4
    void *module;                  // 0x8
    char field_c[0x14];            // 0xc
    unsigned long flags;           // 0x20
    char field_24[0x10];           // 0x24
    unsigned char kind;            // 0x34
    char field_35[6];              // 0x35
    unsigned long typeLow : 5;     // 0x3b
    unsigned long type : 4;        // 0x3b
    unsigned long typeBit9 : 1;    // 0x3b
    unsigned long typeBit10 : 1;   // 0x3b
    unsigned long typeBit11 : 1;   // 0x3b
    unsigned long typeBits12 : 2;  // 0x3b
    unsigned long typeBit14 : 1;   // 0x3b
    unsigned long typeHigh : 17;   // 0x3b
    char field_3f[0x1d];           // 0x3f
    unsigned long field_5c;        // 0x5c
    char field_60[0x18];           // 0x60
    unsigned long frameFlags;      // 0x78
    unsigned long frameOffset;     // 0x7c
    char field_80[0xd];            // 0x80
    unsigned char flags8d;         // 0x8d
};
#pragma pack(pop)

namespace DebugInfoClasses {

template<int N>
class SymbolBuffer {
public:
    void AppendWord(unsigned short);
};

class DebugSSymbols {
public:
    virtual void field_0();             // 0x0: vtable
    int kind;                           // 0x4
    SymbolBuffer<1024> bytes;           // 0x8
    unsigned char field_9[3];           // 0x9
    char field_c[0x40c];                // 0xc
    unsigned long field_418;            // 0x418
private:
    void db_frameproc(tagSYMBOL *symbol);
    void db_frameproc_update(tagSYMBOL *symbol);
};

}

struct DebugNode {
    char field_0[0x20];
    unsigned long field_20;             // 0x20
};

struct DebugState {
    DebugNode *field_0;                 // 0x0
    char field_4[0x5c];                 // 0x4
    unsigned long field_60;             // 0x60
    unsigned long field_64;             // 0x64
    unsigned long field_68;             // 0x68
    unsigned long field_6c;             // 0x6c
    unsigned long field_70;             // 0x70
    char field_74[0x70];                // 0x74
    unsigned long field_e4;             // 0xe4
};

struct GlobalState {
    char field_0[0x396];
    unsigned char field_396;            // 0x396
};

extern __declspec(thread) DebugState *tls_dccc;
extern __declspec(thread) GlobalState *tls_850;
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_ebdc;

long __fastcall MdmCvFrameProcFlags();

// A dword emitted as its two 16-bit halves.
union WordPair {
    unsigned long value;
    unsigned short word[2];
};

// @ 0x1011a330 forced 0,2,4,6,8,10,12,14,15,17,18,22,23,24,26,27,29,9,7,13,19,20,21,1,3,5,11/16,25,28; frame align pad
void DebugInfoClasses::DebugSSymbols::db_frameproc(tagSYMBOL *symbol)
{
    unsigned long flags = 0;
    unsigned long procFlags = tls_dccc->field_e4;
    if (procFlags & 0x1000)
        flags = 1;
    if (procFlags & 0x800)
        flags |= 2;
    if (procFlags & 0x40)
        flags |= 8;
    if (procFlags & 0x8a00000)
        flags |= 0x10;
    if (symbol->field_5c & 0x2080)
        flags |= 0x20;
    if (procFlags & 0x4000000)
        flags |= 0x40;
    if (tls_dccc->field_0->field_20 & 0x400)
        flags |= 0x80;
    int p = tls_123f4;
    if (!p && (tls_dccc->field_0->field_20 & 0x10000000))
        flags |= 0x2000;
    if ((tls_850->field_396 & 1) && tls_dccc->field_68) {
        flags |= 0x100;
        if (!tls_ebdc && !p)
            flags |= 0x400;
    }
    if (!(procFlags & 0x20))
        flags |= 0x200;
    if (symbol->flags8d & 1)
        flags |= 0x800;
    if (!p && (procFlags & 8))
        flags |= 0x1000;
    flags |= MdmCvFrameProcFlags();

    bytes.AppendWord(0x1c);
    bytes.AppendWord(0x1012);
    WordPair frameSize;
    frameSize.value = tls_dccc->field_70;
    bytes.AppendWord(frameSize.word[0]);
    bytes.AppendWord(frameSize.word[1]);
    bytes.AppendWord(0);
    bytes.AppendWord(0);
    bytes.AppendWord(0);
    bytes.AppendWord(0);
    WordPair procSize;
    procSize.value = tls_dccc->field_60 << 2;
    bytes.AppendWord(procSize.word[0]);
    bytes.AppendWord(procSize.word[1]);
    bytes.AppendWord(0);
    bytes.AppendWord(0);
    bytes.AppendWord(0);
    symbol->frameFlags = flags;
    symbol->frameOffset = field_418;
    bytes.AppendWord((unsigned short)flags);
    bytes.AppendWord(*(unsigned short *)((char *)&flags + 2));
}

// ---- mod.obj ----

// The assertion after each read keeps the field extracted (shr, and) before it is compared, as in the original.
static __forceinline unsigned TypeOf(tagSYMBOL *s)
{
    unsigned type = s->type;
    __assume(s != 0);
    return type;
}

static __forceinline unsigned Bit10(tagSYMBOL *s)
{
    unsigned bit = s->typeBit10;
    __assume(s != 0);
    return bit;
}

static __forceinline unsigned Bit11(tagSYMBOL *s)
{
    unsigned bit = s->typeBit11;
    __assume(s != 0);
    return bit;
}

static __forceinline int KindOf(tagSYMBOL *s)
{
    int kind = s->kind;
    __assume(s != 0);
    return kind;
}

// One test to a line: the profile in the marker names the branches by line.
// @ 0x10120580 forced 0,1,12,13,32,2,3,4,5,6,7,8,9,10,27,28,29,11,22,23,24,25,26,14,15,16,17,18,19,20,21,33,30,31/34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59; counts entry=1000000 L3=9/1 L5#1=9/1 L5#2=9/1 L12#1=9/1 L12#2=9/1 L12#3=9/1 L12#4=9/1 L15#1=1/0 L19#2=1/9 L19#3=1/9 L20=9/1 L26#1=9/1 L26#2=1/9 L29#1=1/0 L33#1=1/9 L33#2=1/0 L37=9/1 L42#1=1/0 L48#1=1/0 L54#1=1/0 L59#1=1/0 fill; speed off; reg b ebx; prio b first; reg _type$1 eax; reg t442 edi; corder flags < a
int __fastcall ModSymbolsNotCompatible(tagSYMBOL *a, tagSYMBOL *b)
{
    int kind = a->kind;
    if (kind != b->kind)
        return 1;
    if (kind != 4 && kind != 1)
        return 0;

    do {
        if ((Bit11(b) &&
                !Bit11(a)) ||
                (Bit11(a) &&
                !Bit11(b))) {
            if (KindOf(a) == 1 &&
                TypeOf(a) == 2 &&
                TypeOf(b) == 2)
                break;
            if (KindOf(a) == 4 &&
                TypeOf(a) == 4 &&
                TypeOf(b) == 4) {
                if (a->typeBit14)
                    return 1;
                break;
            }
        }
        if (Bit10(b) &&
                !Bit11(b)) {
            if (KindOf(a) == 1 &&
                TypeOf(a) == 1 &&
                TypeOf(b) == 2)
                break;
            if (KindOf(a) == 4 &&
                TypeOf(a) == 5 &&
                TypeOf(b) == 4)
                break;
        }
        unsigned long flags = a->flags;
        if (KindOf(a) == 1) {
            if ((flags & 0x200000) &&
                a->type == 2 &&
                !(b->flags & 0x200000) &&
                (b->type == 1 ||
                b->type == 3))
                break;
            if ((b->flags & 0x200000) &&
                b->type == 2 &&
                !(flags & 0x200000) &&
                (a->type == 1 ||
                a->type == 3))
                break;
        } else {
            if ((flags & 0x200000) &&
                a->type == 4 &&
                !(b->flags & 0x200000) &&
                b->type == 5)
                break;
            if ((b->flags & 0x200000) &&
                b->type == 4 &&
                !(flags & 0x200000) &&
                a->type == 5)
                break;
        }
        return 0;
    } while (0);
    a->flags |= 0x2000;
    b->flags |= 0x2000;
    return 1;
}

// ---- reader.obj ----

struct tagLISTHOLDER {
    int field_0;
    Tuple *list;                    // +4
};

struct tagTUPSTACK {
    tagTUPSTACK *next;              // +0
    tagLISTHOLDER *held;            // +4
    Tuple *top;                     // +8
};

class ValidateNoWorkerWrite;
template<class T, class V> struct AccessControlled { T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_dd08;

struct InitType {
    void sub_1007da70(int, int, tagTUPSTACK *);
};

int __fastcall sub_100a2480(Tuple *a, Tuple *b);                        // CmpLeafs
Tuple *__cdecl sub_100cec10(TupleType type, Tuple *a, Tuple *b, int c, int d);
Tuple *__fastcall sub_10093630(unsigned long opcode, Tuple *a, TupleType type);
Tuple *__fastcall sub_100dacf0(Tuple *t, int pool);
Tuple *__fastcall sub_10113740(tagTUPSTACK **s);
void __fastcall sub_100aa660(Tuple *t);
void __fastcall sub_1008ca20(tagTUPSTACK **s, Tuple *t);
tagSYM *__fastcall sub_10148340(tagSYM *a, unsigned short b, unsigned long c, long d);
Tuple *__fastcall sub_100cf500(unsigned long opcode, tagSYM *a, unsigned long type);
void __fastcall sub_100db620(Tuple *t, Tuple *where, Tuple *value);
Tuple *__cdecl sub_100ae7a0(TupleType type, __int64 value);
int __fastcall sub_101d56a0(Tuple *t, unsigned char b, Tuple *c);


