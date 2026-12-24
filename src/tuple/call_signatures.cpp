// build: ltcg /Ob1 /EHs-c-
#include <string.h>
class rwlock {
public:
    void AcquireShared();
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;
class AutoReadLock {
    rwlock *lock;
    bool held;
public:
    AutoReadLock(rwlock *, char *, int);
    ~AutoReadLock() { if (held) lock->Release(); }
};
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (held) lock->Release(); }
};
// The constructors are here for the link: it drops their unread location arguments.
AutoReadLock::AutoReadLock(rwlock *l, char *, int) : lock(l), held(true) { lock->AcquireShared(); }
AutoWriteLock::AutoWriteLock(rwlock *l, char *, int) : lock(l), held(true) { lock->AcquireExclusive(); }
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &, const TupleType &);
};
struct tagCALLSIGNATURETYPE {
    TupleType type;
    int kind;
};
struct tagCALLSIGNATURE {
    tagCALLSIGNATURE *next;
    int field_4;
    unsigned char field_8, convention;
    tagCALLSIGNATURETYPE result;
    int count;
    tagCALLSIGNATURETYPE args[1];
};
template<class T, rwlock *&Lock> class LockedAccess { public: T ptr; };
extern LockedAccess<tagCALLSIGNATURE *, global_symtab_lock> TupCallSignatureList[];
char *getmem(unsigned, unsigned);
class Tuple {
public:
    static int SameArgsInCallSignature(int, tagCALLSIGNATURETYPE *, tagCALLSIGNATURETYPE *);
    static tagCALLSIGNATURE *LookUpCallSignature(unsigned char, int, tagCALLSIGNATURETYPE, tagCALLSIGNATURETYPE *, unsigned);
    static tagCALLSIGNATURE *EnterCallSignature(unsigned char, int, tagCALLSIGNATURETYPE, tagCALLSIGNATURETYPE *);
};

// Matched in src/fgopt/equivtype.cpp. With its body here the link knows that the call writes no memory, so that
// LookUpCallSignature may keep result.kind over it.
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

// Matched in src/tuple/sameargs.cpp. It is here because LookUpCallSignature knows that it leaves ecx alone.
__declspec(noinline) int Tuple::SameArgsInCallSignature(int count, tagCALLSIGNATURETYPE *a, tagCALLSIGNATURETYPE *b)
{
    for (int i = 0; i < count; i++)
        if (a[i].type.bits != b[i].type.bits || a[i].kind != b[i].kind)
            return 0;
    return 1;
}

// @ 0x100edd00 forced 0,1,2,3,4,5,6,12,14,15,16,13,9,10,11,8,7; conv ?LookUpCallSignature@Tuple@@SIPAUtagCALLSIGNATURE@@EHUtagCALLSIGNATURETYPE@@PAU3@I@Z params; frame align pad
tagCALLSIGNATURE *Tuple::LookUpCallSignature(unsigned char convention, int count,
    tagCALLSIGNATURETYPE result, tagCALLSIGNATURETYPE *args, unsigned hash)
{
    // The volatile read keeps the lock an argument, as it is where other files pass other locks.
    AutoReadLock guard((rwlock *volatile &)global_symtab_lock, 0, 0);
    tagCALLSIGNATURE **head = &TupCallSignatureList[hash].ptr;
    tagCALLSIGNATURE **link = head;
    tagCALLSIGNATURE *p = *head;
    while (p) {
        if (p->count == count && TupleType::EquivType(p->result.type, result.type) &&
            p->result.kind == result.kind && p->convention == convention &&
            SameArgsInCallSignature(count, p->args, args)) {
            if (p != *head) {
                *link = p->next;
                p->next = *head;
                *head = p;
            }
            break;
        }
        link = &p->next;
        p = p->next;
    }
    return p;
}

// @ 0x100edc10 forced 0,1,2,3,4,7,5,6; conv ?EnterCallSignature@Tuple@@SIPAUtagCALLSIGNATURE@@EHUtagCALLSIGNATURETYPE@@PAU3@@Z params; conv ?LookUpCallSignature@Tuple@@SIPAUtagCALLSIGNATURE@@EHUtagCALLSIGNATURETYPE@@PAU3@I@Z params; frame align pad
tagCALLSIGNATURE *Tuple::EnterCallSignature(unsigned char convention, int count,
    tagCALLSIGNATURETYPE result, tagCALLSIGNATURETYPE *args)
{
    unsigned hash = result.type.bits ^ (result.type.bits >> 8);
    for (int i = 0; i < count; ++i) {
        unsigned bits = args[i].type.bits;
        hash = ((hash << 3) | ((hash >> 3) & 7)) ^ (bits >> 8) ^ bits;
    }
    hash = (hash ^ count) & 127;
    tagCALLSIGNATURE *p = LookUpCallSignature(convention, count, result, args, hash);
    if (!p) {
        p = (tagCALLSIGNATURE *)getmem(5, sizeof(*p) - sizeof(*args) + count * sizeof(*args));
        p->convention = convention;
        p->count = count;
        p->result = result;
        memcpy(p->args, args, count * sizeof(*args));
        p->field_4 = 0;
        AutoWriteLock guard((rwlock *volatile &)global_symtab_lock, 0, 0);
        p->next = TupCallSignatureList[hash].ptr;
        TupCallSignatureList[hash].ptr = p;
    }
    return p;
}
