// The table of conversion operations by source and destination base type, in lowerw.obj. Only one object of this type is
// made, so the whole-program link builds its address and arguments into the constructor.
// build: ltcg /Ob1
enum LoCvtOp {};

template <class T> class BaseTypeMap {
public:
    T map[7];
    BaseTypeMap() {}
    __declspec(noinline) BaseTypeMap(T a1, T a2, T a3, T a4, T a5, T a6, T a7);
};

// @ 0x101f2340 exact
template <class T>
BaseTypeMap<T>::BaseTypeMap(T a1, T a2, T a3, T a4, T a5, T a6, T a7)
{
    map[0] = a1;
    map[1] = a2;
    map[2] = a3;
    map[3] = a4;
    map[4] = a5;
    map[5] = a6;
    map[6] = a7;
}

// One map for each source type, 0 to 6; WvmLoConvert (0x101b0520) looks up the destination type in it.
extern const BaseTypeMap<LoCvtOp> g_103f9f48, g_103f9f88, g_103f9fc8, g_103fa048, g_103fa088;
extern BaseTypeMap<LoCvtOp> g_103fa008;
extern BaseTypeMap<LoCvtOp> g_103f9f08;

// The original gives the arguments in the definition and the compiler makes the initialiser from it. A marker needs a
// function with a name, so here the initialiser is written out and the definition itself stores nothing.
extern "C" { BaseTypeMap<const BaseTypeMap<LoCvtOp> *> g_103fa0c8; }

// @ 0x102956c0 exact
void sub_102956c0()
{
    g_103fa0c8.BaseTypeMap<const BaseTypeMap<LoCvtOp> *>::BaseTypeMap(
        &g_103f9f08, &g_103f9f48, &g_103f9f88, &g_103f9fc8,
        &g_103fa008, &g_103fa048, &g_103fa088);
}
