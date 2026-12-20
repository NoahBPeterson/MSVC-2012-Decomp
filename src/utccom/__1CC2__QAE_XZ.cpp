// CC2 destructor: final shutdown of the compiler pass (utccom.obj).
// build: ltcg
// free without the CRT's noalias, so the globals are reloaded after each call
extern "C" __declspec(dllimport) void __cdecl free(void *);

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<unsigned short **, ValidateNoWorkerWrite> NoResetArgv;
extern AccessControlled<int, ValidateNoWorkerWrite> NoResetArgc;

struct ThreadState {
    char field_0[0x6e4];
    int field_6e4;
};
extern __declspec(thread) char tls_8[];

void LtcgUnmapAllFiles();
void MainFinal();
void DestroyThreadPool();
void FreeAllRecycledObjects();

struct CCOFF {
    static void operator delete(void *);
};

struct CC2 {
    int field_0;
    CCOFF *field_4;
    ~CC2();
};

// @ 0x100f2270 open 75% other: only the thread-block offset differs, the compiler folds tls_8 as add eax, 0x70 where the original has add eax, 8
CC2::~CC2()
{
    LtcgUnmapAllFiles();
    MainFinal();
    if (field_4)
        CCOFF::operator delete(field_4);
    if (NoResetArgv.value) {
        int i = NoResetArgc.value;
        while (i) {
            --i;
            free(NoResetArgv.value[i]);
        }
        free(NoResetArgv.value);
    }
    ThreadState *t = (ThreadState *)tls_8;
    if (!t || !t->field_6e4)
        DestroyThreadPool();
    FreeAllRecycledObjects();
}
