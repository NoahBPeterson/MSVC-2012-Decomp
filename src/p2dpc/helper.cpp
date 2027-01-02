// Helper functions of the DPC emitter.
#include "symbol.h"
#include "pool.h"
#include <map>

class CompareUTFStrings {
public:
    bool operator()(const unsigned char *, const unsigned char *);
};

struct GroupSharedSymMap {
    typedef const unsigned char *Key;
    typedef std::map<Key, tagSYM *, CompareUTFStrings,
                     UTCPoolAllocator<0, std::pair<Key, tagSYM *> > > Map;
    Map *field_0;
    void AddGroupSharedVarMapping(unsigned char *key, tagSYM *sym);
};

// @ 0x1022ac80 exact
void __thiscall GroupSharedSymMap::AddGroupSharedVarMapping(unsigned char *key, tagSYM *sym)
{
    field_0->insert(std::pair<unsigned char *, tagSYM *>(key, sym));
}

namespace folder_encoder_details {
struct EncodedData {
    bool Decode();
};
struct EncodedFileInfo {
    char field_0[0xa];
    char *name;
    const char *GetFileName();
};
}

// (also written as 0x10234160 in src/p2dpc/fileinfo.cpp, exact there; that one counts)
const char *folder_encoder_details::EncodedFileInfo::GetFileName()
{
    if (((EncodedData *)this)->Decode())
        return *(char **)((char *)this + 0xa);
    return 0;
}

// The symbol named by an array-use tuple; the name it points to sits at +0xc.
class DPCCodeEmitter {
protected:
    void GenArrayUse(Tuple *t, unsigned int index, int size);
    void GenArrayUse(tagSYM *sym, unsigned int index, int size);
};

// @ 0x1022d3c0 forced frame align pad
void DPCCodeEmitter::GenArrayUse(Tuple *t, unsigned int index, int size)
{
    tagSYM *sym = (tagSYM *)t->field_24;
    this->GenArrayUse((tagSYM *)sym->name_tuple, index, size);
}
