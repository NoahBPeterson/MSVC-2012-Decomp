namespace objf {
class Section {
public:
    virtual ~Section();
    int refs;
};
class ObjectCode {
public:
    virtual ~ObjectCode();
    int refs;
};
}
class SimpleString {
public:
    virtual ~SimpleString();
    int refs;
};
template <class T> class RefPtr {
    T *p;
    void Release();
};

// Drops a reference; the last one deletes the object. The linker keeps one copy for all three classes.
template <class T> void RefPtr<T>::Release()
{
    if (p && --p->refs == 0)
        delete p;
}

// @ 0x100fdab0 exact
template class RefPtr<objf::Section>;
template class RefPtr<objf::ObjectCode>;
template class RefPtr<SimpleString>;
