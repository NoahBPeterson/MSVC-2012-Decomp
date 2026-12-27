#pragma once
// One value for each kind of tuple type, read at TupleType::GetIndex(): the integers by size (1, 2, 4 and 8 bytes), the
// floating-point types and the pointers. The entries without a name here stay 0.
template <class T> class TypeMap {
public:
    T values[42];
    __forceinline TypeMap(T i1, T i2, T i4, T i8, T u1, T u2, T u4, T u8, T r4, T r8, T p4, T p8)
    {
        volatile T *value = values;                     // as in startup.h
        value[1] = i1;
        value[2] = i2;
        value[4] = i4;
        value[6] = i8;
        value[7] = u1;
        value[8] = u2;
        value[10] = u4;
        value[12] = u8;
        value[13] = r4;
        value[14] = r8;
        value[16] = p4;
        value[17] = p8;
    }
    __forceinline T operator[](int index) const { return values[index]; }
};
