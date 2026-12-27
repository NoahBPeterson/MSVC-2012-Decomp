// The three hash tables of a /LTCG link's symbols (L2: the second level, above the tables of the single modules).
struct tagSYMBOL;
struct NameEntry;

struct tagL2SYMTAB { tagSYMBOL *buckets[0x4000]; };
struct tagL2REPLACEDSYMTAB { tagSYMBOL *buckets[0x200]; };
struct tagL2NAMESYMTAB { NameEntry *buckets[0x33d91]; };        // by hash % 0x33d91

tagL2SYMTAB L2Symtab;
tagL2REPLACEDSYMTAB L2ReplacedSymtab;                           // the symbols that a module's own took the place of
tagL2NAMESYMTAB L2NameSymtab;
