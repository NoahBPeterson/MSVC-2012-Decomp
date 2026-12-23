// @ 0x10134c30 exact
// @ 0x101af3c0 exact
// Library _Hash members from typeSysBuild.obj.
// _Nil_obj is the empty _Nil the insert helpers are called with; it has no public name, so it is spelled with the
// address of the original's byte (0x103fa94e), which is what the comparison knows it by.
#define _Nil_obj g_103fa94e
#include "pool.h"
#include <unordered_map>
#include <utility>
struct tagRICHTYPE;
namespace TypeSystem { class PdbTRP; }
typedef std::_Umap_traits<unsigned int, tagRICHTYPE *, std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >, UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> >, false> Uric37;
typedef std::_Umap_traits<unsigned short *, TypeSystem::PdbTRP *, std::_Uhash_compare<unsigned short *, std::hash<unsigned short *>, std::equal_to<unsigned short *> >, UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> >, false> Updb37;
template class std::_Hash<Uric37>;
template class std::_Hash<Updb37>;
