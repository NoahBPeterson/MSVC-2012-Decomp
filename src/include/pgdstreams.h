#pragma once
// What the profile database holds for the whole program: the counts, and the values that value probes saw.
struct tagPGDVALUEDATARECORD;
struct PgdStreams {
    char *counts;
    tagPGDVALUEDATARECORD *values;
    PgdStreams();
};
extern PgdStreams g_103fa258;
