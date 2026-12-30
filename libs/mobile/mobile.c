// Empty stubs for the mobile platform helpers used by the mobile build.
// They only exist so the mobile native table can be resolved; every query
// reports the platform as unavailable.

#define HL_NAME(n) mobile_##n
#include <hl.h>

HL_PRIM vbyte *HL_NAME(fs_get_app_persistent_files_path)()
{
    return NULL;
}

HL_PRIM double HL_NAME(measurement_getTotalGigaRam)()
{
    return 0;
}

HL_PRIM vbyte *HL_NAME(utils_getBuildNumber)()
{
    return NULL;
}

HL_PRIM vbyte *HL_NAME(utils_getVersion)()
{
    return NULL;
}

HL_PRIM vbyte *HL_NAME(utils_getLocaleWithRegion)()
{
    return NULL;
}

HL_PRIM bool HL_NAME(network_isConnected)()
{
    return false;
}

HL_PRIM void HL_NAME(network_addNetworkStatusListener)(vclosure *callback)
{
    (void)callback;
}

HL_PRIM void HL_NAME(utils_openURL)(vbyte *url)
{
    (void)url;
}

DEFINE_PRIM(_BYTES, fs_get_app_persistent_files_path, _NO_ARG);
DEFINE_PRIM(_F64, measurement_getTotalGigaRam, _NO_ARG);
DEFINE_PRIM(_BYTES, utils_getBuildNumber, _NO_ARG);
DEFINE_PRIM(_BYTES, utils_getVersion, _NO_ARG);
DEFINE_PRIM(_BYTES, utils_getLocaleWithRegion, _NO_ARG);
DEFINE_PRIM(_BOOL, network_isConnected, _NO_ARG);
DEFINE_PRIM(_VOID, network_addNetworkStatusListener, _FUN(_VOID, _BOOL));
DEFINE_PRIM(_VOID, utils_openURL, _BYTES);
