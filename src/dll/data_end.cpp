// Behind the last of the compiler's variables (data_start.cpp has the first): this file has to come last in the link, in front
// of the libraries only.
extern "C" int BackendDataEnd, BackendBssEnd;
extern int g_10304060;
extern const char *g_10304064, *g_10304068;

// @ 0x1030405c data
int BackendDataEnd = -1;
int BackendBssEnd;                                                  // 0x103fba34

// Nothing refers to these.
// @ 0x10304060 data
int g_10304060 = 1;
// @ 0x10304064 data
const char *g_10304064 = "";
// @ 0x10304068 data
const char *g_10304068 = "";
