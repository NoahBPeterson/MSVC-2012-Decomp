#pragma once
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
