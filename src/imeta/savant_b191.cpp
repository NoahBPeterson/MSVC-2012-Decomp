// build: /Zc:wchar_t- /GS
// Functions of batch 191.
#include "imeta.h"

struct tagCORSIG {
    unsigned long size;
    unsigned char data[1];
};

int __fastcall sub_101ee7c0(unsigned long);
unsigned long __fastcall IMetaSkipSigModifier(const unsigned char *, unsigned long);
unsigned long __fastcall IMetaSkipSubSignature(const unsigned char *, unsigned long);
unsigned long __fastcall IMetaGetTypeSig(const unsigned char *, unsigned long, tagCORSIG **, int);
int __fastcall IMetaConvertCorElemType(tagCILMETASCOPE *, const unsigned char *, unsigned long,
    unsigned int *, unsigned int *, int *);

// ---------------------------------------------------------------------------
// DbgInitModuleDebugInfo (dbg.obj): build the module's debug sections.
// ---------------------------------------------------------------------------

struct tagSYMBOL;
struct tagMOD;
extern "C" void __fastcall DbgInitModuleDebugInfo(tagMOD *);

namespace CPPCollectionClasses {

template<int N>
class PooledMemoryAllocator {
public:
    static void __fastcall Reset();
};

template<class Alloc>
class StringTable;

// A pool block's header; the payload follows it.
struct PoolHeader {
    void *field_0;                     // +0
    PoolHeader *next;                  // +4
    unsigned char used;                // +8
    unsigned char field_9;
    unsigned short field_a;
    unsigned size;                     // +0xc
};

template <class Alloc>
struct GrowableBuffer {
    void *data;                        // +0
    unsigned length;                   // +4
    unsigned size;                     // +8
    unsigned char ownsBuffer;          // +0xc
    __forceinline ~GrowableBuffer()
    {
        if (ownsBuffer && data)
            ((PoolHeader *)data - 1)->used = 0;
    }
};

template<int Bytes, class Alloc>
class Buffer : public GrowableBuffer<Alloc> {
    unsigned char storage[Bytes];
public:
    __forceinline ~Buffer() {}
};

template<class T, int N, class Alloc>
class Array : public Buffer<N * sizeof(T), Alloc> {
    unsigned count;
public:
    Array() : count(0) {}
    __forceinline ~Array() {}
};

}

namespace DebugInfoClasses {

using CPPCollectionClasses::Array;
using CPPCollectionClasses::Buffer;
using CPPCollectionClasses::GrowableBuffer;
using CPPCollectionClasses::PooledMemoryAllocator;

typedef PooledMemoryAllocator<0> PoolAlloc0;
typedef PooledMemoryAllocator<4> PoolAlloc4;

class ModFileHash;

template<int N>
class SymbolBuffer : public Array<unsigned char, N, PoolAlloc0> {
public:
    void AppendDWord(unsigned long);
};

struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};

class DebugSSubsection {
    int kind;
protected:
    SymbolBuffer<1024> bytes;
    Array<Relocation, 16, PoolAlloc0> relocations;
public:
    DebugSSubsection(int);
    __forceinline ~DebugSSubsection() {}
};

class DebugSSymbols : public DebugSSubsection {
public:
    DebugSSymbols();
    void db_objname(tagMOD *);
    void db_compile3(tagMOD *);
    void db_envblock(tagMOD *);
    virtual void db_inlineSiteEnd();
    char field_530[0xc];
    __forceinline ~DebugSSymbols() {}
};

struct DebugSSectionWriter {
    tagSYMBOL *section;                // +0
    SymbolBuffer<4096> bytes;          // +4
    Buffer<1024, PoolAlloc0> relocations;   // +0x1018
    unsigned relocationCount;          // +0x1428
    __forceinline DebugSSectionWriter(tagSYMBOL *);
    unsigned long EmitSection();
    __forceinline ~DebugSSectionWriter() {}
};

