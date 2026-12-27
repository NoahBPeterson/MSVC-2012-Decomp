// build: /GS /Zc:wchar_t-
// Three functions of three object files: p2type (getattr.obj), WriteReloc (coffemit.obj) and
// PtInlDupInlineeBlock (ptinl.obj). Each declares what it needs locally.

#include "coffemit.h"

// ---------------------------------------------------------------------------------------------------------------
// getattr.obj: a packed type descriptor into a TupleType.

enum TyBaseType { TyStruct5 = 5, TyStruct6 = 6 };
enum TyFEAlign { DefaultAlign = 0 };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
    friend TupleType __fastcall p2type(unsigned, unsigned long, unsigned short, unsigned short);
public:
    unsigned bits;
    TupleType() {}
    ~TupleType() {}
};

inline void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign /*align*/)
{
    bits = (base & 0x1f) << 12 | (size & 0xfff);
}

extern const TupleType g_103e7378, g_103e737c, g_103e7380, g_103e7384, g_103e7388;
extern const TupleType g_103e738c, g_103e7390, g_103e7394, g_103e7398;
struct TypeBits {
    unsigned size : 12;
    unsigned base : 5;
    unsigned rest : 15;
};
struct ThreadState {
    char field_0[0xdc98];
    TypeBits pointerType;               // 0xdc98
};
extern __declspec(thread) ThreadState tls_8;
extern __declspec(thread) TypeBits tls_dca4;
TupleType ParsePackLength(unsigned long, unsigned short, unsigned short);
__declspec(noreturn) void assert(const unsigned short *, int);

static __forceinline ThreadState *State() { ThreadState *s = &tls_8; __assume(s != 0); return s; }
static __forceinline TyBaseType BaseOf(const TypeBits *t) { unsigned b = t->base; __assume(t != 0); return (TyBaseType)b; }

// @ 0x100be420 forced 0,1,4,21,23,8,9,3,2,7,6,12,11,5,10,14,15,16,17,18,19,20/13,22; conv ?ParsePackLength@@YI?AVTupleType@@KGG@Z dead=2,3; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; inline ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z#1 yes; inline ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z#2 no; inline ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z#3 no; inline ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z#4 no; inline ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z#5 no
TupleType __fastcall p2type(unsigned kind, unsigned long size, unsigned short, unsigned short)
{
    TupleType type = g_103e7378;
    switch (kind) {
    case 0:
        type = g_103e7378;
        break;
    case 1:
        type.bits = (size & 0xfff) | 0x1000;
        break;
    case 2:
        type.bits = (size & 0xfff) | 0x2000;
        break;
    case 3:
    case 11:
    case 12: {
        TupleType t;
        t.Init(BaseOf(&State()->pointerType), (unsigned short)size, DefaultAlign);
        type = t;
        break;
    }
    case 4: {
        TupleType t;
        t.Init((TyBaseType)tls_dca4.base, (unsigned short)size, DefaultAlign);
        type = t;
        break;
    }
    case 5:
    case 10: {
        TupleType t;
        t.Init(TyStruct5, (unsigned short)size, DefaultAlign);
        type = t;
        break;
    }
    case 7:
        if (!size) {
            type = g_103e7394;
        } else {
            TupleType t;
            t.Init(TyStruct6, (unsigned short)size, DefaultAlign);
            type = t;
        }
        break;
    case 6: {
        TupleType t;
        t.Init(TyStruct6, (unsigned short)(size < 0x1000 ? size : 0), DefaultAlign);
        type = t;
        break;
    }
    case 13:
        type = ParsePackLength(size, 0, 0);
        break;
    case 14: type = g_103e7398; break;
    case 19: type = g_103e737c; break;
    case 18: type = g_103e7380; break;
    case 17: type = g_103e7384; break;
    case 20: type = g_103e7388; break;
    case 21: type = g_103e7390; break;
    case 22: type = g_103e738c; break;
    default:
        (volatile unsigned &)type.bits = g_103e7378.bits; // volatile: the original stores the result before the call
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\getattr.c", 0x3e4);
    }
    return type;
}

// ---------------------------------------------------------------------------------------------------------------
// coffemit.obj: write a section's relocation records into a buffer, or out to the object file.

extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
#include <stdio.h>
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct _iobuf;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> g_103e6fa8;
extern AccessControlled<void (__fastcall *)(int, const unsigned short *, int), ValidateNoWorkerWrite> g_103e6fb8;

