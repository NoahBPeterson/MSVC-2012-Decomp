// build: /Zc:wchar_t-
// The source files that the listing quotes from: the ten used last stay open.
typedef unsigned short wchar_t;
struct IOBUF;
extern "C" {
__declspec(dllimport) int __cdecl fclose(IOBUF *file);
__declspec(dllimport) IOBUF *__cdecl _wfsopen(const wchar_t *name, const wchar_t *mode, int share);
int __cdecl wcscmp(const wchar_t *a, const wchar_t *b);
}
#pragma intrinsic(wcscmp)

char *getmem(unsigned pool, unsigned size);
wchar_t *__NMSG_TEXT(unsigned number);
int __cdecl dbprintw(wchar_t *const format, ...);

struct SourceFile {
    SourceFile *next;
    wchar_t *name;
    IOBUF *stream;                  // +8
    unsigned long line;             // +0xc, the line that was read last
    long field_10;
    bool open;                      // +0x14
    bool missing;                   // +0x15, a name that starts with a star is no file
};

struct ThreadState {
    char field_8[0x6ac];
    SourceFile *sources;            // +0x6b4, all of them
    SourceFile *openSources[10];    // +0x6b8, the one used longest ago first
    unsigned openCount;             // +0x6e0
    char field_6e4[0x987c - 0x6e4];
    unsigned long line;             // +0x987c
    unsigned long field_9880;
    IOBUF *stream;                  // +0x9884
    int field_9888;
    int field_988c;
    long field_9890;
    SourceFile *source;             // +0x9894, the current one
};
extern __declspec(thread) ThreadState tls_8;

// Every read through this accessor stays a read of its own.
static __forceinline ThreadState *State() { ThreadState *state = &tls_8; __assume(state != 0); return state; }

// @ 0x101d0610 exact
void LiSetCurSource(wchar_t *name)
{
    int i;
    if (State()->source) {
        State()->source->line = State()->line;
        State()->source->field_10 = State()->field_9890;
    }
    for (State()->source = State()->sources; State()->source; State()->source = State()->source->next)
        if (State()->source->name == name || !wcscmp(State()->source->name, name))
            break;

    if (State()->source && State()->source->open) {
        // The first test stands by itself: written as one loop, c2 takes the array's address before it.
        i = 0;
        if (State()->openSources[0] != State()->source) {
            do
                i++;
            while (tls_8.openSources[i] != State()->source);
        }
        for (; i < (int)State()->openCount - 1; i++)
            tls_8.openSources[i] = tls_8.openSources[i + 1];
        tls_8.openSources[i] = State()->source;
    } else {
        if (State()->openCount >= 10) {
            if (State()->openSources[0]->open)
                fclose(State()->openSources[0]->stream);
            State()->openSources[0]->open = false;
            for (unsigned i = 0; i < 9; i++)
                State()->openSources[i] = State()->openSources[i + 1];
            State()->openCount--;
        }
        if (!State()->source) {
            State()->source = (SourceFile *)getmem(4, sizeof(SourceFile));
            State()->source->next = State()->sources;
            State()->source->name = name;
            State()->source->line = 0;
            State()->sources = State()->source;
        }
        if (*name != L'*') {
            if (!(State()->source->stream = _wfsopen(name, L"rb", 0x40))) {
                wchar_t *text = __NMSG_TEXT(0x10e);
                dbprintw(text, State()->source->name);
                dbprintw(L"\n");
                State()->source->open = false;
            } else {
                State()->source->open = true;
            }
            State()->source->missing = false;
        } else {
            State()->source->open = false;
            State()->source->missing = true;
        }
        State()->source->field_10 = 0;
        State()->openSources[State()->openCount] = State()->source;
        State()->openCount++;
    }
    State()->field_9888 = 0;
    State()->field_988c = 0;
    State()->stream = State()->source->stream;
    State()->line = State()->field_9880 = State()->source->line;
    State()->field_9890 = State()->source->field_10;
}
