// build: ltcg /EHs-c-
// OptDbg::BinaryAnnotationEmitter::VisitingTuple (optdbg.obj): records the source line of a tuple in the
// binary annotation of an inlined frame, opening the frame's own source file on the first line seen.
// AutoWriteLock's constructor is defined here (not inlined) only so that the link sees that it ignores
// its last two arguments; the original passes whatever ecx holds for them.
class Tuple;
struct tagSYMBOL;

class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
class AutoWriteLock {
    rwlock *lock;                  // 0x00
    bool held;                     // 0x04
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (held) lock->Release(); }
};

__declspec(noinline) AutoWriteLock::AutoWriteLock(rwlock *l, char *, int) : lock(l), held(false)
{
    lock->AcquireExclusive();
    held = true;
}

class IdScopeManager {
public:
    void SetFuncSourceFileLine(tagSYMBOL *, unsigned long, unsigned long);
    bool GetFuncSourceFileLine(tagSYMBOL *, unsigned long *, unsigned long *);
    void RecordExtraFile(tagSYMBOL *, unsigned long);
};

struct tagMOD {
    char field_0[0x2c8];
    IdScopeManager *scopes;        // 0x2c8
    rwlock *lock;                  // 0x2cc
};
struct TlsState { char field_0[0x850]; tagMOD *module; };
__declspec(thread) TlsState tls_0;

struct tagSOURCEHASH {
    unsigned char kind;            // 0x00
    unsigned char size;            // 0x01
    unsigned char checksum[];      // 0x02
};
struct tagLINERANGE {
    char field_0[8];
    unsigned long start;           // 0x08
    char field_c[4];
    unsigned long physical;        // 0x10
    unsigned short *filename;      // 0x14
    tagSOURCEHASH *sourceHash;     // 0x18
};
tagLINERANGE *__fastcall LinVirtualToLineRange(unsigned long line);

// A stand-in, simpler than the real one: only here so that the link sees that it keeps neither address.
__declspec(noinline) unsigned long __fastcall LinVirtualToPhysicalExtended(unsigned long line, unsigned short **file, tagSOURCEHASH **hash)
{
    tagLINERANGE *range = LinVirtualToLineRange(line);
    if (range) {
        *file = range->filename;
        *hash = range->sourceHash;
        return range->physical - range->start + line;
    }
    *file = 0;
    *hash = 0;
    return 0;
}
extern "C" unsigned long __fastcall DbgNewSourceFileW(unsigned short *, unsigned char, unsigned, unsigned char *);

struct InlinedFrame {
    InlinedFrame *outer;           // 0x00
    tagSYMBOL *sym;                // 0x04
};

namespace CodeViewInfo {
struct BinaryAnnotation {
    unsigned state;                // 0x00
    int field_4;                   // 0x04
    char field_8[8];               // 0x08
    unsigned long file;            // 0x10
    unsigned long line;            // 0x14
    char field_18[0x14];           // 0x18
    bool SwitchFile(unsigned long file);
    void AddLine(unsigned long a, unsigned long b, unsigned long c);
};
}

namespace OptDbg {

class BinaryAnnotationEmitter : public CodeViewInfo::BinaryAnnotation {
public:
    void *func;                    // 0x2c
    int field_30;                  // 0x30
    InlinedFrame *frame;           // 0x34
    bool emit;                     // 0x38
    char field_39[3];
    unsigned long frameLine;       // 0x3c
    unsigned long frameFile;       // 0x40
    unsigned long lastLine;        // 0x44: the virtual line of the run being collected
    unsigned long physLine;        // 0x48
    unsigned short *lastPath;      // 0x4c
    int field_50;                  // 0x50
    int start;                     // 0x54
    int end;                       // 0x58
    void VisitingTuple(Tuple *t, unsigned long line, int offset, int size);
};

// @ 0x101dcf90 open 96% schedule: with frame align pad and the reload of the frame line in ecx, only instruction order differs (the emit store before the module reload, both frame fields loaded before their stores)
void BinaryAnnotationEmitter::VisitingTuple(Tuple *, unsigned long line, int offset, int size)
{
    if (!emit && line) {
        AutoWriteLock lock(tls_0.module->lock, 0, 0);
        emit = true;
        IdScopeManager *scopes = tls_0.module->scopes;
        if (!scopes->GetFuncSourceFileLine(frame->sym, &frameFile, &frameLine)) {
            unsigned short *path = 0;
            tagSOURCEHASH *hash = 0;
            unsigned long phys = LinVirtualToPhysicalExtended(line, &path, &hash);
            frameFile = DbgNewSourceFileW(path, hash->kind, hash->size, hash->checksum);
            frameLine = phys;
            scopes->SetFuncSourceFileLine(frame->sym, frameFile, frameLine);
        }
        file = frameFile;
        this->line = frameLine;
    }
    int last = offset + size;
    if (lastLine != line || emit && offset > end) {
        unsigned short *path = 0;
        tagSOURCEHASH *hash = 0;
        if (start != end)
            AddLine(physLine, start, end);
        lastLine = line;
        start = offset;
        physLine = LinVirtualToPhysicalExtended(line, &path, &hash);
        if (path != lastPath) {
            unsigned long file = DbgNewSourceFileW(path, hash->kind, hash->size, hash->checksum);
            if (SwitchFile(file)) {
                AutoWriteLock lock(tls_0.module->lock, 0, 0);
                tls_0.module->scopes->RecordExtraFile(frame->sym, file);
            }
            lastPath = path;
        }
    }
    end = last;
}

} // namespace OptDbg