#pragma pack(push, 2)
struct _IMAGE_RELOCATION {
    unsigned long VirtualAddress;
    unsigned long SymbolTableIndex;
    unsigned short Type;
};
#pragma pack(pop)

struct tagCOFF_RELOC {
    unsigned used;
    unsigned capacity;
    tagCOFF_RELOC *next;
    _IMAGE_RELOCATION entries[1];
};

struct RelocBuf {
    RelocBuf *next;
    char field_4[0xc];
    tagCOFF_RELOC *relocations;
};

struct tagIFILE {
    RelocBuf *first;
};

// @ 0x100f64a0 forced 0,3,6,8,9,10,11,12,13,14,23,25,16,17,18,19,7,2,15,26/1,4,5,20,21,22,24; counts entry=1000 fill; speed off; reg _total$1 edx
unsigned long __fastcall WriteReloc(tagCOFF_PHYSSECT *sect, unsigned long value, char *buffer)
{
    int failed;
    if (!sect->relocations)
        return 0;
    unsigned long total = 0;
    if (sect->relocations >= 0xffff) {
        _IMAGE_RELOCATION head;
        head.VirtualAddress = sect->relocations + 1;
        head.SymbolTableIndex = 0;
        head.Type = 0;
        if (buffer) {
            memcpy(buffer, &head, sizeof(head));
            buffer += sizeof(head);
            total += sizeof(head);
        } else {
            failed = fwrite(&head, sizeof(head), 1, ((FILE *)g_103e6fa8.value)) != 1;
            if (failed)
                g_103e6fb8.value(14, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xec8);
        }
    }
    if (!sect->relocations)
        return total;
    RelocBuf *node = ((tagIFILE *)sect->file)->first;
    if (node) {
        RelocBuf *first = node;
        do {
            node = node->next;
            tagCOFF_RELOC *chunk = node->relocations;
            if (chunk) {
                tagCOFF_RELOC *end = chunk;
                do {
                    chunk = chunk->next;
                    unsigned n = chunk->used;
                    do {
                        --n;
                        chunk->entries[n].VirtualAddress += value;
                    } while (n);
                    if (buffer) {
                        memcpy(buffer, chunk->entries, chunk->used * sizeof(_IMAGE_RELOCATION));
                        buffer += chunk->used * sizeof(_IMAGE_RELOCATION);
                        total += chunk->used * sizeof(_IMAGE_RELOCATION);
                    } else if (fwrite(chunk->entries, sizeof(_IMAGE_RELOCATION), chunk->used, ((FILE *)g_103e6fa8.value)) != chunk->used) {
                        g_103e6fb8.value(14, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xedc);
                    }
                } while (chunk != end);
            }
        } while (node != first);
    }
    return total;
}

// ---------------------------------------------------------------------------------------------------------------
// ptinl.obj: duplicate the block that starts an inlinee, for partial inlining.

struct tagARC;

class Tuple {
public:
    void *vtable;        // 0x00
    Tuple *next;         // 0x04
    int opcode;          // 0x08
    unsigned char kind;  // 0x0c
    unsigned char flags; // 0x0d
    unsigned char field_e;
    unsigned char condition;
    int type;            // 0x10
    int field_14;        // 0x14
    Tuple *prev;         // 0x18

    static Tuple *MakeBlock();
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *CopyUniqueList(Tuple *t, Tuple **tail);
    static Tuple *MakePragma(unsigned long op);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static Tuple *GetListTail(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void Remove(Tuple *t, int how);
};

struct tagBLOCK {
    tagBLOCK *next;        // 0x00
    tagBLOCK *prev;        // 0x04
    tagARC *incoming;      // 0x08
    tagARC *outgoing;      // 0x0c
    tagBLOCK *nextDFO;     // 0x10
    char field_14[4];      // 0x14
    unsigned flags;        // 0x18
    Tuple *first;          // 0x1c
    Tuple *last;           // 0x20
};

struct tagARC {
    tagARC *nextOut;       // 0x00
    tagARC *nextIn;        // 0x04
    tagBLOCK *source;      // 0x08
    tagBLOCK *sink;        // 0x0c
};

struct tagFUNC;

tagBLOCK *FgInsertBlock(tagFUNC *func, tagBLOCK *block, Tuple *a, Tuple *b);
tagARC *FgAddArc(tagFUNC *func, tagBLOCK *src, tagBLOCK *dst);
void PtInlDeleteBlockStartEnd(tagBLOCK *block);

extern __declspec(thread) int tls_dd30;

void __fastcall PtInlDupInlineeBlock(tagFUNC *func, tagBLOCK *block);

