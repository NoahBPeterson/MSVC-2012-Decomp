// One-word global initialisers from typeSysBuild.obj: each clears the
// wrapped global it names. The functions carry their addresses.
#include "startup.h"

struct tagBV;
struct tagRICHTYPE;
template <int Pool, class T> class UTCPoolAllocator {
public:
    typedef T value_type;
};
namespace std {
template <class T1, class T2> struct pair {};
template <class T> struct hash {};
template <class T> struct equal_to {};
template <class K, class V, class H, class Eq, class A> class unordered_map {};
template <class T, class A> class vector {};
}
typedef std::vector<tagRICHTYPE *, UTCPoolAllocator<0x22, tagRICHTYPE *> > TypeTable;
typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<0x25, std::pair<unsigned int, tagRICHTYPE *> > > PrimitiveTypeMap;
namespace TypeSystem {
class Builder;
class LookupContext {
public:
    static AccessControlled<PrimitiveTypeMap *, ValidateNoWorkerWrite> primitiveTI2TypeMap;
};
extern AccessControlled<int, ValidateNoWorkerWrite> SymbolRichTypesPopulated;
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> conflictingTypeIDs;
extern AccessControlled<int, ValidateNoWorkerWrite> sawVirtualFunction;
extern AccessControlled<TypeTable *, ValidateNoWorkerWrite> typeTable;
}

// @ 0x10294e60 exact
AccessControlled<PrimitiveTypeMap *, ValidateNoWorkerWrite> TypeSystem::LookupContext::primitiveTI2TypeMap;

// @ 0x10294e70 exact
AccessControlled<int, ValidateNoWorkerWrite> TypeSystem::SymbolRichTypesPopulated;

// @ 0x10294e80 exact
AccessControlled<TypeSystem::Builder *, ValidateNoWorkerWrite> TypeSystem::builder;

// @ 0x10294e90 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> TypeSystem::conflictingTypeIDs;

// @ 0x10294ea0 exact
AccessControlled<int, ValidateNoWorkerWrite> TypeSystem::sawVirtualFunction;

// @ 0x10294eb0 exact
AccessControlled<TypeTable *, ValidateNoWorkerWrite> TypeSystem::typeTable;
