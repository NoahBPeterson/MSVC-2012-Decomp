// DoStartupInits keeps a copy of the compiler's variables as they are at the start, puts it back for the next source file, and
// clears those without a value. These two stand in front of the first of each kind: this file has to come first in the link,
// behind only the ones whose variables keep their value from one source file to the next (globals-persistent).
extern "C" int BackendDataStart, BackendBssStart;

// @ 0x102fa354 data
int BackendDataStart = -1;
int BackendBssStart;                                                // 0x10304a20
