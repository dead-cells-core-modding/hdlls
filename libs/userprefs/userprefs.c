// Empty stubs for the mobile user preference helpers.
// They only exist so the mobile native table can be resolved; nothing is
// saved and reads always return the supplied default.

#define HL_NAME(n) userprefs_##n
#include <hl.h>

HL_PRIM void HL_NAME(save_bool)(vbyte *key, bool value)
{
    (void)key;
    (void)value;
}

HL_PRIM void HL_NAME(save_int)(vbyte *key, int value)
{
    (void)key;
    (void)value;
}

HL_PRIM bool HL_NAME(get_bool)(vbyte *key, bool defaultValue)
{
    (void)key;
    return defaultValue;
}

DEFINE_PRIM(_VOID, save_bool, _BYTES _BOOL);
DEFINE_PRIM(_VOID, save_int, _BYTES _I32);
DEFINE_PRIM(_BOOL, get_bool, _BYTES _BOOL);
