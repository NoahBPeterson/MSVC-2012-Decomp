// The kind of a metadata token by the two bits that say it in a signature (CorSigUncompressToken; ECMA-335 II.23.2.8):
// TypeDef, TypeRef, TypeSpec, and BaseType, which only compilers use.
extern const unsigned g_tkCorEncodeToken[4];

// @ 0x1001ab20 data
const unsigned g_tkCorEncodeToken[4] = { 0x02000000, 0x01000000, 0x1b000000, 0x72000000 };
