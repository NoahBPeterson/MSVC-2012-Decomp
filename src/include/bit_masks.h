#pragma once
// The masks of the 64 bits of a word of a bit vector (bitvect/masks.cpp).
extern const unsigned __int64 BIT_masks[];
// The same table by halves, for words that are kept as two of 32 bits: [bit][0] is the low half.
#define BIT_halves ((const unsigned long (*)[2])BIT_masks)
