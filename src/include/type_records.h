#pragma once
#include "pool.h"
#include <vector>
#include <unordered_map>
#include <utility>

// The providers of CodeView type records (typeSysBuild.obj): a module's IL, a type server's PDB, or the records that
// were merged from all modules.
struct lfEasy;
struct lfVftable;
struct tagBV;
struct tagILMAP;
struct tagMOD;
class PDB;
class TPI;

namespace TypeSystem {
struct MergedTR;

struct TypeRecord {
    const lfEasy *record;
    int size;
};

class TRP {
public:
    void *merged;                       // 4: a map from the module's indices to the merged ones
    tagBV *indices;                     // 8: the indices in use
    int field_c;
    void *field_10;                     // 10: another map of indices
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size) = 0;
    virtual void StartReadingVftableRecords() = 0;
    virtual const lfVftable *GetVftableRecord(unsigned id) = 0;
    virtual void EndReadingVftableRecords() = 0;
};

// Records of a type server's program database.
class PdbTRP : public TRP {
    PDB *pdb;                           // 14
    TPI *types;                         // 18
public:
    void Delete();
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size);
    virtual void StartReadingVftableRecords();
    virtual const lfVftable *GetVftableRecord(unsigned id);
    virtual void EndReadingVftableRecords();
};

// Records of a module's IL and of its precompiled header. The virtual function tables are read from the IL when asked
// for: a map says in which of the two streams each one stands, and where.
class ILTRP : public TRP {
    typedef std::unordered_map<unsigned, std::pair<int, long>, std::hash<unsigned>, std::equal_to<unsigned>,
        UTCPoolAllocator<36, std::pair<unsigned, std::pair<int, long> > > > VftableMap;
    TypeRecord **records;               // 14
    VftableMap *vftables;               // 18
    tagMOD *owner;                      // 1c
    int hasRecords, hasPchRecords;      // 20
    tagILMAP *stream, *pchStream;       // 28
    unsigned char *start, *pchStart;    // 30: where the streams stood before
public:
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size);
    virtual void StartReadingVftableRecords();
    virtual const lfVftable *GetVftableRecord(unsigned id);
    virtual void EndReadingVftableRecords();
};

class MergedTRP : public TRP {
    TypeRecord **records;               // 14
public:
    static MergedTRP *New(std::vector<MergedTR, UTCPoolAllocator<37, MergedTR> > *);
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size);
    virtual void StartReadingVftableRecords();
    virtual const lfVftable *GetVftableRecord(unsigned id);
    virtual void EndReadingVftableRecords();
};
}
