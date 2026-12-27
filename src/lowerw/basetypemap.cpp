// The table of conversion operations by source and destination base type, in lowerw.obj. Only one object of this type is
// made, so the whole-program link builds its address and arguments into the constructor.
// build: ltcg /Ob1
#include "startup_table.h"
#include "basetypemap.h"

// @ 0x101f2340 exact
template <class T>
__declspec(noinline) BaseTypeMap<T>::BaseTypeMap(T a0, T a1, T a2, T a3, T a4, T a5, T a6)
{
    map[0] = a0;
    map[1] = a1;
    map[2] = a2;
    map[3] = a3;
    map[4] = a4;
    map[5] = a5;
    map[6] = a6;
}

// @ 0x102956c0 exact
BaseTypeMap<const BaseTypeMap<LoCvtOp> *> g_103fa0c8(
    &g_103f9f08, &g_103f9f48, &g_103f9f88, &g_103f9fc8,
    &g_103fa008, &g_103fa048, &g_103fa088);
