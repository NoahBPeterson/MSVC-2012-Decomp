// build: ltcg /Ob0
// Emitting the collected debug sections.

struct DbgInfo;
extern "C" void __fastcall DbgEmitDebugInfo(DbgInfo *info);

namespace DebugInfoClasses {

struct V7DebugSSectionWriter;

struct DebugSSectionWriter {
    unsigned char field_0[0x1430];
    V7DebugSSectionWriter *next;           // at 0x1430

    unsigned long EmitSection();           // at 0x101198d0
};

class V7DebugSSectionWriter : public DebugSSectionWriter {
    friend void __fastcall ::DbgEmitDebugInfo(DbgInfo *);
    void PadLastSubsection();              // at 0x10119a10
public:
    ~V7DebugSSectionWriter();
    static void operator delete(void *);
};

}

struct DbgInfo {
    unsigned char field_0[0x104];
    DebugInfoClasses::V7DebugSSectionWriter *head;  // at 0x104
};

// @ 0x101bf2c0 forced frame align pad
extern "C" void __fastcall DbgEmitDebugInfo(DbgInfo *info)
{
    DebugInfoClasses::V7DebugSSectionWriter *w = info->head;
    while (w) {
        w->PadLastSubsection();
        w->EmitSection();
        // The loop condition already proves w is non-null; tell c2 so it omits
        // the redundant null test in front of the deleting destructor.
        __assume(w != 0);
        delete w;
        w = w->next;
    }
    info->head = 0;
}
