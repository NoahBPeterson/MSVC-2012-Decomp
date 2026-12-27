// build: /EHs-c-
struct _message {
    unsigned id;
    unsigned short *text;
};
extern _message __MSGTAB[];
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103f989c;
class rwlock {
public:
    void Release();
};
extern rwlock *ErrorReportingLock;
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (held) lock->Release(); }
};
unsigned short *get_msg(int, int);
unsigned short *p2wcsdup(const unsigned short *);

// @ 0x100f7950 forced frame align on; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?get_msg@@YIPAGHH@Z dead=1
void preload_msgs()
{
    AutoWriteLock guard(ErrorReportingLock, 0, 0);
    if (!g_103f989c.value) {
        _message *entry = __MSGTAB;
        g_103f989c.value = 1;
        for (; entry->id; ++entry) {
            unsigned short *message = get_msg(entry->id, 0);
            if (message)
                entry->text = p2wcsdup(message);
        }
    }
}
