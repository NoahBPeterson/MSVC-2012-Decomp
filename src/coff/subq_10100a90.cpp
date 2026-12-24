// coff_start opens the object file and fills the block that CoffInit reads (coff.obj).
typedef unsigned short wchar;
struct _iobuf;
extern "C" __declspec(dllimport) int __cdecl _wfopen_s(_iobuf **file, const wchar *name, const wchar *mode);

class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled {
public:
    T value;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    int field_18;                 // 0x18
    char field_1c[0x43 - 0x1c];
    int field_43;                 // 0x43
    char field_47[4];
    unsigned char field_4b;       // 0x4b
};
#pragma pack(pop)

struct tagMOD {
    tagMOD *next;                 // 0x00
    wchar *name;                  // 0x04
    char field_8[0x348 - 8];
    int glByte;                   // 0x348
    char field_34c[0x388 - 0x34c];
    unsigned flags388;            // 0x388
    char field_38c[0x394 - 0x38c];
    unsigned flags394;            // 0x394
};

enum COFF_ERROR;
void coff_fatal(COFF_ERROR, wchar *const, int);
void *coff_memallo(unsigned);
unsigned long coff_gettime();

struct COFF_INIT {
    unsigned short version;       // 0x00
    unsigned short machine;       // 0x02
    int field_4;                  // 0x04
    const wchar *moduleName;      // 0x08
    _iobuf *file;                 // 0x0c
    void *(*allocate)(unsigned);  // 0x10
    void (*fatal)(COFF_ERROR, wchar *const, int);    // 0x14
    unsigned long (*getTime)();   // 0x18
    unsigned stamp;               // 0x1c
    unsigned char ltcgMeta;       // 0x20
    char field_21[3];
};

extern AccessControlled<int, ValidateNoWorkerWrite> P2IsCOM, ObjDirty, Fcvtcil, Ltcg, CilToObjPass, PogoMasterFlag;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> Obj;
extern AccessControlled<wchar *, ValidateNoWorkerWrite> Obj_name;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Drectve;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> obj_setcurrent;
extern AccessControlled<void (__fastcall *)(const char *, unsigned), ValidateNoWorkerWrite> obj_mbyte;
extern wchar g_100163bc[], g_10027730[];
extern const wchar g_100163b4[];
extern const char g_100163c0[], g_100163c8[], g_100163d4[];
extern __declspec(thread) tagMOD *tls_850;     // the module at hand
extern __declspec(thread) wchar *volatile tls_854;      // and its name (volatile: the original loads it again after testing it)

char *getmem(unsigned pool, unsigned size);
wchar *pwcsdup(const wchar *text, int pool);
int CoffInit(COFF_INIT *);
unsigned long newkey();
tagSYMBOL *newseg(const char *name, char *segmentClass, unsigned long key, int, int);
wchar *__NMSG_TEXT(unsigned);
__declspec(noreturn) void io_fatal(int, wchar *, wchar *);
__declspec(noreturn) void assert(const wchar *, int);
void obj_comments(int);

// @ 0x10100a90 forced 0,1,3,5,6,7,9,10,22,23,24,25,27,28,30,33,31,32,34,36,37,39,40,41,15,17,18,26,19,21,11,13,35,4,16,20,8,12,14,29,42/2,38; shrinkwrap off
void coff_start()
{
    if (!P2IsCOM.value) {
        Obj.value = 0;
        if (_wfopen_s(&Obj.value, Obj_name.value, g_100163b4))
            io_fatal(0x53, __NMSG_TEXT(0xd2), Obj_name.value);
    }
    ObjDirty.value = 1;
    tagMOD *module = ModListHead.value;
    int stamp;
    if (module->flags388 & 4)
        stamp = 0xd4;
    else if (module->glByte != 0) {
        if (module->glByte == 1) {
        if (Fcvtcil.value)
            stamp = 0xd1;
        else if (!Ltcg.value)
            stamp = 0xcf;
        else if (PogoMasterFlag.value == 1)
            stamp = 0xd6;
        else
            stamp = PogoMasterFlag.value == 2 ? 0xd8 : 0xd3;
        } else
            stamp = 0;
    } else {
        if (Fcvtcil.value)
            stamp = 0xd0;
        else if (!Ltcg.value)
            stamp = 0xce;
        else if (PogoMasterFlag.value == 1)
            stamp = 0xd5;
        else
            stamp = PogoMasterFlag.value == 2 ? 0xd7 : 0xd2;
    }

    COFF_INIT *ci = (COFF_INIT *)getmem(10, sizeof(COFF_INIT));
    _iobuf *file = Obj.value;
    ci->version = 1;
    ci->file = file;
    unsigned short machine = 0xc13;
    if (!CilToObjPass.value)
        machine = 0x8664;
    ci->machine = machine;
    ci->field_4 = -1;
    ci->moduleName = tls_854 ? pwcsdup(tls_854, 10) : g_100163bc;
    ci->fatal = coff_fatal;
    ci->allocate = coff_memallo;
    ci->getTime = coff_gettime;
    if (stamp)
        ci->stamp = stamp << 16 | 0xee66;
    else
        ci->stamp = 0;
    tagMOD *next = ModListHead.value;
    for (;;) {
        tls_850 = next;
        if (!next)
            break;
        tls_854 = next->name;
        if (tls_850->flags394 & 0x1000) {
            ci->ltcgMeta = 1;
            break;
        }
        next = tls_850->next;
    }
    if (!CoffInit(ci))
        assert(g_10027730, 0x11d);
    if (!Fcvtcil.value) {
        unsigned long key = newkey();
        Drectve.value = newseg(g_100163c8, (char *)g_100163c0, key, 10, 1);
        Drectve.value->field_43 = 1;
        Drectve.value->field_4b = 0;
        if (!Fcvtcil.value) {
            obj_setcurrent.value(Drectve.value);
            obj_mbyte.value(g_100163d4, 3);
            Drectve.value->field_18 += 3;
            obj_comments(0);
        }
    }
}
