// build: ltcg
// Writes the debug symbols of the locals of one lexical block.
// A file of its own: the original calls GenerateLocalSym, GenerateSDefRangeSym and EmitSavedSepCodeSymInfo.
// The whole-program link knows that SSGetBESym leaves ecx (the symbol) alone, so the symbol stays in ecx over its
// calls. SSGetBESym (p2symtab-accessors, 0x1005fc70) below is the real body.
#include "context.h"
struct tagMOD;
struct InlinedFrame;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;                                 // 0x8
    char field_c[0x1c];
    unsigned hash;                                  // 0x28
    char field_2c[8];
    unsigned char storage;                          // 0x34
    char field_35[6];
    unsigned flags3b;                               // 0x3b: bits 5..8 are the kind of the symbol
    unsigned char flags3f;                          // 0x3f: bits 1..3 are the storage class
    char field_40[0x1f];
    unsigned long key;                              // 0x5f: the key of the definition it refers to
};
#pragma pack(pop)
struct CV_LVARFLAGS {
    unsigned short fIsParam : 1;
    unsigned short rest : 15;
};
namespace OptDbg {
struct SymDefRangeInfo {
    const char *name;
    char field_4[0x110];
    unsigned long type;                             // 0x114
    CV_LVARFLAGS flags;                             // 0x118
    char field_11a[0x712];
    int ranges;                                     // 0x82c
};
}
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind;                             // 0x8
    char field_9[0x37];
    OptDbg::SymDefRangeInfo *info;                  // 0x40
};
class IdScopeManager {
public:
    unsigned long EncodeIdCrossScope(tagMOD *mod, bool flag, unsigned long id);
};
struct tagMODINFO { char field_0[0x2c8]; IdScopeManager *scopes; };
struct tagFUNCSYMBOL { char field_0[8]; tagMODINFO *module; };
struct tagFUNC { tagFUNCSYMBOL *symbol; };
struct InlineeFunc { char field_0[8]; tagMOD *module; };
struct InlineSite { int field_0; InlineeFunc *func; };
struct LocalNode {
    LocalNode *next;
    tagSYMBOL *symbol;
};
struct tagLOCBLK {
    int field_0;
    LocalNode *locals;                              // 0x4
    char field_8[8];
    InlineSite *site;                               // 0x10
};

struct BeSymEntry {
    BeSymEntry *next;
    tagSYMBOL *sym;
    tagSYM *beSym;
};
struct BeSymMap {
    BeSymEntry *buckets[0x400];
};

__declspec(noinline) tagSYM *__fastcall SSGetBESym(tagSYMBOL *sym)
{
    BeSymMap *map = &(*(BeSymMap *)tlsContext.symbolMap);
    __assume(map != 0);
    BeSymEntry *entry = map->buckets[sym->hash & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}
tagSYMBOL *__fastcall symlook(unsigned long key, tagMOD *mod);

namespace OptDbg {
class CDbgInfoGenerator {
protected:
    virtual void CollectBinaryAnnotation();
    virtual void GenSymDbgInfoForLocBlk(tagLOCBLK *block);
    void GenerateLocalSym(unsigned long type, CV_LVARFLAGS flags, const char *name);
    void GenerateSDefRangeSym(SymDefRangeInfo *info);
private:
    void EmitSavedSepCodeSymInfo();
public:
    void *syms;
    void *inlinees[3];
    tagFUNC *func;                                  // 0x14
    void *merged[3];
    void *frames[2];
    void *enregistered[3];
    int sepCode;                                    // 0x38
};

// Says whether a local gets a debug symbol; an imported one is replaced by its definition.
static __forceinline bool IsTracked(tagSYMBOL *&symbol)
{
    if (symbol->storage == 1) {
        unsigned sclass = symbol->flags3f >> 1 & 7;
        if ((sclass == 1 || sclass == 3) && SSGetBESym(symbol))
            return true;
    }
    // volatile: the original reads it a second time
    unsigned storage = *(const volatile unsigned char *)&symbol->storage;
    if (storage == 1 || storage == 7) {
        if (storage == 7) {
            symbol = symlook(symbol->key, symbol->module);
            if (!symbol || symbol->storage == 4 || !SSGetBESym(symbol))
                return false;
        }
        if ((symbol->flags3b & 0x1e0) == 0x80) {
            unsigned char sclass = symbol->flags3f >> 1 & 7;
            if (sclass == 2 || sclass == 6)
                return true;
        }
    }
    return false;
}

// @ 0x101dc180 forced frame align on; reg _module$1 edx; prio _module$1 first; prio _type$1 last; reg _type$1#1 edx; reg t345 eax
void CDbgInfoGenerator::GenSymDbgInfoForLocBlk(tagLOCBLK *block)
{
    for (LocalNode *node = block->locals; node; node = node->next) {
        tagSYMBOL *symbol = node->symbol;
        if (!IsTracked(symbol))
            continue;
        tagSYM *sym = SSGetBESym(symbol);
        SymDefRangeInfo *info = sym->info;
        if (!info || !info->ranges)
            continue;
        if (sym->kind == 8)
            *(unsigned short *)&info->flags |= 0x400;
        unsigned long type = info->type;
        if (block->site) {
            // volatile: a load of its own, not a push from memory
            tagMOD *module = *(tagMOD *volatile *)&block->site->func->module;
            type = func->symbol->module->scopes->EncodeIdCrossScope(module, false, type);
        }
        GenerateLocalSym(type, info->flags, info->name);
        sepCode = 0;
        GenerateSDefRangeSym(info);
        EmitSavedSepCodeSymInfo();
    }
}
}
