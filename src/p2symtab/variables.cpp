// Variables that are zero at the start and that no start-up function sets.
class rwlock;
struct tagSYMBOL;

rwlock *global_symtab_lock;             // guards the symbol table and everything that is a LockedAccess of it

// The symbols that belong to no function.
struct tagSYMTAB { tagSYMBOL *buckets[1024]; };
tagSYMTAB Symtab0;
