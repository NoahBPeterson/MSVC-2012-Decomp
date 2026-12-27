// build: /Zc:wchar_t-
// Variables that are zero at the start and that no start-up function sets. The first group keeps its value from one
// source file to the next: it stands before BackendBssStart, where the memory begins that dll/startup.cpp clears.
typedef void *HANDLE;
struct HINSTANCE__;
struct IUnknown;
struct tagFILENAMEMAP;
struct tagPDBFILELIST;
struct tagPCHFILELIST;
struct tagFILEMAPLIST;
class ThreadPool;
class rwlock;
extern rwlock *global_symtab_lock;

// Without the constructor of startup.h: these have no start-up function.
class ValidateNoWorkerWrite;
template <class T, class Validation> class AccessControlled { public: T value; };
template <class T, rwlock *&Lock> class LockedAccess { public: T value; };

// Whether DoStartupInits (dll/startup.cpp) has yet to copy the variables as they are at the start.
extern AccessControlled<int, ValidateNoWorkerWrite> DllFirstTime;
// @ 0x102fa294 data
AccessControlled<int, ValidateNoWorkerWrite> DllFirstTime = { 1 };

AccessControlled<HANDLE, ValidateNoWorkerWrite> MainThread;
AccessControlled<HINSTANCE__ *, ValidateNoWorkerWrite> P2Handle;
AccessControlled<unsigned long, ValidateNoWorkerWrite> MainThreadId;
AccessControlled<tagFILENAMEMAP *, ValidateNoWorkerWrite> WinmdMap;
AccessControlled<ThreadPool *, ValidateNoWorkerWrite> g_ThreadPool;
AccessControlled<int, ValidateNoWorkerWrite> ResetForEachObj;
AccessControlled<tagFILENAMEMAP *, ValidateNoWorkerWrite> PchMap;
AccessControlled<unsigned short **, ValidateNoWorkerWrite> NoResetArgv;
AccessControlled<void *, ValidateNoWorkerWrite> pInitDataOnHeap;
AccessControlled<IUnknown *, ValidateNoWorkerWrite> pLinkerIUnknown;
AccessControlled<int, ValidateNoWorkerWrite> NoResetArgc;
AccessControlled<tagFILENAMEMAP *, ValidateNoWorkerWrite> PdbMap;
LockedAccess<tagPDBFILELIST *, global_symtab_lock> PdbList;
LockedAccess<tagPCHFILELIST *, global_symtab_lock> PchList;
LockedAccess<tagFILEMAPLIST *, global_symtab_lock> FileMapList, FileMapListEnd;

// The locks of single tables and files. DestroyLocks (main/destroylocks.cpp) frees them.
rwlock *DbLogOutputLock;
rwlock *ListingBufferSpillLock;
rwlock *SsrMapLock;
rwlock *LtcgNonICFCandidateLock;
rwlock *ErrorReportingLock;

// The arguments of -Fl, the IL files of a /LTCG compilation (getflags/switches.cpp).
struct LIST { void *head; };
LIST CIl_List;

// COM objects of nine kinds that may be used again (utccom/recycle_interfaces.cpp).
struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
tagRECYCLEDATA RecycleData[9];
