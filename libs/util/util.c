// Empty stubs for the mobile utility helpers used by the mobile build.
// They only exist so the mobile native table can be resolved; every query
// reports the platform as unavailable.

#define HL_NAME(n) util_##n
#include <hl.h>

HL_PRIM bool HL_NAME(post_processing_enabled)()
{
    return false;
}

HL_PRIM int HL_NAME(android_SDK_number)()
{
    return 0;
}

HL_PRIM bool HL_NAME(is_on_pause)()
{
    return false;
}

HL_PRIM vbyte *HL_NAME(renderer_name)()
{
    return NULL;
}

HL_PRIM bool HL_NAME(is_powervr)()
{
    return false;
}

HL_PRIM bool HL_NAME(is_adreno3XX)()
{
    return false;
}

HL_PRIM bool HL_NAME(is_chromebook)()
{
    return false;
}

HL_PRIM void HL_NAME(copy_text_to_clipboard)(vbyte *text)
{
    (void)text;
}

DEFINE_PRIM(_BOOL, post_processing_enabled, _NO_ARG);
DEFINE_PRIM(_I32, android_SDK_number, _NO_ARG);
DEFINE_PRIM(_BOOL, is_on_pause, _NO_ARG);
DEFINE_PRIM(_BYTES, renderer_name, _NO_ARG);
DEFINE_PRIM(_BOOL, is_powervr, _NO_ARG);
DEFINE_PRIM(_BOOL, is_adreno3XX, _NO_ARG);
DEFINE_PRIM(_BOOL, is_chromebook, _NO_ARG);
DEFINE_PRIM(_VOID, copy_text_to_clipboard, _BYTES);
