// @ 0x10118a00 exact
// @ 0x1012f800 exact
// @ 0x1012ff80 exact
// _Hash::insert(value_type&&) of three unordered_maps the compiler uses, from typeSysBuild.obj.
// Naming _Hash itself (the maps' base) instantiates its members, insert(value_type&&) among them.
//
// The library passes an empty _Nil object to _Insert; the original's copy of it is a byte in
// .bss with no public name (0x103fa94e), so it is named by its address here.
#define _Nil_obj g_103fa94e
#include "pool.h"
#include <unordered_map>
#include <utility>

struct tagMOD;
struct tagSYMBOL;

typedef std::_Umap_traits<unsigned long, std::pair<tagMOD *, tagSYMBOL *>,
                          std::_Uhash_compare<unsigned long, std::hash<unsigned long>, std::equal_to<unsigned long> >,
                          UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > >, true> ModSymbolTraits;
typedef std::_Umap_traits<unsigned int, unsigned int,
                          std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
                          UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> >, false> UIntTraits;
typedef std::_Umap_traits<unsigned int, std::pair<int, long>,
                          std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
                          UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > >, false> IntLongTraits;

template class std::_Hash<ModSymbolTraits>;
template class std::_Hash<UIntTraits>;
template class std::_Hash<IntLongTraits>;
