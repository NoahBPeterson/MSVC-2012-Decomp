// What the scheduler knows about the two processors it schedules for: K8, the usual one, and Atom (/favor:ATOM). The instructions
// own tables are OpSchedInfoK8 and OpSchedInfoAtom.
struct Pair16 { short first, second; };

// By how many bits SchHeurVal shifts each property of an instruction to the left: their sum is its priority.
struct PairingHeuristics {
    short field_0;
    short criticalPath;             // the cycles from here to the end of the block
    short field_4;
    short onCriticalPath;
    short pairing;                  // it goes with the instruction chosen last (Atom); negative: not asked
    short field_a;
    short floatingPoint;
    short field_e, field_10;
};

extern const short g_1001080c[2], g_1000657c[2], g_10009fc4[2], g_1000648c[2];
extern const Pair16 g_10016310[2][5];
extern const unsigned g_10016338[2][5];
extern const PairingHeuristics g_10006194[2], g_10021cac[2];

// How many instructions start in a cycle.
// @ 0x1001080c data
const short g_1001080c[2] = {
    3, 2,
};

// @ 0x1000657c data
const short g_1000657c[2] = {
    2, 0,
};

// How many units there are.
// @ 0x10009fc4 data
const short g_10009fc4[2] = {
    5, 3,
};

// The cycles between two instructions that write the same register.
// @ 0x1000648c data
const short g_1000648c[2] = {
    0, 1,
};

// The units.
// @ 0x10016310 data
const Pair16 g_10016310[2][5] = {
    { { 10, 1 }, { 4, 1 }, { 5, 1 }, { 5, 1 }, { 5, 1 } }, // K8
    { { 1, 1 }, { 5, 5 }, { 1, 1 }, { 0, 0 }, { 0, 0 } }, // Atom
};

// The bit of each unit in tagOPSCHEDINFO.
// @ 0x10016338 data
const unsigned g_10016338[2][5] = {
    { 2, 1, 4, 8, 16 }, // K8
    { 2, 1, 4, 0, 0 }, // Atom
};

// After the registers have been allocated.
// @ 0x10006194 data
const PairingHeuristics g_10006194[2] = {
    { 23, 5, 10, 1, 3, 15, 0, 0, 0 }, // K8
    { 23, 5, 10, 1, 25, 15, 0, 0, 0 }, // Atom
};

// Before that.
// @ 0x10021cac data
const PairingHeuristics g_10021cac[2] = {
    { 23, 13, 10, 0, -2, 0, 0, 0, 0 }, // K8
    { 0, 0, 0, -1, -2, 0, 0, 0, 0 }, // Atom
};
