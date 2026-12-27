// One-word global initialisers from ncolor.obj. The functions carry their
// addresses; NColPhysregOverlapsBvs has a public name.
#include "startup.h"

struct tagBV;
extern rwlock *global_symtab_lock;
class InitNColPhsyregOverlapsBvs {};

// @ 0x102963d0 exact
SingletonPtr<tagBV **, global_symtab_lock, InitNColPhsyregOverlapsBvs> NColPhysregOverlapsBvs;

// @ 0x102963e0 exact
TupleType g_103fa320(TY_VOID, 0);

// @ 0x102963f0 exact
extern const TupleType g_103fa314; const TupleType g_103fa314(TY_VECTOR_FLOAT, 32);

// @ 0x10296400 exact
extern const TupleType g_103fa318; const TupleType g_103fa318(TY_VECTOR_DOUBLE, 32);

// @ 0x10296410 exact
extern const TupleType g_103fa31c; const TupleType g_103fa31c(TY_VECTOR_INT, 32);
