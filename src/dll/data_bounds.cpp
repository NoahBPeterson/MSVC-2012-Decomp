// DoStartupInits keeps a copy of the compiler's variables as they are at the start, and puts it back for the next file. These two
// stand in front of the first and behind the last.
extern "C" int BackendDataStart, BackendDataEnd;
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> DllFirstTime;
extern int g_10304060;
extern const char *g_10304064, *g_10304068;

// @ 0x102fa354 data
int BackendDataStart = -1;
// @ 0x1030405c data
int BackendDataEnd = -1;

// Nothing refers to these.
// @ 0x10304060 data
int g_10304060 = 1;
// @ 0x10304064 data
const char *g_10304064 = "";
// @ 0x10304068 data
const char *g_10304068 = "";

// Whether that copy has yet to be made. It stands in front of the first, so that putting the copy back does not touch it.
// @ 0x102fa294 data
AccessControlled<int, ValidateNoWorkerWrite> DllFirstTime = { 1 };