class V7DebugSSectionWriter : public DebugSSectionWriter {
    unsigned long lastSubsection;      // +0x142c
    V7DebugSSectionWriter *next;       // +0x1430
    unsigned long field_1434;          // +0x1434
public:
    __forceinline V7DebugSSectionWriter(tagSYMBOL *sym)
        : DebugSSectionWriter(sym), lastSubsection(~0u) {}
    __forceinline ~V7DebugSSectionWriter() {}
    void db_signature();
    unsigned long AddSubsection(DebugSSubsection &);
private:
    void PadLastSubsection();
    friend void __fastcall ::DbgInitModuleDebugInfo(tagMOD *);
};

}

template<int Pool, class T>
T *__fastcall Allocate();

extern "C" void __fastcall DbgEmitAllFileNames();

// The module record, as far as the debug-section setup reads it.
struct tagMOD {
    char field_0[0x2e8];
    tagSYMBOL *field_2e8;               // +0x2e8
    char field_2ec[0x37c - 0x2ec];
    void *field_37c;                    // +0x37c
    void *field_380;                    // +0x380
    char field_384[0x394 - 0x384];
    unsigned long flags_394;           // +0x394
};

// @ 0x100ff920 open 91% frame: the original's frame is 4 bytes larger (an alignment pad) and its block order is the profiled one; db_envblock's argument is pushed from ecx there.
void __fastcall DbgInitModuleDebugInfo(tagMOD *mod)
{
    CPPCollectionClasses::PooledMemoryAllocator<0>::Reset();
    mod->field_37c = Allocate<5, CPPCollectionClasses::StringTable<CPPCollectionClasses::PooledMemoryAllocator<4> > >();
    mod->field_380 = Allocate<5, DebugInfoClasses::ModFileHash>();
    DebugInfoClasses::V7DebugSSectionWriter writer(mod->field_2e8);
    DebugInfoClasses::DebugSSymbols symbols;
    symbols.db_objname(mod);
    symbols.db_compile3(mod);
    if (mod->flags_394 & 0x1000) {
        symbols.db_envblock(mod);
        DbgEmitAllFileNames();
    }
    writer.db_signature();
    writer.AddSubsection(symbols);
    writer.PadLastSubsection();
    writer.EmitSection();
}

// ---------------------------------------------------------------------------
// WpaBUEnterFunc (wpabu.obj): enter a function into the bottom-up walk.
// ---------------------------------------------------------------------------

struct Tuple;
struct Entry {
    char field_0[0x1c];
    Tuple *first;                      // +0x1c
};
struct tagFUNC {
    char field_0[8];
    Entry **entry;                     // +8
};
enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };

unsigned int __fastcall WpaInitialOptsAndSetup(tagFUNC *, WPA_PHASE, int, int);
void __fastcall WpaBUEnterTupList(Tuple *, WPA_PHASE);
int __fastcall WpaSymCanBeRestrict(struct tagSYM *);
int __fastcall WpaSymCanBeGlobConst(struct tagSYM *);
char *__fastcall getmem(unsigned, unsigned);

// A back-end symbol record, 0x64 bytes. Only the fields this pass touches are named.
struct tagSYM {
    char field_0[8];
    unsigned char field_8;             // 0x08
    char field_9[3];
    struct SymUse *field_c;            // 0x0c
    char field_10[0x28];
    unsigned long field_38;            // 0x38
    unsigned long field_3c;            // 0x3c
    unsigned long field_40;            // 0x40
    unsigned char field_44;            // 0x44
    char field_45[0x1f];
};

// The symbol a use record points to.
struct tagSYMBOL {
    char field_0[0x20];
    unsigned long field_20;            // 0x20
    char field_24[4];
    unsigned long field_28;            // 0x28
    char field_2c[8];
    unsigned char field_34;            // 0x34
    unsigned char field_35;
    unsigned char field_36;            // 0x36
    char field_37[4];
    unsigned long field_3b;            // 0x3b: unaligned flags word
    unsigned char field_3f;
    unsigned char field_40;            // 0x40
};
struct SymUse {
    void *field_0;
    tagSYMBOL *sym;                    // +4
};

