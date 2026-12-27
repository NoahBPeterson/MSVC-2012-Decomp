#pragma once
// What the exception filter and the function that makes the shared memory have in common.
const unsigned MAX_PATH = 0x104;

struct SecurityAttributes { unsigned length; void *descriptor; int inherit; };
struct StartupInfo { unsigned size; char field_4[0x40]; };
struct ProcessInformation { void *process, *thread; unsigned processId, threadId; };
struct WatsonShared;

extern void *g_103fba38;                // the event that dw20.exe sets when it is done
extern void *g_103fba3c;                // the file mapping
extern WatsonShared *g_103fba40;        // its view
extern int g_103fba44;                  // the error-reporting mode switch
extern bool g_103fba48;                 // no type yet
extern SecurityAttributes g_103fba50;
extern StartupInfo g_103fba60;
extern ProcessInformation g_103fbaa4;
extern unsigned short g_103fbab8[MAX_PATH];     // the path of the error reporting program
