// build: ltcg /Ob1
#include "fesymbol.h"
#include "type_builder.h"

struct tagSYMTAB { tagSYMBOL *buckets[0x400]; };

struct tagL2SYMTAB { tagSYMBOL *buckets[0x4000]; };
extern tagL2SYMTAB L2Symtab;

// The module lookup preserves the key and the builder across the call.
tagSYMBOL *ModL2SymLook(unsigned long key)
{
    unsigned bucket = (key ^ (key >> 16)) & 0x3fff;
    for (tagSYMBOL *sym = L2Symtab.buckets[bucket]; sym; sym = sym->nextL2)
        if (sym->key == key)
            return sym;
    return 0;
}

// @ 0x10052e60 forced 0,7,1,2,3,4,5,6
tagSYMBOL *TypeSystem::Builder::LookUpSymbol(unsigned long key)
{
    tagSYMBOL *found = ModL2SymLook(key);
    if (found)
        return found;
    if (symbols) {
        for (tagSYMBOL *sym = symbols->buckets[key & 0x3ff]; sym; sym = sym->nextL2)
            if (key == sym->key)
                return sym;
    }
    return 0;
}
