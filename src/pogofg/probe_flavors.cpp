// The two kinds of probes that count how often a function is entered: one counter, or one for each thread ("MDS").
extern const char *const PogoProbeFlavorNames[2];
extern const int PogoProbeFlavorInstInstr[2][2];

// @ 0x1002118c data
const char *const PogoProbeFlavorNames[2] = { "Plain", "MDS" };

// How many instructions the probes add, at the entry and at an exit: they do not count as the function's own.
// @ 0x10021194 data
const int PogoProbeFlavorInstInstr[2][2] = {
    { 0, 0 },
    { 2, 1 },
};
