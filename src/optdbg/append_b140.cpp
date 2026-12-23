// Appends a C string to the string, dropping the terminator it already ends with.
namespace CPPCollectionClasses {
template<int Pool> class PooledMemoryAllocator {};
template<class T, unsigned N, class A> class Array {
public:
    T *data;
    unsigned length;
    T inlineData[N];
    char field_pad[0x10 - 8];
    unsigned count;
    void Append(const T &item);
    void Append(const T *const items, unsigned n);
};
}
namespace CPPCollectionClasses {
template<class A> class String : public Array<char, 0x100, A> {
public:
    void Append(const char *s);
};
// @ 0x101db140 exact
template<class A> void String<A>::Append(const char *s)
{
    if (this->count && this->data[this->count - 1] == 0)
        this->count = this->length = this->count - 1;
    unsigned i = 0;
    while (s[i]) {
        Array<char, 0x100, A>::Append(s[i]);
        i++;
    }
    Array<char, 0x100, A>::Append(s[i]);
}
template void String<PooledMemoryAllocator<8> >::Append(const char *);
}
