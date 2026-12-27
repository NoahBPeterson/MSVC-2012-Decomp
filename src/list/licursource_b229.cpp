// build: /Zc:wchar_t-
// The source files that the listing quotes from: the ten used last stay open.
#include "context.h"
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

struct LiSrc {
    LiSrc *next;
    wchar_t *name;
    IOBUF *stream;                  // +8
    unsigned long line;             // +0xc, the line that was read last
    long field_10;
    bool open;                      // +0x14
    bool missing;                   // +0x15, a name that starts with a star is no file
};

// Every read through this accessor stays a read of its own.
static __forceinline CContext *State() { CContext *state = &tlsContext; __assume(state != 0); return state; }

// @ 0x101d0610 exact
void LiSetCurSource(wchar_t *name)
{
    int i;
    if (State()->tls_9894) {
        State()->tls_9894->line = ((unsigned long &)State()->firstLine);
        State()->tls_9894->field_10 = ((long &)State()->tls_9890);
    }
    for (State()->tls_9894 = ((LiSrc *&)State()->tls_6b4); State()->tls_9894; State()->tls_9894 = State()->tls_9894->next)
        if (State()->tls_9894->name == name || !wcscmp(State()->tls_9894->name, name))
            break;

    if (State()->tls_9894 && State()->tls_9894->open) {
        // The first test stands by itself: written as one loop, c2 takes the array's address before it.
        i = 0;
        if (((LiSrc **)State()->openSources)[0] != State()->tls_9894) {
            do
                i++;
            while (((LiSrc **)tlsContext.openSources)[i] != State()->tls_9894);
        }
        for (; i < (int)((unsigned &)State()->openCount) - 1; i++)
            ((LiSrc **)tlsContext.openSources)[i] = ((LiSrc **)tlsContext.openSources)[i + 1];
        ((LiSrc **)tlsContext.openSources)[i] = State()->tls_9894;
    } else {
        if (((unsigned &)State()->openCount) >= 10) {
            if (((LiSrc **)State()->openSources)[0]->open)
                fclose(((LiSrc **)State()->openSources)[0]->stream);
            ((LiSrc **)State()->openSources)[0]->open = false;
            for (unsigned i = 0; i < 9; i++)
                ((LiSrc **)State()->openSources)[i] = ((LiSrc **)State()->openSources)[i + 1];
            ((unsigned &)State()->openCount)--;
        }
        if (!State()->tls_9894) {
            State()->tls_9894 = (LiSrc *)getmem(4, sizeof(LiSrc));
            State()->tls_9894->next = ((LiSrc *&)State()->tls_6b4);
            State()->tls_9894->name = name;
            State()->tls_9894->line = 0;
            ((LiSrc *&)State()->tls_6b4) = State()->tls_9894;
        }
        if (*name != L'*') {
            if (!(State()->tls_9894->stream = _wfsopen(name, L"rb", 0x40))) {
                wchar_t *text = __NMSG_TEXT(0x10e);
                dbprintw(text, State()->tls_9894->name);
                dbprintw(L"\n");
                State()->tls_9894->open = false;
            } else {
                State()->tls_9894->open = true;
            }
            State()->tls_9894->missing = false;
        } else {
            State()->tls_9894->open = false;
            State()->tls_9894->missing = true;
        }
        State()->tls_9894->field_10 = 0;
        ((LiSrc **)State()->openSources)[((unsigned &)State()->openCount)] = State()->tls_9894;
        ((unsigned &)State()->openCount)++;
    }
    State()->markOffset = 0;
    State()->markLine = 0;
    State()->stream = State()->tls_9894->stream;
    ((unsigned long &)State()->firstLine) = ((unsigned long &)State()->curLine) = State()->tls_9894->line;
    ((long &)State()->tls_9890) = State()->tls_9894->field_10;
}