// A chunk of symbol records; the records start 0xc bytes in.
struct SymChunk {
    SymChunk *next;                    // +0
    tagSYM *end;                       // +4
    char field_8[4];
    tagSYM symbols[1];                 // +0xc
};
struct SymTable {
    char field_0[0x10];
    SymChunk *head;                    // +0x10
};

// An entry of the restrict-alias table.
struct WpaAliasNode {
    WpaAliasNode *next;                // +0
    tagSYMBOL *sym;                    // +4
    char field_8[8];
    unsigned char flags;               // +0x10
    char field_11[7];
};

// The compiler thread state at TLS offset 8, as far as this pass reads it.
struct WpaThreadState {
    char field_0[0x6e4];
    int field_6e4;                     // 0x6e4
    char field_6e8[0x850 - 0x6e8];
    WpaAliasNode *aliasTable[0x400];   // 0x850
    char field_1850[0x1152c - 0x1850];
    SymTable *syms;                   // 0x1152c
};
extern "C" unsigned long __readfsdword(unsigned long);
extern int tls_index;

// @ 0x1010e1e0 open 85% regalloc: the original keeps the thread-state base in ebx (lea [eax+8]) and rotates the entry loop the other way; ours folds the +8 into every access and keeps the chunk in a register.
void __fastcall WpaBUEnterFunc(tagFUNC *func, WPA_PHASE phase)
{
    if (phase != WPAP_BOTTOMUP)
        WpaInitialOptsAndSetup(func, phase, 1, 1);
    // The state object sits 8 bytes into the thread block; this build of the
    // file alone cannot resolve that offset statically, so it goes through the
    // thread array.
    WpaThreadState *state = (WpaThreadState *)(((unsigned long *)__readfsdword(0x2c))[tls_index] + 8);
    for (SymChunk *chunk = state->syms->head;; chunk = chunk->next) {
        if (!chunk) {
            WpaBUEnterTupList((*func->entry)->first, phase);
            return;
        }
        for (tagSYM *entry = (tagSYM *)((char *)chunk + 0xc); entry < chunk->end; entry++) {
            if (entry->field_8 == 0x10)
                continue;
            SymUse *use = entry->field_c;
            entry->field_38 = 0;
            entry->field_3c = 0;
            entry->field_44 &= 0xfc;
            entry->field_40 = 0;
            tagSYMBOL *sym = use->sym;
            if (!sym)
                continue;
            if (!WpaSymCanBeRestrict(entry) && sym->field_34 == 1) {
                if (state->field_6e4) {
                    unsigned index = sym->field_28 & 0x3ff;
                    WpaAliasNode *node = state->aliasTable[index];
                    while (node && node->sym != sym)
                        node = node->next;
                    if (!node) {
                        node = (WpaAliasNode *)getmem(0, sizeof(WpaAliasNode));
                        node->sym = sym;
                        node->next = state->aliasTable[index];
                        state->aliasTable[index] = node;
                    }
                    node->flags |= 1;
                } else
                    sym->field_40 |= 4;
            }
            if (sym && sym->field_34 == 1 &&
                ((sym->field_3b >> 5) & 0xf) != 2 && !(sym->field_20 & 0x2000) &&
                (sym->field_36 & 0x20) && WpaSymCanBeGlobConst(entry))
                continue;
            if (sym && sym->field_34 == 1) {
                if (state->field_6e4) {
                    unsigned index = sym->field_28 & 0x3ff;
                    WpaAliasNode *node = state->aliasTable[index];
                    while (node && node->sym != sym)
                        node = node->next;
                    if (!node) {
                        node = (WpaAliasNode *)getmem(0, sizeof(WpaAliasNode));
                        node->sym = sym;
                        node->next = state->aliasTable[index];
                        state->aliasTable[index] = node;
                    }
                    node->flags |= 2;
                } else
                    sym->field_40 |= 8;
            }
        }
    }
}
