// build: /EHs-c-
// vect_diagnostic.obj: print the vectorizer's collected diagnostics.
struct tagSYMBOL;
struct tagFUNC {
    tagSYMBOL *symbol;  // 0x00
};

// The list of queued messages, as the class constructor lays it out.
struct ListNode {
    ListNode *next;         // 0x00
    ListNode *prev;         // 0x04
    unsigned short *value;  // 0x08
};
namespace std {
template <class T> struct _Simple_types {};
template <class T> class _String_val {};
// The original link kept one body for the compares of the list's and the string's iterators.
template <class Val> class _String_const_iterator {
public:
    void *position;         // 0x00
    bool operator!=(const _String_const_iterator &) const;
};
}
struct MessageIterator : std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > > {
    __forceinline MessageIterator(ListNode *node) { position = node; }
    MessageIterator &operator++() { position = ((ListNode *)position)->next; return *this; }
    unsigned short *operator*() const { return ((ListNode *)position)->value; }
};
struct MessageList {
    ListNode *head;         // 0x00
    unsigned size;          // 0x04
    __forceinline MessageIterator begin() { return MessageIterator(head->next); }
    __forceinline MessageIterator end() { return MessageIterator(head); }
};

class rwlock {
public:
    void Release();
};
class AutoWriteLock {
public:
    rwlock *lock;           // 0x00
    bool held;              // 0x04
    AutoWriteLock(rwlock *, char *, int);
    __forceinline ~AutoWriteLock() { if (held) lock->Release(); }
};

class VectorizerDiagnosticManager {
public:
    MessageList messages;   // 0x00
    tagFUNC *fn;            // 0x08
    unsigned field_c;       // 0x0c
    unsigned enabled;       // 0x10

    void EmitAllDiagnostics();
};

extern rwlock *DbLogOutputLock;
unsigned short *__fastcall __NMSG_TEXT(unsigned);
unsigned short *und_namew(tagSYMBOL *, int);
int __cdecl dbprintw(unsigned short *const, ...);
void __fastcall dbprint_flush();

// @ 0x101a4d40 forced 0,7,8,5/1,9,2,3,6,4,10; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; counts entry=1000 bi@41.0=0:0:0 fill; speed off; slot i -4; slot last -8
void VectorizerDiagnosticManager::EmitAllDiagnostics()
{
    if (field_c == 0 && enabled == 0)
        return;
    AutoWriteLock guard(DbLogOutputLock, 0, 0);
    if (messages.size != 0) {
        unsigned short *format = __NMSG_TEXT(0x11d);
        dbprintw((unsigned short *)L"\n--- %s: %s\n", format, und_namew(fn->symbol, 1));
    }
    MessageIterator last = messages.end();
    for (ListNode *n = messages.head->next; ; n = n->next) {
        MessageIterator i(n);
        if (!(i != last)) break;
        dbprintw(n->value);
    }
    dbprint_flush();
}
