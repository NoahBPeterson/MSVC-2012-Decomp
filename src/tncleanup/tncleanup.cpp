// Frees the undecorated type names that type_info::name() handed out.

struct __type_info_node;
extern __type_info_node __type_info_root_node;
extern "C" void __cdecl __clean_type_info_names_internal(__type_info_node *root);

// @ 0x101b5c68 exact
extern "C" void __cdecl __clean_type_info_names()
{
    __clean_type_info_names_internal(&__type_info_root_node);
}
