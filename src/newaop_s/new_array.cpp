// operator new[] of the C++ library.

// @ 0x101b45c8 exact
void *__cdecl operator new[](unsigned int size)
{
    return operator new(size);
}
